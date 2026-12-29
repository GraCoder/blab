#include "BlenderLab.h"

int main(int argc,char **argv) {
  return runLab(argc,argv,{18,"BMeshSplit",{
    {"Factor",0.4f,0.05f,0.95f},
    {"Split",1.0f,0,1,"Edge\0Edge + face\0"}
  }});
}
