#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{27,"Mirror",{
    {"Plane",0.150f,0.000f,0.700f},
    {"Merge",0.040f,0.001f,0.300f}
  }},"Drag plane to join the seam");
}
