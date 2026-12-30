# 007 BMesh

## 目的
直接使用 Blender 的 `BMVert` / `BMEdge` / `BMLoop` / `BMFace` 结构体，在栈上手工搭出一个单三角形的局部拓扑，跟踪面环（loop cycle）与径向环。

## 运行与观察
- 三个视图 `Loop 0..2` 依次高亮当前 `BMLoop` 的起点（金点）和出边（金线）。
- 断点放在 `p = p->next` 循环：可看到 `next/prev` 构成面环，`e->l`、`radial_next`、`radial_prev` 都指向自身（这里每条边只有一个面）。
- 自检：`p->prev->next == p`、边终点与下一 loop 顶点一致，否则返回 1。
- 没有分配完整 BMesh，也没有使用内存池。

## 相关源码
- `third_party/blender/source/blender/bmesh/bmesh_class.hh`
- `cases/007_BMesh.cpp`
