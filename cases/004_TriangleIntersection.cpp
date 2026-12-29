#include "View.h"
#include <BLI_math_geom.h>
using namespace lab;
int main(int argc,char **argv) {
  const float a[][3]={{-2,-1,0},{2,-1,0},{0,2,0}};
  const float b[][3]={{0,-2,-1},{0,2,-1},{0,0,1}};
  P p,q;
  int count;
  if(blender::isect_tri_tri_v3_ex(a,a,p.ptr(),q.ptr(),&count)) return 3;
  // F11 进入 Blender 的 math_geom.cc，比较两个 range 的重叠区间。
  if(!blender::isect_tri_tri_v3_ex(a,b,p.ptr(),q.ptr(),&count)) return 1;
  if((p+q).length()>1e-5 || std::abs(std::abs(p.y())-1)>1e-5) return 2;
  Scene s{"Intersection"};
  auto point=[](auto x){return P(x[0],x[1],x[2]);};
  for(auto v:{a,b}) s.mesh({point(v[0]),point(v[1]),point(v[2])},v==a?blue:orange);
  s.lines({p,q},gold);
  s.points({p,q},gold);
  return show(argc,argv,{s});
}
