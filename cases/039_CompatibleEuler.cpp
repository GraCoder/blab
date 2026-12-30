#include "View.h"
#include "Rotation.h"
#include <osgViewer/imgui/imgui.h>
#include <algorithm>
#include <cmath>
#include <vector>
using namespace lab;
using namespace eulerlab;

namespace {
constexpr float tau = 6.28318530717958647692f;
constexpr int N = 240;
const char *pathNames[] = {"Z spin (wrap)", "Tumble (gimbal)", "Fixed axis (sweep)"};
const char *pathChoices = "Z spin (wrap)\0Tumble (gimbal)\0Fixed axis (sweep)\0";

Vec3 generator(int path, float t) {
  if (path == 0) return {0.0f, 0.0f, 0.4f + 5.2f * t};
  if (path == 1)
    return {2.0f + 0.3f * std::sin(tau * t), 0.2f + 1.7f * t, 2.0f + 0.3f * std::cos(tau * t)};
  return {0, 0, 0};
}

// 任意旋转：固定轴轴角（Rodrigues）。
Mat3 axisAngleMat(P n, float angle) {
  n.normalize();
  const float c = std::cos(angle), s = std::sin(angle), k = 1 - c;
  return {{
      {c + n.x() * n.x() * k, n.x() * n.y() * k - n.z() * s, n.x() * n.z() * k + n.y() * s},
      {n.y() * n.x() * k + n.z() * s, c + n.y() * n.y() * k, n.y() * n.z() * k - n.x() * s},
      {n.z() * n.x() * k - n.y() * s, n.z() * n.y() * k + n.x() * s, c + n.z() * n.z() * k},
  }};
}

Mat3 matrixAt(int path, float t) {
  if (path < 2) return fromEuler(generator(path, t));
  return axisAngleMat(P(0.25f, 0.85f, 0.45f), 0.5f + 11.0f * t);
}

P apply(const Mat3 &m, P v) {
  return P(m[0][0] * v.x() + m[0][1] * v.y() + m[0][2] * v.z(),
           m[1][0] * v.x() + m[1][1] * v.y() + m[1][2] * v.z(),
           m[2][0] * v.x() + m[2][1] * v.y() + m[2][2] * v.z());
}

struct Track {
  std::vector<Vec3> naive, compat;
  std::vector<int> naiveJumps, compatJumps;
  float naiveMax = 0, compatMax = 0;
};

Track buildTrack(int path) {
  Track tr;
  tr.naive.resize(N + 1);
  tr.compat.resize(N + 1);
  for (int i = 0; i <= N; ++i) tr.naive[i] = toEuler(matrixAt(path, float(i) / N));
  tr.compat[0] = tr.naive[0];
  for (int i = 1; i <= N; ++i)
    tr.compat[i] = compatible(toEuler(matrixAt(path, float(i) / N)), tr.compat[i - 1]);
  for (int i = 1; i <= N; ++i) {
    tr.naiveMax = std::max(tr.naiveMax, maxStep(tr.naive[i], tr.naive[i - 1]));
    tr.compatMax = std::max(tr.compatMax, maxStep(tr.compat[i], tr.compat[i - 1]));
    if (maxStep(tr.naive[i], tr.naive[i - 1]) > 1.0f) tr.naiveJumps.push_back(i);
    if (maxStep(tr.compat[i], tr.compat[i - 1]) > 1.0f) tr.compatJumps.push_back(i);
  }
  return tr;
}

Scene sceneAt(int path, float t, const Track &tr) {
  Scene s{"Compatible Euler"};
  const float scale = 0.42f;
  const float x0 = -0.5f, x1 = 3.4f, rowTop = 1.5f, rowBottom = -1.5f;
  auto gx = [&](int i) { return x0 + (x1 - x0) * float(i) / N; };

  // 左侧：按当前矩阵旋转的立方体与三轴。
  const P center(-2.1f, 0, 0);
  const Mat3 m = matrixAt(path, t);
  Points tris;
  for (P p : cube()) tris.push_back(center + apply(m, p * 0.55f));
  s.mesh(tris, blue);
  s.points({center}, gold);
  const Color axis[3] = {Color(1, .3f, .25f, 1), Color(.35f, 1, .4f, 1), Color(.35f, .65f, 1, 1)};
  for (int a = 0; a < 3; ++a) {
    P d(m[0][a], m[1][a], m[2][a]);
    s.lines({center, center + d * 1.15f}, axis[a]);
  }

  // 右侧：上排 Naive，下排 Compatible，横轴 t，纵轴欧拉角（-pi..pi）。
  const Color grid(.28f, .34f, .42f, 1);
  s.lines({{x0, rowTop, 0}, {x1, rowTop, 0}, {x0, rowBottom, 0}, {x1, rowBottom, 0},
           {x0, 0, 0}, {x1, 0, 0}, {x0, -0.5f, 0}, {x0, 0.5f, 0}}, grid);
  auto drawCurves = [&](const std::vector<Vec3> &seq, float row) {
    for (int c = 0; c < 3; ++c) {
      Points seg;
      for (int i = 0; i < N; ++i) {
        seg.push_back(P(gx(i), row + seq[i][c] * scale, 0));
        seg.push_back(P(gx(i + 1), row + seq[i + 1][c] * scale, 0));
      }
      s.lines(seg, axis[c]);
    }
  };
  drawCurves(tr.naive, rowTop);
  drawCurves(tr.compat, rowBottom);
  for (int j : tr.naiveJumps) {
    s.lines({P(gx(j), rowTop - 1.3f, 0), P(gx(j), rowTop + 1.3f, 0)}, orange);
    s.points({P(gx(j), rowTop + tr.naive[j][0] * scale, 0)}, gold);
  }
  for (int j : tr.compatJumps) {
    s.lines({P(gx(j), rowBottom - 1.3f, 0), P(gx(j), rowBottom + 1.3f, 0)}, orange);
  }
  return s;
}

Vec3 degrees(const Vec3 &e) { return {e[0] * 180.0f / 3.14159265f, e[1] * 180.0f / 3.14159265f, e[2] * 180.0f / 3.14159265f}; }

bool closeMatrix(const Mat3 &a, const Mat3 &b, float eps) {
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      if (std::abs(a[i][j] - b[i][j]) > eps) return false;
  return true;
}

int test() {
  const Vec3 samples[] = {{0, 0, 0}, {0.3f, -0.7f, 1.2f}, {-2.4f, 1.1f, 2.9f},
                          {0.5f, 1.5707963f, 0.2f}, {-0.4f, -1.5707963f, 1.1f}};
  for (const Vec3 &e : samples) {
    const Mat3 m = fromEuler(e);
    if (!closeMatrix(fromEuler(toEuler(m)), m, 1e-4f)) return 1;
  }
  // 兼容角度不应改变旋转，且能把跨越 ±pi 的同一旋转展开为连续值。
  Vec3 prev{0.2f, 0.1f, 3.0f};
  const Vec3 next = compatible(toEuler(fromEuler({0.2f, 0.1f, 3.3f})), prev);
  if (!closeMatrix(fromEuler(next), fromEuler({0.2f, 0.1f, 3.3f}), 1e-4f)) return 2;
  if (maxStep(next, prev) > 0.5f) return 3;

  for (int path = 0; path < 3; ++path) {
    const Track tr = buildTrack(path);
    if (tr.naiveJumps.empty()) return 4;
    if (!tr.compatJumps.empty()) return 5;
    if (tr.compatMax > 0.25f) return 6;
    for (int i = 0; i <= N; ++i) {
      if (!closeMatrix(fromEuler(tr.naive[i]), matrixAt(path, float(i) / N), 1e-3f)) return 7;
      if (!closeMatrix(fromEuler(tr.compat[i]), matrixAt(path, float(i) / N), 1e-3f)) return 8;
    }
  }
  return 0;
}
}  // namespace

