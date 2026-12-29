#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{36,"Array",{
    {"Step",1.050f,0.550f,1.300f},
    {"Count",3.000f,2.000f,6.000f,nullptr,true},
    {"Merge",0.000f,0,1,"Off\0On\0"},
    {"Rise",0.000f,-0.450f,0.450f}
  }},"Drag copy / wheel count");
}
