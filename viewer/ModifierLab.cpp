#include "ModifierLab.h"
#include <osg/Camera>
#include <osgGA/GUIEventAdapter>
#include <osgViewer/GraphicsWindow>
#include <osgViewer/imgui/imgui.h>
#include <algorithm>
#include <cmath>
#include <future>
#include <iostream>
#include <BLI_math_geom.h>
#include "Deform.inl"
using namespace lab;
using Event=osgGA::GUIEventAdapter;
namespace {
using Args=std::vector<float>;
struct Node { P p; float radius=.17f; int parent=0; };
struct State {
  Args v=Args(4);
  std::vector<Node> nodes;
  Args pack() const {
    Args data=v;
    for(auto &n:nodes) data.insert(data.end(),{n.p.x(),n.p.y(),n.p.z(),n.radius,float(n.parent)});
    return data;
  }
};
State initial(const Experiment &e) {
  State s;
  for(size_t i=0;i<e.params.size();++i) s.v[i]=e.params[i].initial;
  switch(e.id) {
    case 29:s.nodes={{{.72f,0,-1}},{{1,0,-.55f}},{{.93f,0,.25f}},{{.42f,0,.75f}},{{.5f,0,1.15f}}};break;
    case 31:for(int i=0;i<8;i++) s.nodes.push_back({P(i&1?1:-1,i&2?1:-1,i&4?1:-1)});break;
    case 32:s.nodes={{{0,0,0},.24f},{{0,0,-1.35f},.28f},{{-1,0,1}},{{1,0,1}}};break;
    case 38:s.nodes={{{0,0,0}}};break;
  }
  return s;
}

// Z 轴限位。Bend 绕 Y 轴，其余模式沿 Z 轴。
P deform(P p,const Args &v) {
  float limits[]={v[2],v[3]},cut[3]={};
  float factor=v[0]/(limits[1]-limits[0]);
  if(std::abs(factor)<1e-6f) return p;
  blender::axis_limit(2,limits,p.ptr(),cut);
  switch(int(v[1])) {
    case 0:blender::simpleDeform_twist(factor,2,cut,p.ptr());break;
    case 1:blender::simpleDeform_bend(factor,1,cut,p.ptr());break;
    case 2:blender::simpleDeform_taper(factor,2,cut,p.ptr());break;
    case 3:blender::simpleDeform_stretch(factor,2,cut,p.ptr());break;
  }
  return p;
}
MeshResult column(int,const Args &v) {
  MeshResult m;
  auto quad=[&](int a,int b,int c,int d){
    for(int i:{a,b,c,a,c,d}) m.triangles.push_back(m.vertices[i]);
    ++m.nf;
  };
  for(int j=0;j<=36;j++) {
    for(int i=0;i<4;i++) m.vertices.push_back(deform({i==1||i==2?.55f:-.55f,i<2?-.35f:.35f,j/12.f-1.5f},v));
    for(int i=0;i<4;i++) {
      int a=j*4+i,b=j*4+(i+1)%4;
      m.edges.insert(m.edges.end(),{m.vertices[a],m.vertices[b]});
      if(j) {
        m.edges.insert(m.edges.end(),{m.vertices[a-4],m.vertices[a]});
        quad(a-4,b-4,b,a);
      }
    }
  }
  quad(3,2,1,0);quad(144,145,146,147);
  m.ne=int(m.edges.size()/2); m.nv=int(m.vertices.size());
  return m;
}

struct Cursor {
  osg::Matrixd window,inv;
  osg::Vec3d nearPt,dir;
  float x,y;
  Cursor(const osg::Camera &c,float x,float y):x(x),y(y) {
    window=c.getViewMatrix()*c.getProjectionMatrix()*c.getViewport()->computeWindowMatrix();
    inv=osg::Matrixd::inverse(window);
    nearPt=osg::Vec3d(x,y,0)*inv;
    dir=osg::Vec3d(x,y,1)*inv-nearPt;
    dir.normalize();
  }
  P plane(P anchor,P normal) const {
    double d=dir*osg::Vec3d(normal);
    if(std::abs(d)<1e-4) return anchor;
    return nearPt+dir*(((osg::Vec3d(anchor)-nearPt)*osg::Vec3d(normal))/d);
  }
  P screen(P anchor) const {
    return osg::Vec3d(x,y,(osg::Vec3d(anchor)*window).z())*inv;
  }
  int pick(const Points &handles) const {
    double best=16*16;
    int index=-1;
    for(int i=0;i<int(handles.size());++i) {
      auto p=osg::Vec3d(handles[i])*window;
      double d=(p.x()-x)*(p.x()-x)+(p.y()-y)*(p.y()-y);
      if(d<best && p.z()>=0 && p.z()<=1) {index=i;best=d;}
    }
    return index;
  }
  bool hits(const MeshResult &m) const {
    P start=nearPt,direction=dir;
    for(size_t i=0;i<m.triangles.size();i+=3) {
      auto t=&m.triangles[i];float distance;
      if(blender::isect_ray_tri_v3(start.ptr(),direction.ptr(),t->ptr(),t[1].ptr(),t[2].ptr(),&distance,nullptr)) return true;
    }
    return false;
  }
};
void ring(Scene &s,P center,float radius,bool vertical=false) {
  Points lines;
  for(int i=0;i<48;++i) for(int k:{i,i+1}) {
    float a=k*6.2831853f/48, u=radius*std::cos(a),w=radius*std::sin(a);
    lines.push_back(center+(vertical?P(u,0,w):P(u,w,0)));
  }
  s.lines(lines,orange);
}

struct Editor {
  const Experiment &e;
  const char *hint;
  int id;
  State state,origin;
  std::vector<State> history;
  Evaluate evaluate;
  MeshResult mesh;
  std::future<MeshResult> pending;
  std::string error;
  bool queued=false,wire=true,guides=true,drag=false;
  int selected=-1,axis=-1;
  float startX=0,startY=0;
  Editor(const Experiment &e,const char *hint):e(e),hint(hint),id(e.id),state(initial(e)),
    evaluate(id==26?Evaluate(column):startBlender()) {
    mesh=evaluate(id,state.pack());
  }
  void request() {
    error.clear();
    if(id==26) {mesh=column(id,state.v);return;}
    if(pending.valid()) {queued=true;return;}
    pending=std::async(std::launch::async,evaluate,id,state.pack());
  }
  bool poll(bool wait=false) {
    if(!pending.valid() || (!wait && pending.wait_for(std::chrono::seconds(0))!=std::future_status::ready)) return false;
    try {
      // 持续拖动时也显示已完成的预览。后续只计算最新的一组参数。
      mesh=pending.get();
    } catch(const std::exception &ex) {error=ex.what();}
    if(queued) {queued=false;request();}
    return true;
  }
  Points handles() const {
    auto &v=state.v;
    Points h;
    for(auto &n:state.nodes) h.push_back(n.p);
    switch(id) {
      case 26:return {{.8f,0,v[2]},{.8f,0,v[3]},deform({0,0,1.5f},v)};
      case 27:return {{-v[0],0,1}};
      case 28:return {{0,-1,v[0]*(1+v[2])*.5f}};
      case 30:return {{v[0],-1,0},{v[0],1,0}};
      case 33:return {{-.9f,0,v[0]*.8f},{.9f,0,v[0]*.8f}};
      case 34:return {{v[0]/2,0,.8f}};
      case 35:return {{1,-1,0}};
      case 36:return {P(v[0],0,v[3])*(v[1]-1)/2};
      case 37:return {{1.3f*std::cos(v[0]*.017453293f),0,1.3f*std::sin(v[0]*.017453293f)}};
    }
    return h;
  }
  Scene scene() const {
    Scene s{e.name};
    auto &v=state.v;
    if(id==33) {
      Points left,right;
      for(auto p:mesh.triangles) (p.x()<0?left:right).push_back(p);
      s.surface(left,blue);s.surface(right,orange);
    } else s.surface(mesh.triangles,blue);
    if(wire) s.lines(mesh.edges,Color(.06,.13,.2,1));
    if(!guides) return s;
    Points h=handles(),lines;
    switch(id) {
      case 26:for(int i:{2,3}) ring(s,{0,0,v[i]},.8f);break;
      case 27:{float x=-v[0];lines={{x,-1,-.6f},{x,1,-.6f},{x,1,-.6f},{x,1,1},{x,1,1},{x,-1,1},{x,-1,1},{x,-1,-.6f}};break;}
      case 29:
        s.lines({{0,0,-1.6f},{0,0,1.6f}},orange);
        for(size_t i=1;i<h.size();i++) lines.insert(lines.end(),{h[i-1],h[i]});
        break;
      case 30:lines={{0,-1,0},{0,1,0},h[0],h[1]};break;
      case 31:for(int i=0;i<8;++i) for(int bit:{1,2,4}) if(!(bit&i)) lines.insert(lines.end(),{h[i],h[i|bit]});break;
      case 32:for(size_t i=1;i<h.size();i++) lines.insert(lines.end(),{h[state.nodes[i].parent],h[i]});break;
      case 33:for(P p:h) lines.insert(lines.end(),{P(p.x(),0,0),p});break;
      case 36:lines={-h[0],h[0]};break;
      case 37:lines={{0,-1,0},{0,1,0}};break;
      case 38:ring(s,h[0],v[0]);ring(s,h[0],v[0],true);break;
    }
    if(!lines.empty()) s.lines(lines,gold);
    s.points(h,gold);
    if(selected>=0 && selected<int(h.size())) ring(s,h[selected],.105f,true);
    return s;
  }
  void remember(const State &old) {
    if(history.size()>=64) history.erase(history.begin());
    history.push_back(old);
  }
  void undo() {
    if(history.empty()) return;
    state=history.back();history.pop_back();selected=-1;request();
  }
  void set(int param,float value) {
    auto &p=e.params[param];
    state.v[param]=std::clamp(p.integer?std::round(value):value,p.lo,p.hi);
  }
  void move(const Cursor &cursor,const osg::Camera &camera) {
    Cursor start(camera,startX,startY);
    auto &v=origin.v;
    float dx=cursor.x-startX,dy=cursor.y-startY;
    P delta=cursor.screen({})-start.screen({});
    if(selected>=0 && !state.nodes.empty()) {
      auto &node=state.nodes[selected];
      auto p=origin.nodes[selected].p;
      delta=cursor.screen(p)-start.screen(p);
      if(id==29) delta=cursor.plane(p,{0,1,0})-start.plane(p,{0,1,0});
      if(axis>=0) for(int i=0;i<3;i++) if(i!=axis) delta[i]=0;
      node.p=p+delta;
      for(int i=0;i<3;i++) node.p[i]=std::clamp(node.p[i],-2.f,2.f);
      if(id==29) {
        node.p.x()=std::max(.08f,node.p.x());
        float lo=selected?state.nodes[selected-1].p.z()+.04f:-2;
        float hi=selected+1<int(state.nodes.size())?state.nodes[selected+1].p.z()-.04f:2;
        node.p.z()=std::clamp(node.p.z(),lo,hi);
      }
      if(id==32) {
        for(int i=0;i<int(state.nodes.size());++i) {
          if(i!=selected && (node.p-state.nodes[i].p).length()<.12f) {
            node.p=selected<int(history.back().nodes.size())?p:state.nodes[node.parent].p+P(0,0,.45f);
            break;
          }
        }
      }
    } else switch(id) {
      case 26:if(selected==0 || selected==1) set(selected+2,v[selected+2]+delta.z());
              else set(0,v[0]+dx*.012f);break;
      case 27:set(0,v[0]-delta.x());break;
      case 28:set(0,v[0]+dy*.005f);break;
      case 29:set(0,v[0]+dy*.008f);break;
      case 30:set(0,v[0]+delta.x());break;
      case 33:set(0,v[0]+dy*.009f);break;
      case 34:set(0,v[0]+2*delta.x());break;
      case 35:set(0,v[0]+dx*.002f);break;
      case 36:set(0,v[0]+2*delta.x()/(v[1]-1));set(3,v[3]+2*delta.z()/(v[1]-1));break;
      case 37:set(0,v[0]+dy*.6f);break;
      case 38:state.nodes[0].p=origin.nodes[0].p+delta;break;
    }
  }
  bool event(const Event &ev,const osg::Camera &camera,Scene &out) {
    auto type=ev.getEventType();
    if(type==Event::FRAME) {if(poll()) out=scene();return false;}
    if(type==Event::KEYDOWN) {
      int key=ev.getKey();
      if(!state.nodes.empty() && (key=='x'||(key=='y' && id!=29)||(key=='z' && !(ev.getModKeyMask()&Event::MODKEY_CTRL)))) {
        axis=axis==key-'x'?-1:key-'x';return true;
      }
      if(drag) return false;
      if(key==Event::KEY_BackSpace || (key=='z' && (ev.getModKeyMask()&Event::MODKEY_CTRL))) undo();
      else if(key=='r') {remember(state);state=initial(e);selected=-1;request();}
      else return false;
      out=scene();return true;
    }
    if(!camera.getViewport()) return false;
    if(type!=Event::PUSH && type!=Event::DRAG && type!=Event::RELEASE && type!=Event::SCROLL) return false;
    // GuiViewer 对按下和移动事件做了翻转，滚轮事件可能仍采用窗口左上角原点。
    float y=ev.getY();
    if(ev.getMouseYOrientation()==Event::Y_INCREASING_DOWNWARDS) y=camera.getViewport()->height()-1-y;
    Cursor cursor(camera,ev.getX(),y);
    int hit=guides?cursor.pick(handles()):-1;
    if(type==Event::SCROLL && !drag) {
      if(ev.getModKeyMask()&Event::MODKEY_ALT) return false;
      float step=ev.getScrollingMotion()==Event::SCROLL_UP?1.f:-1.f;
      if(hit<0 && !cursor.hits(mesh)) return false;
      State old=state;
      if(id==32 && hit>=0) {
        selected=hit;
        auto &r=state.nodes[hit].radius;
        r=std::clamp(r+.025f*step,.06f,.4f);
      } else {
        int index=(id==31||id==38)?0:(id==29||id==33||id==34||id==36||id==37)?1:-1;
        if(index<0) return false;
        set(index,state.v[index]+step*(id==34?.01f:id==38?.1f:id==37?5.f:1.f));
      }
      remember(old);request();out=scene();return true;
    }
    if(type==Event::PUSH && ev.getButton()==Event::LEFT_MOUSE_BUTTON && !(ev.getModKeyMask()&Event::MODKEY_ALT)) {
      bool add=ev.getModKeyMask()&Event::MODKEY_SHIFT;
      if(add && id==29 && state.nodes.size()<32) {
        auto p=cursor.plane({},{0,1,0});
        if(p.x()>.08f && p.x()<2 && std::abs(p.z())<1.95f) {
          for(auto &n:state.nodes) if(std::abs(n.p.z()-p.z())<.05f) return true;
          remember(state);
          auto it=std::lower_bound(state.nodes.begin(),state.nodes.end(),p.z(),[](auto &n,float z){return n.p.z()<z;});
          selected=int(it-state.nodes.begin());
          state.nodes.insert(it,Node{p});request();out=scene();return true;
        }
      }
      if(hit<0 && (!cursor.hits(mesh) || id==31 || id==32)) return false;
      selected=hit;drag=true;startX=cursor.x;startY=cursor.y;
      remember(state);
      if(add && id==32 && hit>=0 && state.nodes.size()<24) {
        auto n=state.nodes[hit];
        n.parent=hit;n.p+=P(0,0,.45f);n.radius=std::max(.06f,n.radius*.8f);
        selected=int(state.nodes.size());state.nodes.push_back(n);
      }
      origin=state;
      if(id==32 && selected!=hit) origin.nodes[selected].p=state.nodes[hit].p;
      out=scene();return true;
    }
    if(drag && (type==Event::DRAG || type==Event::RELEASE)) {
      if(type==Event::RELEASE && ev.getButton()!=Event::LEFT_MOUSE_BUTTON) return false;
      if(type==Event::RELEASE && ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse) {
        drag=false;undo();out=scene();return true;
      }
      move(cursor,camera);
      if(type==Event::RELEASE) {
        drag=false;
        if(state.pack()==history.back().pack()) history.pop_back();
      }
      request();out=scene();return true;
    }
    return false;
  }
  bool panel(Scene &out) {
    ImGui::TextUnformatted(hint);
    if(id==32) ImGui::TextUnformatted("Wheel on node: radius");
    if(id==33) {
      ImGui::TextUnformatted("Blue: Smooth    Orange: Laplace");
      double volume[2]={};
      for(size_t i=0;i<mesh.triangles.size();i+=3) {
        auto t=&mesh.triangles[i];
        volume[t[0].x()>0]+=t[0]*(t[1]^t[2])/6.;
      }
      ImGui::Text("Volume  %.3f   /   %.3f",std::abs(volume[0]),std::abs(volume[1]));
    }
    if(id==29) ImGui::TextUnformatted("Drag surface: pitch");
    if(!state.nodes.empty()) ImGui::Text("%s   Axis %s",id==29?"X / Z":"X / Y / Z",axis<0?"Free":axis==0?"X":axis==1?"Y":"Z");
    bool changed=false;
    for(size_t i=0;i<e.params.size();++i) {
      auto old=state;
      changed|=e.params[i].edit(state.v[i]);
      if(e.params[i].choices ? state.v[i]!=old.v[i] : ImGui::IsItemActivated()) remember(old);
    }
    if(ImGui::Button("Reset")) {remember(state);state=initial(e);selected=-1;changed=true;}
    ImGui::SameLine();
    if(ImGui::Button("Undo")) {undo();out=scene();return true;}
    bool draw=ImGui::Checkbox("Edges",&wire);
    ImGui::SameLine();draw|=ImGui::Checkbox("Guides",&guides);
    if(changed) request();
    ImGui::Text("V %d   E %d   F %d",mesh.nv,mesh.ne,mesh.nf);
    if(mesh.volume>=0 && id!=33) ImGui::Text("Volume %.4f",mesh.volume);
    if(pending.valid()) ImGui::TextUnformatted("Updating...");
    if(!error.empty()) ImGui::TextWrapped("%s",error.c_str());
    if(draw || changed) out=scene();
    return draw || changed;
  }
  int smoke(osg::Camera &camera,const std::function<void()> &frame) {
    auto queue=dynamic_cast<osgViewer::GraphicsWindow*>(camera.getGraphicsContext())->getEventQueue();
    auto h=handles();
    auto p=osg::Vec3d(h.back())*Cursor(camera,0,0).window;
    float x=p.x(),y=p.y();
    bool flip=queue->getCurrentEventState()->getMouseYOrientation()==Event::Y_INCREASING_DOWNWARDS;
    if(flip) y=camera.getViewport()->height()-1-y;
    queue->mouseMotion(x,y);frame();frame();
    auto before=state.pack();
    auto view=camera.getViewMatrix();
    queue->mouseButtonPress(x,y,1);frame();
    for(int i=1;i<=3;++i) {queue->mouseMotion(x+8*i,y+(flip?-6:6)*i);frame();}
    queue->mouseButtonRelease(x+24,y+(flip?-18:18),1);frame();frame();
    while(poll(true)) {}
    if(drag || before==state.pack()) return 7;
    if(camera.getViewMatrix()!=view) return 8;
    if(!error.empty()) return 9;
    undo();while(poll(true)) {}
    if(before!=state.pack() || !error.empty()) return 10;
    if(id==29 || id==31 || id==32 || id==33 || id==34 || id==36 || id==37 || id==38) {
      queue->mouseMotion(x,y);frame();frame();
      queue->mouseScroll(Event::SCROLL_UP);frame();frame();
      while(poll(true)) {}
      if(before==state.pack() || !error.empty()) return 16;
      undo();while(poll(true)) {}
    }
    if(id==29 || id==32) {
      if(id==29) {
        auto pt=osg::Vec3d(.65,0,.5)*Cursor(camera,0,0).window;
        x=pt.x();y=flip?camera.getViewport()->height()-1-pt.y():pt.y();
      }
      queue->mouseMotion(x,y);frame();frame();
      queue->mouseButtonPress(x,y,1)->setModKeyMask(Event::MODKEY_SHIFT);frame();
      if(id==32) queue->mouseMotion(x+44,y+(flip?-28:28));
      frame();
      queue->mouseButtonRelease(id==32?x+44:x,id==32?y+(flip?-28:28):y,1);frame();frame();
      while(poll(true)) {}
      if(state.nodes.size()!=h.size()+1 || !error.empty()) return 17;
      undo();while(poll(true)) {}
    }
    return before==state.pack() && error.empty()?0:10;
  }
  int test() {
    for(size_t i=0;i<e.params.size();i++) {
      auto &p=e.params[i];
      Args tests={p.lo,p.hi};
      if(p.choices) for(int k=1;k<int(p.hi);k++) tests.push_back(float(k));
      for(float v:tests) {
        auto args=state.pack();args[i]=v;
        auto m=evaluate(id,args);
        if(!m.nf || m.triangles.empty()) return 11;
        for(auto point:m.vertices) if(!std::isfinite(point.length2())) return 12;
        if(id==27 && i==0 && m.nv!=(v==0?6:8)) return 13;
        if(id==37 && i==0 && m.nv!=(v==0?6:8)) return 14;
      }
    }
    if(id==26) {
      Args v={1.57079633f,0,-1,1};
      auto q=deform({1,0,1.5f},v);
      if((q-P(.70710678f,.70710678f,1.5f)).length()>1e-5f) return 15;
    }
    return 0;
  }
  int parity() {
    auto reference=startBlender();
    for(int mode=0;mode<4;++mode) for(float amount:{-.65f,0.f,1.1f}) {
      Args v={amount,float(mode),-.8f,1.2f};
      auto actual=column(26,v),expected=reference(26,v);
      if(actual.nv!=expected.nv) return 18;
      for(int i=0;i<actual.nv;i++) if((actual.vertices[i]-expected.vertices[i]).length()>1e-5f) {
        std::cerr<<"Mode "<<mode<<" amount "<<amount<<" vertex "<<i<<std::endl;
        return 19;
      }
    }
    return 0;
  }
};
}
int runModifier(int argc,char **argv,const Experiment &e,const char *hint) try {
  Editor editor(e,hint);
  if(e.id==26 && argc>1 && std::string(argv[1])=="--parity") return editor.parity();
  if(argc>1 && std::string(argv[1])=="--test") if(int code=editor.test()) return code;
  return show(argc,argv,{editor.scene()},[&](Scene &s){return editor.panel(s);},
    [&](auto &ev,auto &c,Scene &s){return editor.event(ev,c,s);},
    [&](auto &c,auto &frame){return editor.smoke(c,frame);});
} catch(const std::exception &ex) {
  std::cerr<<ex.what()<<std::endl;
  return 4;
}
