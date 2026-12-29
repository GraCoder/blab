#include "View.h"
using namespace lab;
int main(int argc,char **argv) {
  Scene s{"XYZ"};
  s.lines({{}, {2,0,0}},Color(1,.2,.2,1));
  s.lines({{}, {0,2,0}},Color(.3,1,.4,1));
  s.lines({{}, {0,0,2}},blue);
  s.points({{}},gold);
  return show(argc,argv,{s});
}
