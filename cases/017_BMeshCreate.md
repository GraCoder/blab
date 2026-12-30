# 017 BMeshCreate

## 目的
从顶点与面建立完整棱柱（上下 n 边形 + n 个侧面），演示 BMesh 的顶点-边-面-面环-径向环结构建立过程。

## 参数与操作
- `Sides`（3..32，整数）、`Radius`（0.3..1.6）、`Height`（0.2..3）。
- 面板显示 `V/E/F`；隐藏 `Edges` 可只看实体。

## 实现与自检
- `viewer/Topology.cpp` 的 `linkLoops` 直接用 `BMVert`/`BMEdge`/`BMLoop`/`BMFace` 建立局部拓扑（disk link、radial link），不分配完整 BMesh。
- 自检：`V = 2n`、`E = 3n`、`F = n + 2`，且为封闭网格（有体积）。

## 相关源码
- `third_party/blender/source/blender/bmesh/bmesh_class.hh`
- `viewer/Topology.cpp`
