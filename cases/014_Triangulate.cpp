#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{14,"Triangulate",{
    {"Notch",1.0f,0.1f,1.9f},
    {"Method",0.0f,0,1,"Ear clip\0Beauty\0"}
  }});
}
