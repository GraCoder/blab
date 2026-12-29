#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{26,"SimpleDeform",{
    {"Amount",1.400f,-2.600f,2.600f},
    {"Mode",0.000f,0,3,"Twist\0Bend\0Taper\0Stretch\0"},
    {"Lower",-1.250f,-1.500f,-0.450f},
    {"Upper",1.250f,0.450f,1.500f}
  }},"Drag body or limit rings");
}
