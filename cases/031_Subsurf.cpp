#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{31,"Subsurf",{
    {"Level",2.000f,1.000f,3.000f,nullptr,true},
    {"Method",0.000f,0,1,"Catmull-Clark\0Simple\0"}
  }},"Drag cage / wheel level");
}
