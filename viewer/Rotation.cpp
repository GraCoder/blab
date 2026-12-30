// SPDX-License-Identifier: GPL-2.0-or-later
// 旋转矩阵分解与等价欧拉角。XYZ 顺序，R = Rz(z) * Ry(y) * Rx(x)，
// 与 Blender mat3_normalized_to_eul2 / compatible_eul 的思路一致。
#include "Rotation.h"
#include <cfloat>
#include <cmath>

namespace eulerlab {
namespace {
constexpr float pi = 3.14159265358979323846f;
constexpr float twoPi = 2 * pi;

float l1(const Vec3 &e) { return std::abs(e[0]) + std::abs(e[1]) + std::abs(e[2]); }

Vec3 unwrapNear(Vec3 c, const Vec3 &old) {
  for (int i = 0; i < 3; ++i) c[i] += twoPi * std::round((old[i] - c[i]) / twoPi);
  return c;
}

float distance2(const Vec3 &a, const Vec3 &b) {
  float s = 0;
  for (int i = 0; i < 3; ++i) {
    const float d = a[i] - b[i];
    s += d * d;
  }
  return s;
}
}  // namespace

Mat3 fromEuler(const Vec3 &e) {
  const float sx = std::sin(e[0]), cx = std::cos(e[0]);
  const float sy = std::sin(e[1]), cy = std::cos(e[1]);
  const float sz = std::sin(e[2]), cz = std::cos(e[2]);
  return {{
      {cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx},
      {sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx},
      {-sy, cy * sx, cy * cx},
  }};
}

void toEuler2(const Mat3 &m, Vec3 &e1, Vec3 &e2) {
  // m[2][0] = -sin(y)，hypot(m[0][0], m[1][0]) = |cos(y)|
  const float cy = std::hypot(m[0][0], m[1][0]);
  if (cy > 16.0f * FLT_EPSILON) {
    e1[0] = std::atan2(m[2][1], m[2][2]);
    e1[1] = std::atan2(-m[2][0], cy);
    e1[2] = std::atan2(m[1][0], m[0][0]);

    e2[0] = std::atan2(-m[2][1], -m[2][2]);
    e2[1] = std::atan2(-m[2][0], -cy);
    e2[2] = std::atan2(-m[1][0], -m[0][0]);
  }
  else {
    // 万向锁：x 与 z 退化为一组，固定 z = 0。
    if (m[2][0] <= 0) {  // y = +pi/2
      e1[0] = std::atan2(m[0][1], m[1][1]);
      e1[1] = pi / 2;
    }
    else {  // y = -pi/2
      e1[0] = std::atan2(-m[0][1], m[1][1]);
      e1[1] = -pi / 2;
    }
    e1[2] = 0;
    e2 = e1;
  }
}

Vec3 toEuler(const Mat3 &m) {
  Vec3 e1{}, e2{};
  toEuler2(m, e1, e2);
  return l1(e1) <= l1(e2) ? e1 : e2;
}

float wrapAngle(float a) {
  a = std::fmod(a + pi, twoPi);
  if (a <= 0) a += twoPi;
  return a - pi;
}

Vec3 compatible(Vec3 e, const Vec3 &old) {
  // 同一旋转有两组等价欧拉角：e 与 (x+pi, pi-y, z+pi)，再各自加 2pi 整数倍。
  const Vec3 flipped{wrapAngle(e[0] + pi), wrapAngle(pi - e[1]), wrapAngle(e[2] + pi)};
  const Vec3 a = unwrapNear(e, old);
  const Vec3 b = unwrapNear(flipped, old);
  return distance2(b, old) < distance2(a, old) ? b : a;
}

float maxStep(const Vec3 &a, const Vec3 &b) {
  float d = 0;
  for (int i = 0; i < 3; ++i) d = std::max(d, std::abs(a[i] - b[i]));
  return d;
}
}
