# 004 TriangleIntersection

## 目的
调用从 Blender `math_geom.cc` 提取的 `isect_tri_tri_v3_ex`，观察两个空间三角形求交的中间变量与返回的公共线段。

## 运行与观察
- 三角形 A 在 z=0 平面，B 竖直穿过 A；金色线段与端点为公共段，端点是 `(0, ±1, 0)`。
- 可单步进入 `third_party/blender/source/blender/blenlib/intern/math_geom.cc`：`side` 保存平面方程值，`range` 是两段在交线方向上的投影。
- 该函数对共面三角形返回 false，不能据此判断共面区域是否重叠（代码首先检查共面输入必须返回 false）。
- 自检：共面返回 false；相交时返回 true 且公共段端点和为 0、`|p.y()|=1`，否则返回 1/2/3。

## 相关源码
- `third_party/blender/source/blender/blenlib/intern/math_geom.cc`（由 `Extract.cmake` 提取到构建目录 `Intersection.cc`）
- `viewer/View.cpp`
