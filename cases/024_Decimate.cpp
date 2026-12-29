#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{24,"Decimate",{
    {"Ratio",0.35f,0.05f,1.0f},
    {"Level",3.0f,2.0f,4.0f,nullptr,true},
    {"Mode",0,0,2,"Collapse\0Planar\0Unsubdivide\0"}
  }});
}
