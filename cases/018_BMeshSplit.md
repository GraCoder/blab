# 018 BMeshSplit

## 目的
先分裂立方体顶面的一条边插入顶点，再可选地从新增顶点把顶面一分为二，观察 BMesh 拓扑变化。

## 参数与操作
- `Factor`（0.05..0.95）：新顶点在顶面边上的插值位置。
- `Split`：`Edge` 只分裂边（5 边面），`Edge + face` 再把顶面分成四边形和三角形。
- `Points` 可观察新增顶点的位置。

## 自检
- 顶点数必须为 9，面数为 `6 + split`（6 或 7）。

## 相关源码
- `viewer/Topology.cpp` 中的 `split`（映射 `bmesh.utils.edge_split` / `face_split`）
