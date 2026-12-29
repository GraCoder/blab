#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{30,"Weld",{
    {"Gap",0.160f,0.000f,0.600f},
    {"Distance",0.090f,0.001f,0.500f},
    {"Mode",0.000f,0,1,"All\0Connected\0"}
  }},"Drag right patch to close gap");
}
