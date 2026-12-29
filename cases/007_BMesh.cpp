#include "View.h"
#include <bmesh_class.hh>
using namespace lab;
using namespace blender;
int main(int argc,char **argv) {
  // 单三角形的局部拓扑。所有对象固定在栈上，无需 BMesh 内存池。
  BMVert v[3]{};
  BMEdge e[3]{};
  BMLoop l[3]{};
  BMFace f{};
  f.len=3; f.l_first=l;
  Points t={{-1,-1,0},{1,-1,0},{0,1,0}};
  for(int i=0;i<3;++i) {
    int next=(i+1)%3, prev=(i+2)%3;
    for(int d=0;d<3;++d) v[i].co[d]=t[i][d];
    v[i].e=&e[i];
    e[i].v1=&v[i]; e[i].v2=&v[next]; e[i].l=&l[i];
    e[i].v1_disk_link={&e[prev],&e[prev]};
    e[i].v2_disk_link={&e[next],&e[next]};
    l[i].v=&v[i]; l[i].e=&e[i]; l[i].f=&f;
    l[i].next=&l[next]; l[i].prev=&l[prev];
    l[i].radial_next=l[i].radial_prev=&l[i];
  }
  std::vector<Scene> steps;
  auto p=f.l_first;
  for(int i=0;i<f.len;++i,p=p->next) {
    if(p->prev->next!=p || p->e->v2!=p->next->v || p->v!=&v[i]) return 1;
    Scene s{"Loop "+std::to_string(i)};
    s.mesh(t,blue);
    auto a=p->v->co,b=p->next->v->co;
    s.lines({{a[0],a[1],a[2]},{b[0],b[1],b[2]}},gold);
    s.points({{a[0],a[1],a[2]}},gold);
    steps.push_back(s);
  }
  return p==f.l_first ? show(argc,argv,steps) : 1;
}
