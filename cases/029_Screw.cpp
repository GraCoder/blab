#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{29,"Screw",{
    {"Pitch",0.000f,-1.000f,1.000f},
    {"Steps",24.000f,6.000f,48.000f,nullptr,true},
    {"Turns",1.000f,1.000f,3.000f,nullptr,true}
  }},"Drag profile / Shift+click add");
}
