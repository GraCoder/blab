#include "View.h"
using namespace lab;
int main(int argc,char **argv) {
  Scene s{"Cube"};
  auto t=cube();
  if(t.size()!=36) return 1;
  s.mesh(t,blue);
  return show(argc,argv,{s});
}
