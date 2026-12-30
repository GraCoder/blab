# 014 Triangulate

## 目的
对带凹口的八边形做耳切三角化，对比普通 Ear clip 与按形状评分选耳的 Beauty 变体。

## 参数与操作
- `Notch`（0.1..1.9）：凹口深度，轮廓为 `(±1.6, ±1)` 加 `(±0.5, 1 - notch)`。
- `Method`：`Ear clip`（取第一个有效凸耳）或 `Beauty`（取面积除以三边平方和最大的凸耳，形状更接近正三角形）。
- 面板显示 `V/E/F`；`Edges` 只显示拓扑边（含凹口边），`Points` 显示顶点。

## 自检
- 每个参数组合必须得到 6 个三角形，总面积等于 `6.4 - notch`（误差 < 1e-5）。

## 相关源码
- `viewer/Topology.cpp` 中的 `triangulate`（按案例输入改写自 Blender 的 `bmesh.ops.triangulate` / `polyfill_2d` 思路）
