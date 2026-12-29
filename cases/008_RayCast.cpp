#include "View.h"
#include <osgViewer/imgui/imgui.h>
#include <BLI_math_geom.h>
using namespace lab;

const P a(-2,-1,0), b(2,-1,0), c(0,2,0);
int main(int argc,char **argv) {
  P origin(0,0,2),dir(0,0,-1);
  float t{},uv[2]{};
  auto cast=[&](P d){
    return blender::isect_ray_tri_v3(origin.ptr(),d.ptr(),a.ptr(),b.ptr(),c.ptr(),&t,uv);
  };
  if(cast({1,0,0}) || cast({0,0,1}) || cast({2,0,-1})) return 1;
  if(!cast(dir) || t!=2 || (a*(1-uv[0]-uv[1])+b*uv[0]+c*uv[1]).length()>1e-5f) return 2;
  bool hit;
  auto build=[&]{
    Scene s{"Ray cast"};
    s.mesh({a,b,c},blue);
    hit=cast(dir);
    P end=origin+dir*(hit?t:3.f);
    s.lines({origin,end},hit?gold:orange);
    s.points({origin},orange);
    if(hit) s.points({end},gold);
    return s;
  };
  return show(argc,argv,{build()},[&](Scene &s){
    ImGui::SetNextItemWidth(240);
    bool changed=ImGui::SliderFloat2("Origin XY",origin.ptr(),-2,2);
    changed|=ImGui::SliderFloat("Tilt X",&dir.x(),-1,1);
    if(ImGui::Button("Reset")) {origin=P(0,0,2); dir=P(0,0,-1); changed=true;}
    if(changed) s=build();
    if(hit) ImGui::Text("t %.2f   ABC %.2f %.2f %.2f",t,1-uv[0]-uv[1],uv[0],uv[1]);
    else ImGui::TextUnformatted("Miss");
    return changed;
  });
}
