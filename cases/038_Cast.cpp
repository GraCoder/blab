#include "ModifierLab.h"

int main(int argc,char **argv) {
  return runModifier(argc,argv,{38,"Cast",{
    {"Radius",1.800f,0.400f,3.000f},
    {"Factor",0.800f,0.000f,1.000f},
    {"Shape",0.000f,0,2,"Sphere\0Cylinder\0Cuboid\0"}
  }},"Drag center / wheel radius");
}
