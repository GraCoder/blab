#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{19,"BisectPlane",{
    {"Height",0.0f,-0.8f,0.8f},
    {"Tilt",0.45f,-1.0f,1.0f},
    {"Keep",0.0f,0,1,"Above\0Below\0"}
  }});
}
