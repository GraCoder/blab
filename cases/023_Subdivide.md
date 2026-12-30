# 023 Subdivide

## 目的
对立方体所有边做切割并网格填充，观察分段数与平滑量对拓扑的影响，作为 BMesh 分段加平滑的对照实验。

## 参数与操作
- `Cuts`（1..12，整数）：每条边切割段数。
- `Smooth`（0..1）：切点沿法线方向平滑位移的强度。
- 面板显示 `V/E/F` 与体积；`Edges` / `Points` 可切换。

## 自检
- 面数必须为 `6 * (cuts + 1)²`，网格封闭有体积，否则返回非 0。

## 相关源码
- `viewer/Topology.cpp` 中的 `gridCube` / `topology` 子程序（对应 `bmesh.ops.subdivide_edges` 的 grid fill 与 smooth）
