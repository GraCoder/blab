#include "View.h"
#include <osg/Geometry>
#include <osg/Geode>
#include <osg/LineWidth>
#include <osg/Point>
#include <osg/PolygonOffset>
#include <osg/Switch>
#include <osgGA/TrackballManipulator>
#include <osgViewer/Viewer>
#ifdef BLAB_GUI
#include <osgViewer/GuiViewer>
#include <osgViewer/imgui/imgui.h>
#endif
#include <iostream>
namespace lab {
Points cube(P center) {
  P v[8];
  for (int i=0;i<8;++i) v[i]=center+P(i&1?1:-1,i&2?1:-1,i&4?1:-1);
  Points out;
  // 从外侧看逆时针，沿每个四边形的 0-2 对角线拆分。
  const int faces[][4]={{0,2,3,1},{4,5,7,6},{0,1,5,4},{2,6,7,3},{0,4,6,2},{1,3,7,5}};
  for (auto &f:faces) for (int i:{0,1,2,0,2,3}) out.push_back(v[f[i]]);
  return out;
}
void Scene::surface(const Points &t,Color c) {
  batches.push_back({GL_TRIANGLES,t,c});
}
void Scene::mesh(const Points &t,Color c) {
  surface(t,c);
  Points edges;
  for (size_t i=0;i<t.size();++i) {
    edges.push_back(t[i]);
    edges.push_back(t.at(i%3==2?i-2:i+1));
  }
  lines(std::move(edges),Color(.09,.16,.23,1));
}
void Scene::lines(Points p,Color c) { batches.push_back({GL_LINES,std::move(p),c}); }
void Scene::points(Points p,Color c) { batches.push_back({GL_POINTS,std::move(p),c}); }
static osg::Geode *draw(const Scene &s) {
  auto node=new osg::Geode;
  for (auto &b:s.batches) {
    auto g=new osg::Geometry;
    node->addDrawable(g);
    auto verts=new osg::Vec3Array(b.vertices.begin(),b.vertices.end());
    auto colors=new osg::Vec4Array;
    g->setVertexArray(verts);
    g->setColorArray(colors,osg::Array::BIND_PER_VERTEX);
    g->addPrimitiveSet(new osg::DrawArrays(b.mode,0,int(verts->size())));
    auto state=g->getOrCreateStateSet();
    if (b.mode==GL_TRIANGLES) {
      state->setAttributeAndModes(new osg::PolygonOffset(1,1));
      for (size_t i=0;i<verts->size();i+=3) {
        auto p=&b.vertices[i];
        P n=(p[1]-p[0])^(p[2]-p[0]);
        n.normalize();
        Color c=b.color*(.68f+.32f*(n*P(.25,-.45,.85)));
        c.a()=1;
        for(int j=0;j<3;++j) colors->push_back(c);
      }
    } else {
      colors->assign(verts->size(),b.color);
      state->setAttributeAndModes(new osg::LineWidth(b.color==gold?4.f:1.5f));
      state->setAttributeAndModes(new osg::Point(9));
      if (b.color==gold) {
        state->setMode(GL_DEPTH_TEST,osg::StateAttribute::OFF);
        state->setRenderBinDetails(5,"RenderBin");
      }
    }
  }
  return node;
}
struct Select : osgGA::GUIEventHandler {
  osg::Switch *root;
  unsigned index=0;
  osg::Camera *camera;
  Interaction interaction;
  Select(osg::Switch *r,osg::Camera *c,Interaction f):root(r),camera(c),interaction(std::move(f)) {}
  void replace(const Scene &next) {
    auto child=draw(next);
    child->setName(root->getChild(index)->getName());
    root->setChild(index,child);
  }
  void select(unsigned i) {
    root->setSingleChildOn(index=i);
    std::cout << i+1 << "  " << root->getChild(i)->getName() << std::endl;
  }
  bool handle(const osgGA::GUIEventAdapter &e,osgGA::GUIActionAdapter &) override {
#ifdef BLAB_GUI
    if (ImGui::GetCurrentContext()) {
      auto &io=ImGui::GetIO();
      if(e.getEventType()==e.KEYDOWN && io.WantCaptureKeyboard) return false;
      if(io.WantCaptureMouse && e.getEventType()!=e.KEYDOWN && e.getEventType()!=e.RELEASE && e.getEventType()!=e.FRAME) return false;
    }
#endif
    if(interaction && !e.getHandled()) {
      Scene next;
      bool handled=interaction(e,*camera,next);
      if(!next.batches.empty()) replace(next);
      if(handled) return true;
    }
    if (e.getEventType()!=e.KEYDOWN) return false;
    unsigned n=root->getNumChildren();
    if (e.getKey()==e.KEY_Right) select((index+1)%n);
    else if (e.getKey()==e.KEY_Left) select((index+n-1)%n);
    else if (unsigned(e.getKey()-'1')<n) select(e.getKey()-'1');
    else return false;
    return true;
  }
};
#ifdef BLAB_GUI
struct Controls : osg::NodeCallback {
  osg::ref_ptr<Select> keys;
  Panel panel;
  unsigned frames=0;
  Controls(Select *k,Panel p):keys(k),panel(std::move(p)) {}
  void operator()(osg::Node *node,osg::NodeVisitor *nv) override {
    if (ImGui::GetCurrentContext()) {
      ++frames;
      auto root=keys->root;
      ImGui::SetNextWindowPos({12,12},ImGuiCond_Once);
      if (ImGui::Begin("BLab",nullptr,ImGuiWindowFlags_AlwaysAutoResize)) {
        for(unsigned i=0;i<root->getNumChildren();++i) {
          auto label=std::to_string(i+1)+"  "+root->getChild(i)->getName();
          if(ImGui::RadioButton(label.c_str(),i==keys->index)) keys->select(i);
        }
        if(panel) {
          ImGui::Separator();
          Scene next;
          if(panel(next)) keys->replace(next);
        }
      }
      ImGui::End();
    }
    traverse(node,nv);
  }
};
#endif
int show(int argc,char **argv,const std::vector<Scene> &steps,Panel panel,Interaction interaction,Smoke smoke) {
  osg::ref_ptr<osg::Switch> root=new osg::Switch;
  root->getOrCreateStateSet()->setMode(GL_LIGHTING,osg::StateAttribute::OFF);
  for(auto &s:steps) {
    auto node=draw(s);
    root->addChild(node);
    node->setName(s.label);
    if (!node->getBound().valid()) return 1;
  }
  if(steps.empty()) return 1;
  std::string arg=argc>1?argv[1]:"";
  if(arg=="--test") return 0;
#ifdef BLAB_GUI
  osgViewer::GuiViewer v;
  ImGui::GetIO().IniFilename=nullptr;
#else
  osgViewer::Viewer v;
#endif
  v.setThreadingModel(osgViewer::Viewer::SingleThreaded);
  v.setUpViewInWindow(80,80,960,680);
  v.getCamera()->setClearColor(Color(.065,.09,.13,1));
  v.setSceneData(root);
  auto camera=new osgGA::TrackballManipulator;
  camera->setHomePosition(P(5,-7,5),P(),P(0,0,1),false);
  v.setCameraManipulator(camera);
  auto keys=new Select(root,v.getCamera(),std::move(interaction));
  v.addEventHandler(keys);
#ifdef BLAB_GUI
  auto controls=new Controls(keys,std::move(panel));
  root->addUpdateCallback(controls);
#endif
  keys->select(0);
  v.realize();
  if(!v.isRealized()) return 2;
  osgViewer::Viewer::Windows windows;
  v.getWindows(windows);
  std::string title="BLab    ";
  for(size_t i=0;i<steps.size();++i) title+=std::to_string(i+1)+"  "+steps[i].label+"     ";
  for(auto w:windows) w->setWindowName(title);
  if(arg!="--smoke") return v.run();
  for(unsigned i=0;i<steps.size();++i) {keys->select(i); v.frame(); v.frame();}
#ifdef BLAB_GUI
  if(controls->frames!=2*steps.size()) return 3;
#endif
  if(smoke && !windows.empty()) return smoke(*v.getCamera(),[&]{v.frame();});
  if(keys->interaction && !windows.empty()) {
    auto queue=windows.front()->getEventQueue();
    queue->mouseMotion(480,340);
    // GuiViewer 在 NewFrame 之后才向 ImGui 投递位置，先让悬停状态同步。
    v.frame();
    v.frame();
    auto before=v.getCamera()->getViewMatrix();
    queue->mouseButtonPress(480,340,1);
    v.frame();
    queue->mouseMotion(525,365);
    v.frame();
    queue->mouseButtonRelease(525,365,1);
    v.frame();
    if(before!=v.getCamera()->getViewMatrix()) return 5;
    queue->mouseButtonPress(850,340,1);
    v.frame();
    queue->mouseMotion(890,380);
    v.frame();
    queue->mouseButtonRelease(890,380,1);
    v.frame();
    if(before==v.getCamera()->getViewMatrix()) return 6;
  }
  return windows.empty() || v.done();
}
}
