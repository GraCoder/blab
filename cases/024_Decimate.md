# 024 Decimate

## 目的
演示三种简化：Collapse 折叠边减少球面三角形、Planar 平面融并、Unsubdivide 反细分减少面数。

## 参数与操作
- `Ratio`（0.05..1）：Collapse 的目标面数比例（固定输入下作为折叠循环的目标比例）。
- `Level`（2..4，整数）：Collapse 使用的细分球面级别；Unsubdivide 模式下面板改为显示 `Iterations`（1..3，等于 Level-1）。
- `Mode`：`Collapse` / `Planar` / `Unsubdivide`。

## 实现与自检
- Collapse：对细分球面每轮折叠一批互不共享顶点的最短边，保持三角流形。
- Planar：在每面 4×4 的立方体上做一次共面融并，96 面变为 6 面。
- Unsubdivide：保留棋盘着色的一半顶点重建四边形，一次迭代后 48 面，两次迭代后 24 面。
- 自检：全部参数边界保证网格非空、坐标有限；Planar 必须 6 面，Unsubdivide 必须为 `96 >> (Level-1)` 面，否则断言失败（`--test` 返回非 0）。

## 相关源码
- `viewer/Topology.cpp` 中的 `collapse`、`dissolve`、`unsubdivide`（对应 `bmesh_decimate_*` 与 `MOD_decimate.cc`）
- `viewer/Native.h`、`viewer/BlenderLab.cpp`
