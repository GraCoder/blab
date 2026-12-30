# 006 BooleanDebug

## 目的
不依赖布尔库，独立演示两个立方体的 12×12 对三角形求交：用 `isect_tri_tri_v3_ex` 穷举，得到所有交线段并统计总长。

## 运行与观察
- 输入同 003/005：A 蓝，B 相对 A 平移 `(0.8, -0.6, 0.7)`。
- 视图：1 `Inputs` 输入，2 `Triangle pairs` 命中的三角形对，3 `Cut segments` 叠加原模型与交线，4 `Contour` 只看交线。
- 交线总长应为 7.8（不等于时返回 1），控制台打印 `Cut length`。
- 没有合并共线段，黄色点包含三角化引入的分段点；本 case 只是求交演示，不代表 Manifold 内部执行记录。

## 相关源码
- `Extract.cmake` 提取的 `isect_tri_tri_v3_ex`
- `cases/006_BooleanDebug.cpp`
