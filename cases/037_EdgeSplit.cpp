#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{37,"EdgeSplit",{
    {"Angle",65.000f,0.000f,135.000f},
    {"Threshold",40.000f,1.000f,130.000f},
    {"Separate",0.120f,0.000f,0.350f}
  }},"Drag hinge / wheel threshold");
}
