#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{22,"Inset",{
    {"Thickness",0.3f,0.03f,0.9f},
    {"Depth",0.2f,-0.8f,0.8f}
  }});
}
