#include "BlenderLab.h"
#include <osgViewer/imgui/imgui.h>
#include <windows.h>
#include <array>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace lab;

namespace {
struct Handle {
  HANDLE h=nullptr;
  Handle()=default;
  Handle(const Handle&)=delete;
  ~Handle(){close();}
  void close(){if(h) CloseHandle(h); h=nullptr;}
};
// 一个窗口复用一个 Blender 进程，输入管道关闭时后台脚本退出。
struct Blender : MeshResult {
  Handle process,input,output;
  std::string buffer;
  Blender() {
    SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
    Handle in,out;
    if(!CreatePipe(&in.h,&input.h,&sa,0) || !CreatePipe(&output.h,&out.h,&sa,0) ||
       !SetHandleInformation(input.h,HANDLE_FLAG_INHERIT,0) || !SetHandleInformation(output.h,HANDLE_FLAG_INHERIT,0))
      throw std::runtime_error("Cannot create Blender pipes");
    STARTUPINFOW si{};
    si.cb=sizeof(si);
    si.dwFlags=STARTF_USESTDHANDLES;
    si.hStdInput=in.h;
    si.hStdOutput=si.hStdError=out.h;
    PROCESS_INFORMATION pi{};
    std::wstring cmd=L"\"" BLENDER_EXE L"\" -b --factory-startup --disable-autoexec --python-exit-code 1 --python \"" BLENDER_SCRIPT L"\"";
    if(!CreateProcessW(nullptr,cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi))
      throw std::runtime_error("Cannot start Blender. Check BLENDER_EXECUTABLE in CMake.");
    process.h=pi.hProcess;
    CloseHandle(pi.hThread);
  }
  ~Blender(){input.close(); WaitForSingleObject(process.h,3000);}
  std::string line() {
    auto deadline=GetTickCount64()+60000;
    for(;;) {
      auto pos=buffer.find('\n');
      if(pos!=std::string::npos) {
        auto text=buffer.substr(0,pos);
        buffer.erase(0,pos+1);
        if(!text.empty() && text.back()=='\r') text.pop_back();
        if(text=="ERROR") throw std::runtime_error("Blender operation failed");
        return text;
      }
      char bytes[8192];
      DWORD available=0,count=0;
      if(!PeekNamedPipe(output.h,nullptr,0,nullptr,&available,nullptr)) throw std::runtime_error("Blender exited");
      if(!available) {
        if(GetTickCount64()>deadline) throw std::runtime_error("Blender timeout");
        Sleep(1);
        continue;
      }
      if(!ReadFile(output.h,bytes,sizeof bytes,&count,nullptr) || !count) throw std::runtime_error("Read failed");
      buffer.append(bytes,count);
    }
  }
  template<class Values> void compute(int id,const Values &values) {
    std::ostringstream request;
    request<<id;
    for(float x:values) request<<' '<<x;
    request<<'\n';
    auto msg=request.str();
    DWORD sent=0;
    if(!WriteFile(input.h,msg.data(),DWORD(msg.size()),&sent,nullptr) || sent!=msg.size())
      throw std::runtime_error("Write failed");
    std::string header;
    while(!(header=line()).starts_with("BLAB ")) std::cerr<<header<<'\n';
    int nt;
    if(!(std::istringstream(header.substr(5))>>nv>>ne>>nf>>nt>>volume) || nv<=0 || nv>100000 ||
       ne<=0 || ne>300000 || nf<=0 || nt<=0 || nt>300000) throw std::runtime_error("Bad mesh header");
    vertices.resize(nv);
    for(auto &p:vertices) {
      if(!(std::istringstream(line())>>p.x()>>p.y()>>p.z()) || !std::isfinite(p.length2()))
        throw std::runtime_error("Invalid vertex");
    }
    auto indices=[&](Points &points,int rows,int width){
      points.clear();
      for(int i=0;i<rows;++i) {
        std::istringstream row(line());
        for(int j=0;j<width;++j) {
          int index;
          if(!(row>>index)) throw std::runtime_error("Missing mesh index");
          points.push_back(vertices.at(index));
        }
      }
    };
    indices(edges,ne,2);
    indices(triangles,nt,3);
    if(line()!="END") throw std::runtime_error("Incomplete Blender response");
  }
};
}

Evaluate startBlender() {
  return [worker=std::make_shared<Blender>()](int id,const std::vector<float> &args)->MeshResult {
    worker->compute(id,args);
    return std::move(static_cast<MeshResult&>(*worker));
  };
}

bool Param::edit(float &x) const {
  ImGui::SetNextItemWidth(175);
  if(!choices && !integer) return ImGui::SliderFloat(label,&x,lo,hi,"%.3f",ImGuiSliderFlags_AlwaysClamp);
  int i=int(x);
  bool changed=choices?ImGui::Combo(label,&i,choices):ImGui::SliderInt(label,&i,int(lo),int(hi),"%d",ImGuiSliderFlags_AlwaysClamp);
  x=float(i);
  return changed;
}

int runLab(int argc,char **argv,const Experiment &e) try {
  Blender blender;
  std::array<float,3> defaults{};
  for(size_t i=0;i<e.params.size();++i) defaults[i]=e.params[i].initial;
  auto values=defaults;
  bool wire=true,points=false;
  auto build=[&]{
    Scene s{e.name};
    s.surface(blender.triangles,blue);
    if(wire) s.lines(blender.edges,Color(.09,.16,.23,1));
    if(points) s.points(blender.vertices,gold);
    return s;
  };
  if(argc>1 && std::string(argv[1])=="--test") {
    for(size_t i=0;i<e.params.size();++i) {
      auto &p=e.params[i];
      for(float x:{p.lo,p.hi}) {
        auto sample=defaults;
        sample[i]=x;
        blender.compute(e.id,sample);
      }
      if(p.choices && p.hi==2) {
        auto sample=defaults;
        sample[i]=1;
        blender.compute(e.id,sample);
      }
    }
  }
  blender.compute(e.id,values);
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
    if(changed) blender.compute(e.id,values);
    if(changed || redraw) s=build();
    ImGui::Text("V %d    E %d    F %d",blender.nv,blender.ne,blender.nf);
    if(blender.volume>=0) ImGui::Text("Volume %.4f",blender.volume);
    return changed || redraw;
  });
} catch(const std::exception &ex) {
  std::cerr<<ex.what()<<std::endl;
  return 4;
}
