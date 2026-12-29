#pragma once
#include "View.h"
#include <memory>
struct MeshResult {
  int nv=0,ne=0,nf=0;
  float volume=-1;
  lab::Points vertices,edges,triangles;
};
using Evaluate=std::function<MeshResult(int,const std::vector<float>&)>;
Evaluate startBlender();
struct Param {
  const char *label;
  float initial,lo,hi;
  const char *choices=nullptr;
  bool integer=false;
  bool edit(float &x) const;
};
struct Experiment {
  int id;
  const char *name;
  std::vector<Param> params;
};
int runLab(int argc,char **argv,const Experiment &experiment);
