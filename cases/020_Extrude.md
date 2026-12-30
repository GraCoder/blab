# 020 Extrude

## 目的
演示三种挤出：点挤出、边挤出、面挤出，比较新增顶点数 1、2、4 与开口/封闭状态。

## 参数与操作
- `Distance`（0.05..1.6）：沿 Z 挤出距离。
- `Mode`：`Vertex`（挤出顶面一个顶点 1 点）、`Edge`（挤出顶面一条边 2 点）、`Face`（挤出整个顶面 4 点）。
- `Points` 可观察新顶点。

## 自检
- 每个模式新顶点数必须为 1/2/4，且最高点 z 等于 `1 + distance`；`Edge` / `Vertex` 模式故意是开放网格，不要求体积。

## 相关源码
- `viewer/Topology.cpp` 中的 `topEdit`（对应 `bmesh.ops.extrude_vert_indiv` / `extrude_edge_only` / `extrude_face_region`）
