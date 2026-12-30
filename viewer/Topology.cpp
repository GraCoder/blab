#include "Native.h"
#include <BLI_math_geom.h>
#include <bmesh_class.hh>
#include <array>
#include <numeric>
using namespace lab;
namespace {
constexpr float tau=std::numbers::pi_v<float>*2;
// 014 凹八边形。每一步只剪掉内部没有其他顶点的凸耳。
NativeMesh triangulate(float depth,bool beauty) {
  NativeMesh m;
  m.vertices={{-1.6f,-1,0},{1.6f,-1,0},{1.6f,1,0},{.5f,1,0},{.5f,1-depth,0},
              {-.5f,1-depth,0},{-.5f,1,0},{-1.6f,1,0}};
  auto &p=m.vertices;
  auto cross=[&](int a,int b,int c){return ((p[b]-p[a])^(p[c]-p[a])).z();};
  Face ring={0,1,2,3,4,5,6,7};
  while(ring.size()>3) {
    int n=int(ring.size()),ear=-1;
    float best=0;
    for(int i=0;i<n;i++) {
      int a=ring[(i+n-1)%n],b=ring[i],c=ring[(i+1)%n];
      float area=cross(a,b,c);
      if(area<=0) continue;
      bool empty=true;
      for(int j:ring) if(j!=a && j!=b && j!=c && cross(a,b,j)>=0 && cross(b,c,j)>=0 && cross(c,a,j)>=0) empty=false;
      float score=area/((p[a]-p[b]).length2()+(p[b]-p[c]).length2()+(p[c]-p[a]).length2());
      if(empty && score>best) {ear=i;best=score;if(!beauty) break;}
    }
    checkMesh(ear>=0,"No valid ear");
    m.faces.push_back({ring[(ear+n-1)%n],ring[ear],ring[(ear+1)%n]});
    ring.erase(ring.begin()+ear);
  }
  m.faces.push_back(ring);
  float area=0;
  for(auto &f:m.faces) area+=cross(f[0],f[1],f[2])/2;
  checkMesh(m.faces.size()==6 && std::abs(area-(6.4f-depth))<1e-5f,"Triangulation area");
  return m;
}

// 017/018 使用本仓库 BM 结构建立面环、径向环和顶点边环。存储在本次调用内有效。
NativeMesh linkLoops(const NativeMesh &input) {
  using namespace blender;
  std::vector<BMVert> verts(input.vertices.size());
  std::vector<BMFace> faces(input.faces.size());
  std::map<Edge,BMEdge> edges;
  std::vector<std::vector<BMLoop>> loops(faces.size());
  for(int i=0;i<int(verts.size());i++) {
    verts[i].head.index=i;
    for(int j=0;j<3;j++) verts[i].co[j]=input.vertices[i][j];
  }
  auto disk=[](BMEdge *e,BMVert *v)->BMDiskLink&{return e->v1==v?e->v1_disk_link:e->v2_disk_link;};
  for(size_t i=0;i<faces.size();i++) {
    auto &f=faces[i];auto &ring=input.faces[i];auto &ls=loops[i];
    int n=f.len=int(ring.size());ls.resize(n);f.l_first=ls.data();
    for(int j=0;j<n;j++) {
      int a=ring[j],b=ring[(j+1)%n];
      auto &e=edges[edgeKey(a,b)];
      if(!e.v1) {
        e.v1=&verts[a];e.v2=&verts[b];
        for(auto *v:{e.v1,e.v2}) {
          auto &d=disk(&e,v);
          if(!v->e) {v->e=&e;d.next=d.prev=&e;}
          else {
            d.next=v->e;d.prev=disk(v->e,v).prev;
            disk(d.prev,v).next=&e;disk(d.next,v).prev=&e;
          }
        }
      }
      auto &l=ls[j];l.v=&verts[a];l.f=&f;l.e=&e;
      l.next=&ls[(j+1)%n];l.prev=&ls[(j+n-1)%n];
      if(!e.l) {e.l=&l;l.radial_next=l.radial_prev=&l;}
      else {
        l.radial_next=e.l;l.radial_prev=e.l->radial_prev;
        l.radial_prev->radial_next=&l;e.l->radial_prev=&l;
      }
    }
  }
  NativeMesh out;
  for(auto &v:verts) {
    out.add({v.co[0],v.co[1],v.co[2]});
    auto edge=v.e;
    do {auto next=disk(edge,&v).next;checkMesh(disk(next,&v).prev==edge,"Disk link");edge=next;} while(edge!=v.e);
  }
  for(auto &f:faces) {
    Face ring;
    auto l=f.l_first;
    do {
      checkMesh(l->radial_next!=l && l->radial_next->radial_next==l && l->radial_next->v==l->next->v,"Radial link");
      ring.push_back(l->v->head.index);l=l->next;
    } while(l!=f.l_first);
    out.faces.push_back(ring);
  }
  return out;
}
NativeMesh prism(int n,float r,float height) {
  NativeMesh m;
  Face top,bottom;
  for(int j=0;j<2;j++) for(int i=0;i<n;i++) {
    float a=i*tau/n;
    m.add({r*std::cos(a),r*std::sin(a),(j-.5f)*height});
  }
  for(int i=0;i<n;i++) {
    int j=(i+1)%n;
    m.faces.push_back({i,j,j+n,i+n});top.push_back(i+n);bottom.push_back(n-1-i);
  }
  m.faces.push_back(top);m.faces.push_back(bottom);
  return linkLoops(m);
}
NativeMesh split(float t,bool face) {
  auto m=box();m.add({2*t-1,-1,1});
  m.faces[2]={0,1,5,8,4};m.faces[1]={4,8,5,7,6};
  if(face) {m.faces[1]={4,8,7,6};m.faces.push_back({8,5,7});}
  return linkLoops(m);
}

// 019 半空间裁剪，共享交点并按截面外法线排序补面。
NativeMesh cut(float z,float tilt,bool below) {
  auto src=box();NativeMesh m;
  P n(tilt,0,1);if(below)n=-n;
  auto dist=[&](P p){return (p-P(0,0,z))*n;};
  auto index=[&](P p){
    for(int i=0;i<int(m.vertices.size());i++) if((m.vertices[i]-p).length2()<1e-12f) return i;
    return m.add(p);
  };
  for(auto &f:src.faces) {
    Face clipped;P a=src.vertices[f.back()];
    for(int i:f) {
      P b=src.vertices[i];float da=dist(a),db=dist(b);
      if((da>1e-6f && db< -1e-6f)||(da< -1e-6f && db>1e-6f)) clipped.push_back(index(a+(b-a)*(da/(da-db))));
      if(db>=-1e-6f) clipped.push_back(index(b));
      a=b;
    }
    if(clipped.size()>=3) m.faces.push_back(clipped);
  }
  Face cap;P center;
  for(int i=0;i<int(m.vertices.size());i++) if(std::abs(dist(m.vertices[i]))<1e-6f){cap.push_back(i);center+=m.vertices[i];}
  checkMesh(cap.size()>=3,"Missing cap");center/=float(cap.size());
  P u(0,1,0),v=(-n)^u;
  auto angle=[&](int i){P p=m.vertices[i]-center;return std::atan2(p*v,p*u);};
  std::sort(cap.begin(),cap.end(),[&](int a,int b){return angle(a)<angle(b);});
  m.faces.push_back(cap);return m;
}
NativeMesh topEdit(float height,float inset,int mode) {
  auto m=box();
  auto top=m.faces[1];int count=1<<mode;
  for(int i=0;i<count;i++) {
    auto p=m.vertices[top[i]];
    m.add({p.x()*(1-inset),p.y()*(1-inset),1+height});
  }
  if(mode==0) m.edges.emplace_back(4,8);
  if(mode==1) m.faces.push_back({4,5,9,8});
  if(mode==2) {
    m.faces[1]={8,9,10,11};
    for(int i=0;i<4;i++){int j=(i+1)%4;m.faces.push_back({top[i],top[j],8+j,8+i});}
  }
  return m;
}
// 021 对称立方体的圆角。整数重心坐标让球角、棱带和面共用顶点。
NativeMesh bevel(float width,int n,float profile) {
  NativeMesh m;
  std::map<std::array<int,4>,int> index;
  auto sample=[&](int corner,int x,int y,int z){
    auto [it,fresh]=index.try_emplace({corner,x,y,z},int(m.vertices.size()));
    if(fresh) {
      P d(float(x)/n,float(y)/n,float(z)/n);
      double power=std::log(2.)/-std::log(.5+.48*profile);
      double length=std::pow(std::pow(d.x(),power)+std::pow(d.y(),power)+std::pow(d.z(),power),1/power);
      P p;
      for(int j=0;j<3;j++) p[j]=float(1-width+width*d[j]/length)*(corner&(1<<j)?1:-1);
      m.add(p);
    }
    return it->second;
  };
  auto face=[&](Face f){
    auto &p=m.vertices;
    if((((p[f[1]]-p[f[0]])^(p[f[2]]-p[f[0]]))*p[f[0]])<0) std::reverse(f.begin(),f.end());
    m.faces.push_back(f);
  };
  for(int i=0;i<8;i++) {
    auto point=[&](int x,int y){return sample(i,x,y,n-x-y);};
    for(int x=0;x<n;x++) for(int y=0;x+y<n;y++) {
      face({point(x,y),point(x+1,y),point(x,y+1)});
      if(x+y+1<n) face({point(x+1,y),point(x+1,y+1),point(x,y+1)});
    }
    for(int k=0;k<3;k++) if(!(i&(1<<k))) {
      auto band=[&](int c,int t){int a[3]={};a[(k+1)%3]=t;a[(k+2)%3]=n-t;return sample(c,a[0],a[1],a[2]);};
      int j=i|(1<<k);
      for(int t=0;t<n;t++) face({band(i,t),band(j,t),band(j,t+1),band(i,t+1)});
    }
  }
  for(int k=0;k<3;k++) for(int side:{0,1}) {
    Face f;
    for(int q:{0,1,3,2}) {
      int i=(side<<k)|((q&1)<<((k+1)%3))|((q>>1)<<((k+2)%3));
      f.push_back(sample(i,k==0?n:0,k==1?n:0,k==2?n:0));
    }
    face(f);
  }
  return m;
}

// 016 沿 -Z 投影到指定半径的解析球面。
NativeMesh project(int n,float offset) {
  NativeMesh m;
  for(int j=0;j<=n;j++) for(int i=0;i<=n;i++) {
    float x=1.8f*i/n-.9f,y=1.8f*j/n-.9f;
    int k=m.add({x,y,std::sqrt(2.25f-x*x-y*y)+offset});
    if(i && j) m.faces.push_back({k-n-2,k-n-1,k,k-1});
  }
  return m;
}

// 025 仅针对本实验的轴对齐盒。按两盒的边界坐标划分单元，输出占用状态发生变化的面。
NativeMesh booleanBoxes(float offset,int op) {
  NativeMesh m;
  float coords[3][4]={{-1,offset-1,1,offset+1},{-1.6f,-1,.4f,1},{-1,-.3f,1,1.7f}};
  auto inside=[&](int x,int y,int z){
    if(x<0||x>2||y<0||y>2||z<0||z>2) return false;
    bool a=x<2 && y>0 && z<2,b=x>0 && y<2 && z>0;
    return op==0?a&&!b:op==1?a||b:a&&b;
  };
  std::map<int,int> ids;
  auto base=box();
  for(int x=0;x<3;x++) for(int y=0;y<3;y++) for(int z=0;z<3;z++) if(inside(x,y,z)) {
    for(auto &f:base.faces) {
      P n;
      for(int i:f) n+=base.vertices[i]*.25f;
      if(inside(x+int(n.x()),y+int(n.y()),z+int(n.z()))) continue;
      Face face;
      for(int i:f) {
        int a=x+(i&1),b=y+((i>>1)&1),c=z+(i>>2);
        auto [it,fresh]=ids.try_emplace(a+4*b+16*c,int(m.vertices.size()));
        if(fresh) m.add({coords[0][a],coords[1][b],coords[2][c]});
        face.push_back(it->second);
      }
      m.faces.push_back(face);
    }
  }
  return m;
}

// 每次保留四边形网格的一种顶点颜色。围绕被移除的顶点连接邻点。
NativeMesh unsubdivide(const NativeMesh &src) {
  std::vector<std::map<int,int>> rings(src.vertices.size());
  for(auto &f:src.faces) for(int i=0;i<4;i++) rings[f[i]][f[(i+1)%4]]=f[(i+3)%4];
  Face color(rings.size(),-1),queue={0};
  color[0]=0;
  for(size_t k=0;k<queue.size();k++) {
    int i=queue[k];
    for(auto [j,next]:rings[i]) if(color[j]<0) {color[j]=1-color[i];queue.push_back(j);}
  }
  NativeMesh dst;
  Face ids(color.size());
  for(int i:queue) if(!color[i]) ids[i]=dst.add(src.vertices[i]);
  for(int i:queue) if(color[i]) {
    Face f;
    auto &ring=rings[i];int start=ring.begin()->first,j=start;
    do {f.push_back(ids[j]);j=ring.at(j);} while(j!=start);
    dst.faces.push_back(f);
  }
  return dst;
}

// 在立方体六个支撑平面上合并共面小格，保留三个平面交汇的角点。
NativeMesh dissolve(const NativeMesh &src) {
  NativeMesh dst;
  std::map<int,int> ids;
  std::map<int,Face> patches;
  for(auto &f:src.faces) {
    P n=(src.vertices[f[1]]-src.vertices[f[0]])^(src.vertices[f[2]]-src.vertices[f[0]]);
    int axis=n.x()!=0?0:n.y()!=0?1:2;
    auto &corners=patches[axis*2+(n[axis]>0)];
    for(int i:f) if(src.vertices[i].length2()==3) {
      if(!ids.contains(i)) ids[i]=dst.add(src.vertices[i]);
      corners.push_back(ids.at(i));
    }
  }
  for(auto &[key,f]:patches) {
    int u=(key/2+1)%3,v=(u+1)%3;
    auto angle=[&](int i){P p=dst.vertices[i];return std::atan2(p[v],p[u]);};
    std::sort(f.begin(),f.end(),[&](int a,int b){return angle(a)<angle(b);});
    if(!(key%2)) std::reverse(f.begin(),f.end());
    dst.faces.push_back(f);
  }
  return dst;
}

// 024 每次折叠同一批不共享顶点的短边，保持三角网格流形。
NativeMesh collapse(int level,float ratio) {
  NativeMesh m=gridCube(1<<level,1);
  for(auto &p:m.vertices) {p.normalize();p*=1.5f;}
  auto quads=std::move(m.faces);m.faces.clear();
  for(auto &f:quads) {m.faces.push_back({f[0],f[1],f[2]});m.faces.push_back({f[0],f[2],f[3]});}
  int target=std::max(8,2*int(std::round(m.faces.size()*ratio/2)));
  while(int(m.faces.size())>target) {
    std::map<Edge,float> costs;
    std::vector<std::vector<int>> neighbors(m.vertices.size());
    for(auto &f:m.faces) for(int k=0;k<3;k++) {
      int a=f[k],b=f[(k+1)%3];
      neighbors[a].push_back(b);costs[edgeKey(a,b)]=(m.vertices[a]-m.vertices[b]).length2();
    }
    std::vector<std::pair<float,Edge>> sorted;
    for(auto &[edge,cost]:costs) sorted.emplace_back(cost,edge);
    std::sort(sorted.begin(),sorted.end());
    std::vector<int> remap(m.vertices.size());std::iota(remap.begin(),remap.end(),0);
    std::vector<bool> used(remap.size());int count=0;
    for(auto &[cost,edge]:sorted) {
      auto [a,b]=edge;
      if(used[a]||used[b]) continue;
      int common=0;
      for(int v:neighbors[a]) common+=std::find(neighbors[b].begin(),neighbors[b].end(),v)!=neighbors[b].end();
      if(common!=2) continue;
      for(int i:{a,b}) for(int v:neighbors[i]) used[v]=true;
      m.vertices[a]=(m.vertices[a]+m.vertices[b])*.5f;remap[b]=a;
      if(int(m.faces.size())-2*++count<=target) break;
    }
    checkMesh(count>0,"No collapsible edge");
    NativeMesh next;
    std::map<int,int> ids;
    for(auto f:m.faces) {
      for(int &i:f) i=remap[i];
      if(f[0]==f[1]||f[1]==f[2]||f[0]==f[2]) continue;
      for(int &i:f) {
        auto [it,fresh]=ids.try_emplace(i,int(next.vertices.size()));
        if(fresh) next.add(m.vertices[i]);i=it->second;
      }
      next.faces.push_back(f);
    }
    m=std::move(next);
  }
  return m;
}
}
MeshResult topology(int id,const Params &v) {
  float a=v[0],b=v[1],c=v[2];
  NativeMesh m;
  switch(id) {
    case 14:m=triangulate(a,b!=0);break;
    case 16:m=project(int(b),a);break;
    case 17:m=prism(int(a),b,c);break;
    case 18:m=split(a,b!=0);break;
    case 19:m=cut(a,b,c!=0);break;
    case 20:m=topEdit(a,0,int(b));break;
    case 21:m=bevel(a,int(b),c);break;
    case 22:m=topEdit(b,a,2);break;
    case 23:m=gridCube(int(a)+1,b);break;
    case 24:
      if(c==0) m=collapse(int(b),a);
      else {
        m=gridCube(4,0);
        if(c==1) m=dissolve(m);
        else for(int i=1;i<int(b);i++) m=unsubdivide(m);
      }
      break;
    case 25:m=booleanBoxes(a,int(b));break;
    default:throw std::runtime_error("Unsupported mesh operation");
  }
  auto r=m.finish();
  if(id>=17 && (id!=20 || b==2)) checkMesh(r.volume>0,"Expected closed mesh");
  if(id==17) checkMesh(r.nv==2*a && r.ne==3*a && r.nf==a+2,"Prism topology");
  if(id==18) checkMesh(r.nv==9 && r.nf==6+b,"Split topology");
  if(id==19 && !b) checkMesh(std::abs(r.volume-4*(1+(c?a:-a)))<1e-4f,"Cut volume");
  if(id==21) checkMesh(r.volume<8,"Rounded box volume");
  if(id==23) checkMesh(r.nf==6*(a+1)*(a+1),"Subdivision count");
  if(id==24 && c!=0) checkMesh(r.nf==(c==1?6:96>>(int(b)-1)),"Reduction count");
  if(id==25) {
    float overlap=(2-a)*1.4f*1.3f;
    checkMesh(std::abs(r.volume-(b==0?8-overlap:b==1?16-overlap:overlap))<1e-4f,"Box boolean volume");
  }
  return r;
}
