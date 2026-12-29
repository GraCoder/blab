#include "View.h"
#include <osg/Camera>
#include <osgGA/GUIEventAdapter>
#include <osgViewer/imgui/imgui.h>
#include <BLI_math_geom.h>
#include <algorithm>
#include <optional>
#include <cmath>
using namespace lab;
using Event=osgGA::GUIEventAdapter;
using Matrix=osg::Matrixd;

namespace {
enum Target {Auto,Vertex,Edge,Face};
const char *names[]={"Auto","Vertex","Edge","Face"};
const int faces[][4]={{0,2,3,1},{4,5,7,6},{0,1,5,4},{2,6,7,3},{0,4,6,2},{1,3,7,5}};
P vertex(int i){return P(i&1?1:-1,i&2?1:-1,i&4?1:-1);}
struct Hit {
  int kind=Auto,index=-1;
  P point;
};
Matrix windowMatrix(const osg::Camera &c) {
  return c.getViewMatrix()*c.getProjectionMatrix()*c.getViewport()->computeWindowMatrix();
}
struct Picker {
  Matrix window,inverse;
  explicit Picker(Matrix m):window(m),inverse(Matrix::inverse(m)) {}
  // 从窗口近、远裁剪面反投影，保留最前方的真实面。
  Hit ray(double x,double y) const {
    auto nearPoint=osg::Vec3d(x,y,0)*inverse;
    auto farPoint=osg::Vec3d(x,y,1)*inverse;
    P start=nearPoint,dir=farPoint-nearPoint;
    float distance=dir.normalize();
    Hit hit;
    for(int f=0;f<6;++f) for(int k=1;k<=2;++k) {
      const auto &v=faces[f];
      float t;
      if(blender::isect_ray_tri_v3(start.ptr(),dir.ptr(),vertex(v[0]).ptr(),vertex(v[k]).ptr(),
                                  vertex(v[k+1]).ptr(),&t,nullptr) && t<distance) {
        distance=t;
        hit={Face,f,start+dir*t};
      }
    }
    return hit;
  }
  Hit pick(float x,float y,int mode,float radius) const {
    if(mode==Face) return ray(x,y);
    P cursor(x,y,0);
    Hit best;
    for(int kind:{Vertex,Edge}) {
      if(mode!=Auto && mode!=kind) continue;
      float limit=radius*radius;
      for(int i=0;i<8;++i) for(int bit:{1,2,4}) {
        if(kind==Vertex && bit!=1) continue;
        if(kind==Edge && (i&bit)) continue;
        P a=vertex(i),b=kind==Vertex?a:vertex(i|bit);
        auto pa=osg::Vec4d(a.x(),a.y(),a.z(),1)*window;
        auto pb=osg::Vec4d(b.x(),b.y(),b.z(),1)*window;
        if(pa.w()<=0 || pb.w()<=0) continue;
        P u(pa.x()/pa.w(),pa.y()/pa.w(),0),v(pb.x()/pb.w(),pb.y()/pb.w(),0),pixel=u;
        float t=0;
        if(kind==Edge) t=blender::closest_to_line_segment_v3(pixel.ptr(),cursor.ptr(),u.ptr(),v.ptr());
        float d=(pixel-cursor).length2();
        if(d>limit) continue;
        // 屏幕空间插值需要用齐次 w 校正，斜边上的点才会跟随鼠标。
        float s=float(t*pa.w()/((1-t)*pb.w()+t*pa.w()));
        P q=a+(b-a)*s;
        auto projected=osg::Vec3d(q)*window;
        if(projected.z()<0 || projected.z()>1) continue;
        // 对凸立方体，候选所在的任一面朝向观察者即可见。
        auto eyeSide=osg::Vec3d(pixel.x(),pixel.y(),0)*inverse;
        bool visible=false;
        for(int axis=0;axis<3;++axis)
          if(a[axis]==b[axis] && a[axis]*eyeSide[axis]>1) visible=true;
        if(!visible) continue;
        limit=d;
        best={kind,kind==Vertex?i:i*8+bit,q};
      }
      if(best.kind) return best;
    }
    return mode==Auto?ray(x,y):Hit{};
  }
};

struct Snap {
  int mode=Auto;
  float radius=14;
  Hit hover;
  Points placed;
  bool dragging=false,dirty=false;
  float x=0,y=0;
  std::optional<Matrix> previous;
  Scene scene() const {
    Scene s{"Mouse snap"};
    Points edges,vertices;
    for(int f=0;f<6;f++) {
      Points triangles;
      for(int k:{0,1,2,0,2,3}) triangles.push_back(vertex(faces[f][k]));
      s.surface(triangles,hover.kind==Face && hover.index==f?orange:blue);
    }
    for(int i=0;i<8;i++) {
      vertices.push_back(vertex(i));
      for(int bit:{1,2,4}) if(!(i&bit)) edges.insert(edges.end(),{vertex(i),vertex(i|bit)});
    }
    s.lines(edges,Color(.06,.13,.2,1));
    s.points(vertices,Color(.78,.9,1,1));
    if(!placed.empty()) {
      P p=placed.back();
      // 三轴短线让落点在顶点或边上仍然可辨。
      Points marker;
      for(int i=0;i<3;++i) {
        P axis;
        axis[i]=.065f;
        marker.insert(marker.end(),{p-axis,p+axis});
      }
      s.lines(marker,gold);
      s.points({p},orange);
    }
    if(hover.kind==Edge) {
      int a=hover.index/8,b=a|(hover.index%8);
      s.lines({vertex(a),vertex(b)},gold);
    }
    if(hover.kind) s.points({hover.point},gold);
    return s;
  }
  bool event(const Event &e,const osg::Camera &camera,Scene &out) {
    auto type=e.getEventType();
    if(type==Event::KEYDOWN) {
      int key=e.getKey();
      if(key=='a'||key=='v'||key=='e'||key=='f') {
        mode=key=='a'?Auto:key=='v'?Vertex:key=='e'?Edge:Face;
        dirty=true;
      } else if(key==Event::KEY_BackSpace) {
        if(!placed.empty()) placed.pop_back();
        out=scene();
      } else return false;
      return true;
    }
    bool push=type==Event::PUSH && e.getButton()==Event::LEFT_MOUSE_BUTTON;
    bool release=type==Event::RELEASE && e.getButton()==Event::LEFT_MOUSE_BUTTON;
    if(release && ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse) {
      bool cancel=dragging;
      dragging=false;
      previous.reset();
      hover={};
      out=scene();
      return cancel;
    }
    if(type!=Event::MOVE && type!=Event::FRAME && !push && !release && type!=Event::DRAG) return false;
    if(!camera.getViewport()) return false;
    auto m=windowMatrix(camera);
    if(type==Event::FRAME) {
      if(!previous || (!dirty && *previous==m)) return false;
    } else {
      x=e.getX(); y=e.getY();
    }
    previous=m;
    dirty=false;
    auto next=Picker(m).pick(x,y,mode,radius);
    bool consumed=dragging;
    if(push) consumed=dragging=next.kind && !(e.getModKeyMask()&Event::MODKEY_ALT);
    if(release && dragging) {
      dragging=false;
      if(next.kind) placed.push_back(next.point);
    }
    if(next.kind!=hover.kind || next.index!=hover.index || next.point!=hover.point || (release && consumed)) {
      hover=next;
      out=scene();
    }
    return consumed && type!=Event::FRAME;
  }
  bool panel(Scene &out) {
    ImGui::SetNextItemWidth(145);
    dirty|=ImGui::Combo("Target",&mode,"Auto\0Vertex\0Edge\0Face\0");
    ImGui::SetNextItemWidth(145);
    dirty|=ImGui::SliderFloat("Radius",&radius,4,36,"%.0f px",ImGuiSliderFlags_AlwaysClamp);
    ImGui::TextUnformatted("A / V / E / F   Switch mode");
    ImGui::TextUnformatted("Drag to snap   Alt+drag orbit");
    ImGui::Separator();
    ImGui::Text("%s  %s",dragging?"Drag":"Hover",hover.kind?names[hover.kind]:"--");
    auto coords=[](P p){ImGui::Text("%+.3f  %+.3f  %+.3f",p.x(),p.y(),p.z());};
    if(hover.kind) coords(hover.point); else ImGui::TextUnformatted("--");
    if(placed.empty()) return false;
    ImGui::TextUnformatted("Placed");
    coords(placed.back());
    if(ImGui::Button("Undo")) {placed.pop_back();out=scene();return true;}
    ImGui::SameLine();
    if(ImGui::Button("Clear")) {placed.clear();out=scene();return true;}
    return false;
  }
};
}

