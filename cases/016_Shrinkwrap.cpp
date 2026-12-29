#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{16,"Shrinkwrap",{
    {"Offset",0.05f,0.0f,0.35f},
    {"Grid",12.0f,3.0f,28.0f,nullptr,true}
  }});
}
