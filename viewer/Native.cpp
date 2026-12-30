#include "Native.h"
#include <array>
using namespace lab;

NativeMesh box() {
  NativeMesh m;
  for(int i=0;i<8;i++) m.add(P(i&1?1:-1,i&2?1:-1,i&4?1:-1));
  m.faces={{0,2,3,1},{4,5,7,6},{0,1,5,4},{2,6,7,3},{0,4,6,2},{1,3,7,5}};
  return m;
}

// 相邻面共用边界点。用整型网格坐标作键，避免浮点接缝。
NativeMesh gridCube(int steps,float smooth) {
  NativeMesh base=box(),out;
  std::map<std::array<int,3>,int> ids;
  for(auto &f:base.faces) {
    P a=base.vertices[f[0]],u=base.vertices[f[1]]-a,v=base.vertices[f[3]]-a;
    auto sample=[&](int i,int j){
      P p=a*float(steps)+u*float(i)+v*float(j);
      auto [it,created]=ids.try_emplace({int(p.x()),int(p.y()),int(p.z())},int(out.vertices.size()));
      if(created) {
        p/=float(steps);
        out.add(p*(1+smooth*(std::sqrt(3.f)/p.length()-1)));
      }
      return it->second;
    };
    for(int j=0;j<steps;j++) for(int i=0;i<steps;i++)
      out.faces.push_back({sample(i,j),sample(i+1,j),sample(i+1,j+1),sample(i,j+1)});
  }
  return out;
}

// 凹多边形在生成时已三角化，剩下的凸面按扇形显示。线框只画原始拓扑边。
MeshResult NativeMesh::finish() const {
  MeshResult r;
  r.vertices=vertices;r.nv=int(vertices.size());r.nf=int(faces.size());
  for(P p:vertices) checkMesh(std::isfinite(p.length2()),"Non-finite coordinate");
  std::map<Edge,std::pair<int,int>> incidence;
  double volume=0;
  for(auto &f:faces) {
    checkMesh(f.size()>=3,"Invalid polygon");
    int prev=f.back();
    for(int i:f) {
      checkMesh(i>=0 && i<r.nv && prev!=i,"Invalid polygon index");
      auto &count=incidence[edgeKey(prev,i)];
      count.first++;count.second+=prev<i?1:-1;prev=i;
    }
    P a=vertices[f[0]];
    for(size_t i=2;i<f.size();i++) {
      P b=vertices[f[i-1]],c=vertices[f[i]];
      if(((b-a)^(c-a)).length2()<1e-18f) continue;
      r.triangles.insert(r.triangles.end(),{a,b,c});
      volume+=double(a*(b^c))/6;
    }
  }
  checkMesh(!r.triangles.empty(),"Empty mesh");
  for(auto e:edges) incidence.try_emplace(e);
  bool closed=true;
  for(auto &[edge,count]:incidence) {
    r.edges.insert(r.edges.end(),{vertices.at(edge.first),vertices.at(edge.second)});
    closed&=count.first==2 && count.second==0;
  }
  r.ne=int(incidence.size());
  if(closed) r.volume=float(std::abs(volume));
  return r;
}
