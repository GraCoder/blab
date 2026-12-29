#include "View.h"
#include <osgViewer/imgui/imgui.h>
#include <BLI_math_geom.h>
using namespace lab;
#include <algorithm>
#include <numeric>
#include <array>
#include <cmath>

struct Node {
  P lo{FLT_MAX,FLT_MAX,FLT_MAX},hi{-FLT_MAX,-FLT_MAX,-FLT_MAX};
  int first,last,left=-1,right=-1;
};
struct Tree {
  Points mesh;
  std::vector<int> ids;
  std::vector<Node> nodes;
  int build(int first,int last) {
    Node n;
    n.first=first; n.last=last;
    for(int i=first;i<last;++i) for(int j=0;j<3;++j) {
      auto p=mesh[3*ids[i]+j];
      for(int k=0;k<3;++k) {
        n.lo[k]=std::min(n.lo[k],p[k]);
        n.hi[k]=std::max(n.hi[k],p[k]);
      }
    }
    if(last-first>4) {
      P span=n.hi-n.lo;
      int axis=span.x()>span.y()?0:1;
      if(span.z()>span[axis]) axis=2;
      auto center=[&](int i){return (mesh[3*i]+mesh[3*i+1]+mesh[3*i+2])[axis];};
      int mid=(first+last)/2;
      std::nth_element(ids.begin()+first,ids.begin()+mid,ids.begin()+last,
                       [&](int i,int j){return center(i)<center(j);});
      n.left=build(first,mid);
      n.right=build(mid,last);
    }
    nodes.push_back(n);
    return int(nodes.size())-1;
  }
  Tree() {
    for(int i=-1;i<=1;++i) for(int j=-1;j<=1;++j) {
      for(P p:cube()) mesh.push_back(p*.5f+P(i*1.3f,j*1.3f,0));
    }
    ids.resize(mesh.size()/3);
    std::iota(ids.begin(),ids.end(),0);
    build(0,int(ids.size()));
  }
  P origin{.2f,.1f,2},dir{0,0,-1};
  int tested,visited,level=2;
  float nearest;
  Points boxes;
  void visit(int index,int depth,bool brute) {
    auto &n=nodes[index];
    if(!brute) {
      ++visited;
      if(depth==level) {
        auto corner=[&](int i){return P(i&1?n.hi.x():n.lo.x(),i&2?n.hi.y():n.lo.y(),i&4?n.hi.z():n.lo.z());};
        for(int i=0;i<8;i++) for(int bit:{1,2,4}) if(!(i&bit))
          boxes.insert(boxes.end(),{corner(i),corner(i|bit)});
      }
      float t;
      // 平行射线落在盒面时，为浮点误差保留余量。
      const P pad(1e-5f,1e-5f,1e-5f);
      if(!blender::isect_ray_aabb_v3_simple(origin.ptr(),dir.ptr(),(n.lo-pad).ptr(),(n.hi+pad).ptr(),&t,nullptr) || t>nearest) return;
      if(n.left>=0) {
        visit(n.left,depth+1,false);
        visit(n.right,depth+1,false);
        return;
      }
    }
    for(int i=n.first;i<n.last;++i) {
      ++tested;
      auto p=&mesh[3*ids[i]];
      float t;
      if(blender::isect_ray_tri_v3(origin.ptr(),dir.ptr(),p->ptr(),p[1].ptr(),p[2].ptr(),&t,nullptr))
        nearest=std::min(nearest,t);
    }
  }
  float query(bool brute=false) {
    tested=visited=0;
    nearest=FLT_MAX;
    boxes.clear();
    visit(int(nodes.size())-1,0,brute);
    return nearest;
  }
};
int main(int argc,char **argv) {
  Tree tree;
  for(int i=-20;i<=20;++i) for(int j=-20;j<=20;++j) {
    tree.origin=P(i*.1f,j*.1f,2);
    float expected=tree.query(true);
    if(tree.query()!=expected) return 1;
  }
  tree.origin=P(.2f,.1f,2);
  if(tree.query()!=1.5f || tree.tested>=int(tree.ids.size())) return 2;
  auto build=[&]{
    Scene s{"BVH traversal"};
    s.mesh(tree.mesh,blue);
    float t=tree.query();
    if(!tree.boxes.empty()) s.lines(tree.boxes,orange);
    P end=tree.origin+tree.dir*(t==FLT_MAX?3:t);
    s.lines({tree.origin,end},gold);
    if(t!=FLT_MAX) s.points({end},gold);
    return s;
  };
  return show(argc,argv,{build()},[&](Scene &s){
    ImGui::SetNextItemWidth(220);
    bool changed=ImGui::SliderFloat2("Ray XY",tree.origin.ptr(),-2,2);
    changed|=ImGui::SliderInt("Box level",&tree.level,0,5);
    if(changed) s=build();
    ImGui::Text("Nodes %d   Triangles %d / %d",tree.visited,tree.tested,int(tree.ids.size()));
    return changed;
  });
}
