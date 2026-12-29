#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{20,"Extrude",{
    {"Distance",0.8f,0.05f,1.6f},
    {"Mode",2.0f,0,2,"Vertex\0Edge\0Face\0"}
  }});
}
