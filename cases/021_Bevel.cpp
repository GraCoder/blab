#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{21,"Bevel",{
    {"Width",0.3f,0.02f,0.85f},
    {"Segments",4.0f,1.0f,12.0f,nullptr,true},
    {"Profile",0.5f,0.1f,0.9f}
  }});
}