static int test() {
  osg::ref_ptr<osg::Camera> c=new osg::Camera;
  c->setViewport(0,0,960,680);
  c->setViewMatrixAsLookAt({5,-7,5},{0,0,0},{0,0,1});
  c->setProjectionMatrixAsPerspective(30,960./680,.1,100);
  auto m=windowMatrix(*c);
  Picker picker(m);
  auto at=[&](P p,int mode=Auto){auto w=osg::Vec3d(p)*m;return picker.pick(w.x(),w.y(),mode,14);};
  if(at(vertex(5)).kind!=Vertex || at(vertex(2),Vertex).kind!=Auto) return 1;
  P mid(.3f,-1,1);
  auto edge=at(mid);
  if(edge.kind!=Edge || (edge.point-mid).length()>1e-4f) return 2;
  auto face=at({.1f,.1f,1});
  if(face.kind!=Face || std::abs(face.point.z()-1)>1e-4 || picker.pick(0,0,Auto,14).kind) return 3;
  auto w=osg::Vec3d(vertex(5))*m;
  if(!picker.pick(w.x()+12,w.y(),Vertex,14).kind || picker.pick(w.x()+16,w.y(),Vertex,14).kind) return 4;
  c->setViewport(0,0,1440,900);
  c->setProjectionMatrixAsPerspective(45,1440./900,.1,100);
  m=windowMatrix(*c);
  Picker resized(m);
  w=osg::Vec3d(vertex(5))*m;
  if(!resized.pick(w.x()+12,w.y(),Vertex,14).kind || resized.pick(w.x()+16,w.y(),Vertex,14).kind) return 8;
  Snap snap;
  Scene result;
  osg::ref_ptr<Event> e=new Event;
  e->setButton(Event::LEFT_MOUSE_BUTTON);
  auto send=[&](Event::EventType type,P p){
    auto pixel=osg::Vec3d(p)*m;
    e->setX(pixel.x()); e->setY(pixel.y()); e->setEventType(type);
    return snap.event(*e,*c,result);
  };
  if(!send(Event::PUSH,vertex(5)) || !send(Event::DRAG,mid) || !send(Event::RELEASE,mid) ||
     snap.placed.size()!=1 || (snap.placed.back()-mid).length()>1e-4f) return 5;
  e->setModKeyMask(Event::MODKEY_ALT);
  if(send(Event::PUSH,vertex(5))) return 6;
  e->setModKeyMask(0);
  if(!send(Event::PUSH,vertex(5)) || !send(Event::RELEASE,{8,8,0}) || snap.placed.size()!=1 || snap.dragging) return 9;
  e->setKey(Event::KEY_BackSpace);
  if(!send(Event::KEYDOWN,mid) || !snap.placed.empty()) return 10;
  return 0;
}
int main(int argc,char **argv) {
  if(argc>1 && std::string(argv[1])=="--test") if(int code=test()) return code;
  Snap snap;
  int status=show(argc,argv,{snap.scene()},
    [&](Scene &s){return snap.panel(s);},
    [&](const Event &e,const osg::Camera &c,Scene &s){return snap.event(e,c,s);});
  if(!status && argc>1 && std::string(argv[1])=="--smoke" && (snap.placed.size()!=1 || snap.dragging)) return 7;
  return status;
}
