# 016 Shrinkwrap

## 目的
将位于上方 z=2 的平面网格沿 -Z 方向投影到半径 1.5 的解析球面上，演示 Shrinkwrap 的 Project 模式。

## 参数与操作
- `Offset`（0..0.35）：沿球面法线外扩的偏移量。
- `Grid`（3..28，整数）：网格每边分段数，网格范围 1.8×1.8。
- 面板显示 `V/E/F`；`Edges` / `Points` 可切换。

## 实现与自检
- 顶点 z 由解析球面公式 `sqrt(2.25 - x² - y²) + offset` 给出。`--test` 检查所有参数组合生成非空、坐标有限。

## 相关源码
- `viewer/Topology.cpp` 中的 `project`（对应 Blender `shrinkwrap.cc` 的投影思路）
