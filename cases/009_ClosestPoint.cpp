#include "View.h"
#include <osgViewer/imgui/imgui.h>
#include <BLI_math_geom.h>
using namespace lab;

const P a(-2,-1,0), b(2,-1,0), c(0,2,0);
static P closest(P p) {
  P q;
  blender::closest_on_tri_to_point_v3(q.ptr(),p.ptr(),a.ptr(),b.ptr(),c.ptr());
  return q;
}
int main(int argc,char **argv) {
  if(closest({0,0,1}).length()>1e-5f || closest({0,-2,1})!=P(0,-1,0) || closest({0,3,-1})!=c) return 1;
  P p(0,0,1),q;
  auto build=[&]{
    q=closest(p);
    Scene s{"Closest point"};
    s.mesh({a,b,c},blue);
    s.lines({p,q},gold);
    s.points({p},orange);
    s.points({q},gold);
    return s;
  };
  return show(argc,argv,{build()},[&](Scene &s){
    ImGui::SetNextItemWidth(260);
    bool changed=ImGui::SliderFloat3("XYZ",p.ptr(),-3,3);
    if(ImGui::Button("Face")) {p=P(0,0,1); changed=true;}
    ImGui::SameLine();
    if(ImGui::Button("Edge")) {p=P(0,-2,1); changed=true;}
    ImGui::SameLine();
    if(ImGui::Button("Vertex")) {p=P(0,2.5f,1); changed=true;}
    if(changed) s=build();
    ImGui::Text("Q (%.2f, %.2f, %.2f)",q.x(),q.y(),q.z());
    ImGui::Text("Distance %.3f",(p-q).length());
    return changed;
  });
}
