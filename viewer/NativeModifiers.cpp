// SPDX-License-Identifier: GPL-2.0-or-later
// 针对 BLab 固定输入适配 MOD_mirror、solidify、screw、weld、array、edgesplit、cast。
#include "Native.h"
#include <array>
using namespace lab;
namespace {
constexpr float pi=std::numbers::pi_v<float>;

NativeMesh mirror(float gap,float threshold) {
  NativeMesh m;
  m.vertices={{0,-1,0},{1.4f,-1,.5f},{1.4f,1,.5f},{0,1,0}};
  m.faces={{0,1,2,3}};
  Face reflected;
  for(int i:{3,2,1,0}) {
    P p=m.vertices[i];
    if(std::abs(p.x()+gap)<=threshold) {
      m.vertices[i].x()=-gap;
      reflected.push_back(i);
    } else {p.x()=-2*gap-p.x();reflected.push_back(m.add(p));}
  }
  m.faces.push_back(reflected);
  return m;
}
NativeMesh shell(float thickness,bool even,float offset) {
  NativeMesh m;
  P left(.55f,0,1),right(-.55f,0,1);left.normalize();right.normalize();
  for(int layer:{-1,1}) {
    float distance=thickness*(offset+layer)/2;
    for(float y:{-1.f,1.f}) {
      m.add(P(-1,y,.55f)+left*distance);
      m.add({0,y,even?distance/left.z():distance});
      m.add(P(1,y,.55f)+right*distance);
    }
  }
  m.faces={{0,3,4,1},{1,4,5,2},{6,7,10,9},{7,8,11,10}};
  Face rim={0,1,2,5,4,3};
  int a=rim.back();
  for(int b:rim) {m.faces.push_back({a,b,b+6,a+6});a=b;}
  return m;
}
NativeMesh screw(const lab::Points &line,float pitch,int steps,int turns) {
  NativeMesh m;
  int n=int(line.size()),count=steps*(pitch==0?1:turns);
  for(int i=0;i<count+(pitch!=0);i++) {
    float t=float(i)/steps,angle=t*2*pi;
    for(P p:line) m.add({p.x()*std::cos(angle),p.x()*std::sin(angle),p.z()+pitch*t});
  }
  for(int i=0;i<count;i++) for(int j=0;j<n-1;j++) {
    int a=i*n+j,b=(i+1==count && pitch==0)?j:a+n;
    m.faces.push_back({a,b,b+1,a+1});
  }
  return m;
}
int weldPoint(NativeMesh &m,P p,float tolerance) {
  if(tolerance>0) for(int i=0;i<int(m.vertices.size());++i)
    if((p-m.vertices[i]).length2()<=tolerance*tolerance) return i;
  return m.add(p);
}
NativeMesh weld(float gap,float threshold,bool connected) {
  NativeMesh m;
  for(float x:{-1.25f,gap}) {
    Face f;
    for(P p:Points{{x,-1,0},{x+1.25f,-1,0},{x+1.25f,1,0},{x,1,0}}) {
      int i=weldPoint(m,p,connected?0:threshold);
      m.vertices[i]=(m.vertices[i]+p)*.5f;f.push_back(i);
    }
    m.faces.push_back(f);
  }
  return m;
}

// Catmull-Clark：闭合控制笼的面点、边点与顶点更新。
NativeMesh refine(const NativeMesh &src,bool simple) {
  NativeMesh dst;
  dst.vertices=src.vertices;
  struct Shared {P sum;int count=0,id=0;};
  std::map<Edge,Shared> edges;
  Points sums(src.vertices.size());
  Face valence(src.vertices.size());
  for(auto &f:src.faces) {
    P center;
    for(int i:f) center+=src.vertices[i];
    center/=float(f.size());dst.add(center);
    int prev=f.back();
    for(int i:f) {
      auto &e=edges[edgeKey(prev,i)];e.sum+=center;++e.count;
      sums[i]+=center+src.vertices[prev]+src.vertices[i];++valence[i];prev=i;
    }
  }
  for(auto &[key,e]:edges) {
    checkMesh(e.count==2,"Open cage");
    P sum=src.vertices[key.first]+src.vertices[key.second];
    e.id=dst.add(simple?sum*.5f:(sum+e.sum)*.25f);
  }
  if(!simple) for(size_t i=0;i<src.vertices.size();++i) {
    float n=float(valence[i]);
    dst.vertices[i]=(sums[i]/n+src.vertices[i]*(n-3))/n;
  }
  int center=int(src.vertices.size());
  for(auto &f:src.faces) {
    int n=int(f.size());
    for(int i=0;i<n;i++) {
      int a=f[i],b=f[(i+1)%n],prev=f[(i+n-1)%n];
      dst.faces.push_back({a,edges.at(edgeKey(a,b)).id,center,edges.at(edgeKey(prev,a)).id});
    }
    center++;
  }
  return dst;
}

// 立方体各面内缩出框，沿法线分出两层，连接每个窗口的内壁。
NativeMesh frame(float width,float offset,bool replace) {
  auto src=box();NativeMesh m;
  for(int side:{-1,1}) for(P p:src.vertices) m.add(p*(1+(offset+side)*width*.5f));
  for(auto &f:src.faces) {
    P center;for(int i:f) center+=src.vertices[i]*.25f;
    int k=int(m.vertices.size());
    for(int side:{-1,1}) for(int i:f)
      m.add(center*(1+(offset+side)*width*.5f)+(src.vertices[i]-center)*(1-width));
    for(int i=0;i<4;i++) {
      int j=(i+1)%4,a=f[i],b=f[j];
      m.faces.push_back({a,k+i,k+j,b});
      m.faces.push_back({a+8,b+8,k+j+4,k+i+4});
      m.faces.push_back({k+i,k+i+4,k+j+4,k+j});
    }
  }
  if(!replace) {
    int start=int(m.vertices.size());
    for(P p:src.vertices) m.add(p);
    for(auto f:src.faces) {for(int &i:f)i+=start;m.faces.push_back(f);}
  }
  return m;
}
NativeMesh arrayCopies(float step,int count,bool merge,float rise) {
  NativeMesh m,src=box();
  std::map<Face,Face> unique;
  for(int j=0;j<count;j++) {
    Face ids;
    for(P p:src.vertices) ids.push_back(weldPoint(m,p*.375f+P(step,0,rise)*(j-(count-1)*.5f),merge?.035f:0));
    for(auto f:src.faces) {
      for(int &i:f)i=ids[i];
      Face key=f;std::sort(key.begin(),key.end());
      if(!unique.erase(key)) unique.emplace(key,f);
    }
  }
  for(auto &pair:unique)m.faces.push_back(pair.second);
  return m;
}
NativeMesh hinge(float angle,float limit,float separation) {
  NativeMesh m;
  float a=angle*pi/180;
  for(float y:{-1.f,1.f}) {
    m.add({-1.3f,y,0});m.add({0,y,0});m.add({1.3f*std::cos(a),y,1.3f*std::sin(a)});
  }
  m.faces={{0,1,4,3},{1,2,5,4}};
  if(angle>limit) {
    m.add(m.vertices[1]);m.add(m.vertices[4]);m.faces[1]={6,2,5,7};
    for(auto &f:m.faces) {
      P normal=(m.vertices[f[1]]-m.vertices[f[0]])^(m.vertices[f[2]]-m.vertices[f[0]]);
      normal.normalize();for(int i:f)m.vertices[i]+=normal*separation;
    }
  }
  return m;
}
// Skin：每条骨架边生成一段方截面管（两端封口），可选 Subsurf 再细分。
NativeMesh skin(const Points &points,const std::vector<float> &radii,int subdiv) {
  NativeMesh m;
  int n=int(points.size());
  auto parent=[](int i){return i==1?0:1;};
  std::vector<P> dir(n,P(0,0,1));
  for(int i=0;i<n;i++) {
    P sum;
    bool any=false;
    if(i>0) {sum+=points[parent(i)]-points[i];any=true;}
    for(int j=1;j<n;j++) if(parent(j)==i) {sum+=points[j]-points[i];any=true;}
    if(any && sum.length2()>1e-12f) {sum.normalize();dir[i]=sum;}
  }
  auto frame=[&](int i){
    P d=dir[i],ref=std::abs(d.z())<.9f?P(0,0,1):P(1,0,0);
    P u=ref^d;u.normalize();P v=d^u;
    return std::pair<P,P>(u,v);
  };
  auto ring=[&](int i){
    auto [u,v]=frame(i);
    float r=radii.empty()?.25f:radii[i];
    Face ids;
    for(int k=0;k<4;k++) {
      float a=(k*2+1)*pi*.25f;
      ids.push_back(m.add(points[i]+(u*std::cos(a)+v*std::sin(a))*r));
    }
    return ids;
  };
  for(int i=1;i<n;i++) {
    int p=parent(i);
    Face a=ring(p),b=ring(i);
    for(int k=0;k<4;k++) {
      int j=(k+1)%4;
      m.faces.push_back({a[k],a[j],b[j],b[k]});
    }
    m.faces.push_back({b[0],b[1],b[2],b[3]});
    m.faces.push_back({a[3],a[2],a[1],a[0]});
  }
  if(m.faces.empty()) throw std::runtime_error("Empty skeleton");
  for(int i=0;i<subdiv;i++) m=refine(m,false);
  return m;
}
NativeMesh castShape(P center,float radius,float factor,int shape) {
  auto m=gridCube(8,0);
  for(auto &p:m.vertices) {
    P d=p-center;
    if(shape==1)d.z()=0;
    float len=shape==2?std::max({std::abs(d.x()),std::abs(d.y()),std::abs(d.z())}):d.length();
    if(len>1e-6f && len<=radius) p+=d*((1.15f/len-1)*factor);
  }
  return m;
}
}
MeshResult modifiers(int id,const Params &v,const Points &points,const std::vector<float> &radii) {
  float a=v[0],b=v[1],c=v[2],d=v[3];
  NativeMesh m;
  switch(id) {
    case 27:m=mirror(a,b);break;
    case 28:m=shell(a,b!=0,c);break;
    case 29:m=screw(points,a,int(b),int(c));break;
    case 30:m=weld(a,b,c!=0);break;
    case 31:m=box();m.vertices=points;for(int i=0;i<int(a);i++) m=refine(m,b!=0);break;
    case 32:m=skin(points,radii,int(b));break;
#ifdef BLAB_EIGEN
    case 33:return smoothCompare(v);
#endif
    case 35:m=frame(a,b,c!=0);break;
    case 36:m=arrayCopies(a,int(b),c!=0,d);break;
    case 37:m=hinge(a,b,c);break;
    case 38:m=castShape(points.at(0),a,b,int(c));break;
    default:throw std::runtime_error("Unsupported modifier");
  }
  auto r=m.finish();
  if(id==29) checkMesh(r.nf==(points.size()-1)*int(b)*(a?int(c):1),"Screw count");
  if(id==30) checkMesh(r.nv==(!c&&a<=b?6:8),"Weld count");
  if(id==31) checkMesh(r.nf==6*(1<<(2*int(a))) && r.volume>=0,"Cage subdivision");
  if(id==32) checkMesh(r.nf>0 && r.volume>0,"Skin closure");
  if(id==35) checkMesh(r.volume>0,"Wireframe closure");
  if(id==36 && !c) checkMesh(r.nf==6*int(b),"Array count");
  if(id==38) checkMesh(r.nf==384,"Cast topology");
  return r;
}
