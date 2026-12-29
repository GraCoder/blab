#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{32,"Skin",{
    {"Smooth",0.350f,0.000f,1.000f},
    {"Subdivision",1.000f,0.000f,2.000f,nullptr,true}
  }},"Shift+drag node to branch");
}
