#include "View.h"
#include <osgViewer/imgui/imgui.h>
#include <BLI_math_geom.h>
using namespace lab;

#include <algorithm>
#include <cmath>

// 平面 z + slope * (x+y) = height。只检查立方体的 12 条真实边。
static Points section(float height,float slope) {
  P center(0,0,height), n(slope,slope,1);
  Points result;
  auto add=[&](P p){
    for(auto q:result) if((p-q).length2()<1e-12f) return;
    result.push_back(p);
  };
  for(int i=0;i<8;++i) {
    P a(i&1?1:-1,i&2?1:-1,i&4?1:-1);
    float da=(a-center)*n;
    if(da==0) add(a);
    for(int j=0;j<3;++j) if(!(i&(1<<j))) {
      P b=a,hit;
      b[j]=1;
      // BLI 求无限直线交点，先排除同侧端点。
      if(da*((b-center)*n)<0 && blender::isect_line_plane_v3(hit.ptr(),a.ptr(),b.ptr(),center.ptr(),n.ptr())) add(hit);
    }
  }
  if(result.size()>2) {
    P mean;
    for(P p:result) mean+=p;
    mean/=float(result.size());
    // 法线 z 分量恒为 1，投到 XY 平面仍是凸多边形。
    auto angle=[mean](P p){return std::atan2(p.y()-mean.y(),p.x()-mean.x());};
    std::sort(result.begin(),result.end(),[&](P p,P q){return angle(p)<angle(q);});
  }
  return result;
}
int main(int argc,char **argv) {
  if(section(0,0).size()!=4 || section(1,0).size()!=4 || !section(2,0).empty() ||
     section(0,1).size()!=6 || section(3,1).size()!=1 || section(1,1).size()!=3) return 1;
  float height=0,slope=1;
  int count;
  float perimeter;
  auto build=[&]{
    Scene s{"Cube section"};
    s.mesh(cube(),blue);
    Points ring=section(height,slope),edges;
    count=int(ring.size());
    perimeter=0;
    for(int i=0;i<count && count>1;++i) {
      P a=ring[i],b=ring[(i+1)%count];
      edges.insert(edges.end(),{a,b});
      perimeter+=(a-b).length();
    }
    if(!edges.empty()) s.lines(edges,gold);
    if(count) s.points(ring,gold);
    return s;
  };
  Scene initial=build();
  if(std::abs(perimeter-6*std::sqrt(2.f))>1e-5f) return 2;
  return show(argc,argv,{initial},[&](Scene &s){
    ImGui::TextUnformatted("z + slope * (x+y) = height");
    bool changed=ImGui::SliderFloat("Height",&height,-3,3);
    changed|=ImGui::SliderFloat("Slope",&slope,-1,1);
    if(ImGui::Button("Square")) {height=slope=0; changed=true;}
    ImGui::SameLine();
    if(ImGui::Button("Hexagon")) {height=0; slope=1; changed=true;}
    if(changed) s=build();
    ImGui::Text("Vertices %d   Perimeter %.3f",count,perimeter);
    return changed;
  });
}
