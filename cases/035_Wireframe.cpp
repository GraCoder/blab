#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{35,"Wireframe",{
    {"Thickness",0.180f,0.025f,0.450f},
    {"Offset",0.000f,-1.000f,1.000f},
    {"Replace",1.000f,0,1,"Off\0On\0"}
  }},"Drag struts to resize");
}
