#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{25,"BooleanExact",{
    {"Offset X",0.8f,0.05f,1.95f},
    {"Operation",0.0f,0,2,"Difference\0Union\0Intersect\0"}
  }});
}
