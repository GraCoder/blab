# 022 Inset

## 目的
对立方体顶面做区域内插（Inset），观察顶面缩小成内框并可选下沉或凸起。

## 参数与操作
- `Thickness`（0.03..0.9）：内插厚度。
- `Depth`（-0.8..0.8）：内框沿 Z 的深度偏移。
- `Points` 可观察 4 个新增顶点。

## 自检
- 顶点数必须为 12，面数必须为 10，且结果封闭有体积。

## 相关源码
- `viewer/Topology.cpp` 中的 `topEdit`（对应 `bmesh.ops.inset_region`）
