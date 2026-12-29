#include "View.h"
#include <manifold/manifold.h>
#include <iostream>
using namespace lab;
using namespace manifold;
int main(int argc,char **argv) {
  auto a=Manifold::Cube({2,2,2},true);
  auto b=a.Translate({.8,-.6,.7});
  std::vector<Scene> steps{{"A - B"},{"Union"},{"Intersection"},{"Inputs"}};
  steps[3].mesh(cube(),blue);
  steps[3].mesh(cube({.8f,-.6f,.7f}),orange);
  // 两个立方体的重叠长度分别为 1.2、1.4 和 1.3。
  constexpr double overlap=1.2*1.4*1.3;
  const double expected[]={8-overlap,16-overlap,overlap};
  int i=0;
  for(auto op:{OpType::Subtract,OpType::Add,OpType::Intersect}) {
    auto result=a.Boolean(b,op);
    auto mesh=result.GetMeshGL();
    double volume=result.Volume();
    std::cout<<steps[i].label<<" volume = "<<volume<<std::endl;
    if(result.Status()!=Manifold::Error::NoError || !(std::abs(volume-expected[i])<1e-5)) return 1;
    Points t;
    for(auto index:mesh.triVerts) {
      auto p=&mesh.vertProperties.at(index*mesh.numProp);
      t.emplace_back(p[0],p[1],p[2]);
    }
    steps[i++].mesh(t,blue);
  }
  return show(argc,argv,steps);
}
