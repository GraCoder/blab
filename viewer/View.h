#pragma once
#include <osg/Vec3>
#include <osg/Vec4>
#include <string>
#include <functional>
#include <vector>
namespace osg { class Camera; }
namespace osgGA { class GUIEventAdapter; }
namespace lab {
using P=osg::Vec3;
using Points=std::vector<P>;
using Color=osg::Vec4;
inline const Color blue(.24,.68,1,1), orange(1,.48,.17,1), gold(1,.92,.22,1);
struct Scene {
  std::string label;
  struct Batch { unsigned mode; Points vertices; Color color; };
  std::vector<Batch> batches;
  void surface(const Points &triangles, Color color);
  void mesh(const Points &triangles, Color color);
  void lines(Points pairs, Color color);
  void points(Points vertices, Color color);
};
Points cube(P center={});
// 在 Update 中绘制控件。参数变化时填充 replacement 并返回 true。
using Panel=std::function<bool(Scene &replacement)>;
// 返回 true 拦截相机操作。填充 replacement 时更新当前场景。
using Interaction=std::function<bool(const osgGA::GUIEventAdapter &,const osg::Camera &,Scene &replacement)>;
using Smoke=std::function<int(osg::Camera &,const std::function<void()> &)>;
int show(int argc,char **argv,const std::vector<Scene> &steps,Panel panel={},Interaction interaction={},Smoke smoke={});
}
