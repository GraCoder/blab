#include "View.h"
#include <BLI_math_geom.h>
#include <iostream>
using namespace lab;
int main(int argc,char **argv) {
  auto a=cube(), b=cube({.8f,-.6f,.7f});
  Scene input{"Inputs"}, hits{"Triangle pairs"}, cut{"Cut segments"}, contour{"Contour"};
  input.mesh(a,blue);
  input.mesh(b,orange);
  Points segments;
  // 穷举 12 x 12 对三角形，独立展示求交阶段。没有合并共线段。
  for(size_t i=0;i<a.size();i+=3) for(size_t j=0;j<b.size();j+=3) {
    float x[3][3], y[3][3];
    for(int k=0;k<3;++k) for(int d=0;d<3;++d) {
      x[k][d]=a[i+k][d]; y[k][d]=b[j+k][d];
    }
    P p,q;
    int count;
    if(!blender::isect_tri_tri_v3_ex(x,y,p.ptr(),q.ptr(),&count) || (p-q).length()<1e-6f) continue;
    hits.mesh({a[i],a[i+1],a[i+2]},blue);
    hits.mesh({b[j],b[j+1],b[j+2]},orange);
    segments.insert(segments.end(),{p,q});
  }
  float length=0;
  for(size_t i=0;i<segments.size();i+=2) length+=(segments[i]-segments[i+1]).length();
  std::cout<<"Cut length = "<<length<<std::endl;
  if(std::abs(length-7.8f)>1e-4f) return 1;
  cut.batches=input.batches;
  for(auto s:{&cut,&contour}) {
    s->lines(segments,gold);
    s->points(segments,gold);
  }
  return show(argc,argv,{input,hits,cut,contour});
}
