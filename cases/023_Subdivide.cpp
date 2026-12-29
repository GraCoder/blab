#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{23,"Subdivide",{
    {"Cuts",3.0f,1.0f,12.0f,nullptr,true},
    {"Smooth",0.6f,0.0f,1.0f}
  }});
}
