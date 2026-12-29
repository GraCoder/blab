#include <BLI_math_vector.hh>
#include <iostream>
int main() {
  using namespace blender;
  const float3 x(1,0,0), y(0,1,0);
  const auto n = math::cross(x,y);
  std::cout << "x cross y = " << n.x << ' ' << n.y << ' ' << n.z << '\n';
  return n == float3(0,0,1) && math::dot(x,y)==0 ? 0 : 1;
}