int main(int argc, char **argv) {
  if (argc > 1 && std::string(argv[1]) == "--test") {
    if (int code = test()) return code;
  }
  int path = 0;
  float t = 0.45f;
  bool play = false;
  Track track = buildTrack(path);
  Scene initial = sceneAt(path, t, track);
  return show(argc, argv, {initial}, [&](Scene &s) {
    bool changed = false;
    ImGui::SetNextItemWidth(220);
    changed |= ImGui::SliderFloat("t", &t, 0, 1);
    changed |= ImGui::Checkbox("Play", &play);
    ImGui::SetNextItemWidth(220);
    if (ImGui::Combo("Path", &path, pathChoices)) {
      track = buildTrack(path);
      changed = true;
    }
    if (ImGui::Button("Reset")) { t = 0.45f; play = false; changed = true; }
    if (play) {
      t += std::min(ImGui::GetIO().DeltaTime, 0.05f) * 0.25f;
      if (t > 1) t -= 1;
      changed = true;
    }
    ImGui::TextUnformatted("Top row: Naive    Bottom row: Compatible");
    ImGui::TextUnformatted("Red X   Green Y   Blue Z   (degrees shown below)");
    ImGui::Text("t = %.3f", t);
    const Vec3 naive = track.naive[int(std::lround(t * N))];
    const Vec3 compat = track.compat[int(std::lround(t * N))];
    const Vec3 dn = degrees(naive), dc = degrees(compat);
    ImGui::Text("Naive      %7.1f %7.1f %7.1f", dn[0], dn[1], dn[2]);
    ImGui::Text("Compatible %7.1f %7.1f %7.1f", dc[0], dc[1], dc[2]);
    ImGui::Text("Jumps: naive %d   compatible %d", int(track.naiveJumps.size()), int(track.compatJumps.size()));
    ImGui::Text("Max step (rad): naive %.3f   compatible %.3f", track.naiveMax, track.compatMax);
    if (changed) s = sceneAt(path, t, track);
    return changed;
  });
}
