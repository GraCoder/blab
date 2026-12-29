#include "View.h"
using namespace lab;
int main(int argc,char **argv) {
  Scene s{"Inputs"},a{"A"},b{"B"};
  a.mesh(cube(),blue);
  b.mesh(cube({.8f,-.6f,.7f}),orange);
  s.batches=a.batches;
  s.batches.insert(s.batches.end(),b.batches.begin(),b.batches.end());
  return show(argc,argv,{s,a,b});
}
