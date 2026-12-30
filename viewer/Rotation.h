#pragma once
#include <array>

// 旋转矩阵与等价欧拉角（XYZ 顺序，R = Rz * Ry * Rx）。
namespace eulerlab {
using Vec3 = std::array<float, 3>;
using Mat3 = std::array<std::array<float, 3>, 3>;  // 行主序，列向量

Mat3 fromEuler(const Vec3 &e);
void toEuler2(const Mat3 &m, Vec3 &e1, Vec3 &e2);
Vec3 toEuler(const Mat3 &m);
Vec3 compatible(Vec3 e, const Vec3 &old);
float wrapAngle(float a);
float maxStep(const Vec3 &a, const Vec3 &b);
}
