# 010 Bisect

## 目的
用平面 `z + slope * (x + y) = height` 截切立方体，观察截面从正方形、六边形退化到点或空的过程。

## 参数与操作
- 滑块 `Height`（-3..3）与 `Slope`（-1..1）。
- 按钮 `Square`（height=0, slope=0，截面为正方形，周长 8）与 `Hexagon`（height=0, slope=1，正六边形，周长 `6√2`）。
- 只检查立方体 12 条真实边，先用端点平面值异号排除同侧，再调用 Blender 的 `isect_line_plane_v3` 求交点；交点按 XY 平面极角排序绘制成黄线。
- 不切开网格也不封口，只显示截面。

## 自检
- `--test` 检查 6 组参数的截面顶点数，以及默认六边形周长误差 < 1e-5。

## 相关源码
- `Extract.cmake` 提取的 `isect_line_plane_v3`
- `cases/010_Bisect.cpp` 中的 `section`
