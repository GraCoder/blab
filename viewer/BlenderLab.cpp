#include "Native.h"
#include <osgViewer/imgui/imgui.h>
#include <iostream>
using namespace lab;

bool Param::edit(float &x) const {
  ImGui::SetNextItemWidth(175);
  if(!choices && !integer) return ImGui::SliderFloat(label,&x,lo,hi,"%.3f",ImGuiSliderFlags_AlwaysClamp);
  int i=int(x);
  bool changed=choices?ImGui::Combo(label,&i,choices):ImGui::SliderInt(label,&i,int(lo),int(hi),"%d",ImGuiSliderFlags_AlwaysClamp);
  x=float(i);
  return changed;
}

int runLab(int argc,char **argv,const Experiment &e) try {
  MeshResult mesh;
  std::vector<float> defaults(3);
  for(size_t i=0;i<e.params.size();++i) defaults[i]=e.params[i].initial;
  auto values=defaults;
  bool wire=true,points=false;
  auto build=[&]{
    Scene s{e.name};
    s.surface(mesh.triangles,blue);
    if(wire) s.lines(mesh.edges,Color(.09,.16,.23,1));
    if(points) s.points(mesh.vertices,gold);
    return s;
  };
  if(argc>1 && std::string(argv[1])=="--test") {
    for(size_t i=0;i<e.params.size();++i) {
      auto &p=e.params[i];
      for(float x:{p.lo,p.hi}) {
        auto sample=defaults;
        sample[i]=x;
        mesh=topology(e.id,sample);
      }
      if(p.choices && p.hi==2) {
        auto sample=defaults;
        sample[i]=1;
        mesh=topology(e.id,sample);
      }
    }
  }
  mesh=topology(e.id,values);
  return show(argc,argv,{build()},[&](Scene &s){
    bool changed=false;
    for(size_t i=0;i<e.params.size();++i) {
      if(e.id==24 && values[2]!=0 && i<2) {
        if(values[2]==2 && i==1) {
          int passes=int(values[1])-1;
          if(ImGui::SliderInt("Iterations",&passes,1,3)) {values[1]=float(passes+1);changed=true;}
        }
        continue;
      }
      changed|=e.params[i].edit(values[i]);
    }
    if(ImGui::Button("Reset")) {values=defaults; changed=true;}
    ImGui::SameLine();
    bool redraw=ImGui::Checkbox("Edges",&wire);
    ImGui::SameLine();
    redraw|=ImGui::Checkbox("Points",&points);
    if(changed) mesh=topology(e.id,values);
    if(changed || redraw) s=build();
    ImGui::Text("V %d    E %d    F %d",mesh.nv,mesh.ne,mesh.nf);
    if(mesh.volume>=0) ImGui::Text("Volume %.4f",mesh.volume);
    return changed || redraw;
  });
} catch(const std::exception &ex) {
  std::cerr<<ex.what()<<std::endl;
  return 4;
}
