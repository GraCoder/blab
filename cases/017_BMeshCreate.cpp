#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{17,"BMeshCreate",{
    {"Sides",6.0f,3.0f,32.0f,nullptr,true},
    {"Radius",1.0f,0.3f,1.6f},
    {"Height",2.0f,0.2f,3.0f}
  }});
}
