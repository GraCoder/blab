#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{34,"Remesh",{
    {"Spacing",1.250f,0.700f,2.200f},
    {"Voxel",0.160f,0.090f,0.320f},
    {"Adaptivity",0.000f,0.000f,0.600f}
  }},"Drag apart / wheel voxel size");
}
