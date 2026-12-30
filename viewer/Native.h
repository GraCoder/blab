#pragma once
#include "BlenderLab.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <numbers>
#include <stdexcept>

using Edge=std::pair<int,int>;
using Face=std::vector<int>;
using Params=std::vector<float>;
inline Edge edgeKey(int a,int b) {return std::minmax(a,b);}
inline void checkMesh(bool ok,const char *msg) {if(!ok) throw std::runtime_error(msg);}
struct NativeMesh {
  lab::Points vertices;
  std::vector<Face> faces;
  std::vector<Edge> edges;
  int add(lab::P p) {vertices.push_back(p);return int(vertices.size())-1;}
  MeshResult finish() const;
};
NativeMesh box();
NativeMesh gridCube(int steps,float smooth);
MeshResult topology(int id,const Params &v);
MeshResult modifiers(int id,const Params &v,const lab::Points &points,const std::vector<float> &radii);
MeshResult smoothCompare(const Params &v);
