#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{28,"Solidify",{
    {"Thickness",0.240f,-0.600f,0.600f},
    {"Solver",0.000f,0,1,"Simple\0Complex\0"},
    {"Offset",0.000f,-1.000f,1.000f}
  }},"Drag rim to thicken");
}
