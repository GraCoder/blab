#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{33,"SmoothCompare",{
    {"Peak",0.750f,0.000f,1.400f},
    {"Passes",3.000f,1.000f,10.000f,nullptr,true},
    {"Strength",0.450f,0.050f,1.000f},
    {"Preserve",1.000f,0,1,"Off\0On\0"}
  }},"Drag peak / wheel passes");
}
