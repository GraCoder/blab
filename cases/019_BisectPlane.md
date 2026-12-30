# 019 BisectPlane

## 目的
用带倾斜的平面切开立方体并封口，观察保留一侧的封闭结果，与 010 的“只显示截面”形成对比。

## 参数与操作
- `Height`（-0.8..0.8）、`Tilt`（-1..1）：平面法线 `(tilt, 0, 1)`，过点 `(0, 0, height)`。
- `Keep`：`Above` 或 `Below` 决定保留哪一侧。

## 实现与自检
- 逐面裁剪并共享交点，再按截面外法线方向对交点排序补盖面。
- 自检：结果封闭有体积；`Tilt = 0` 时 Above 体积为 `4 * (1 - height)`、Below 为 `4 * (1 + height)`（误差 < 1e-4）。

## 相关源码
- `viewer/Topology.cpp` 中的 `cut`（对应 `bmesh.ops.bisect_plane` + `holes_fill` + 法线重算）
