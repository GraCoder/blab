# 025 BoxBoolean

## 目的
用两个固定轴对齐立方体演示布尔差、并、交的体积与外壳。本 case 只针对该固定输入，用两盒边界坐标划分网格单元并输出占用状态变化的面。

## 参数与操作
- `Offset X`（0.05..1.95）：第二个立方体相对第一个在 X 方向的平移（其余 Y、Z 平移固定为 -0.6、0.7）。
- `Operation`：`Difference` / `Union` / `Intersect`。
- 面板显示 `V/E/F` 与体积。

## 自检
- 重叠体积 `overlap = (2 - x) * 1.4 * 1.3`；期望体积分别为 `8 - overlap`、`16 - overlap`、`overlap`，误差 < 1e-4。

## 说明
旧版 `025_BooleanExact` 通过后台 Blender 的 Exact 求解器实现通用布尔；当前仓库不引入后台进程与 Python，也不链接 Manifold，故改为固定输入的盒布尔改写实现。通用精确布尔见 [Dependencies.md](../Dependencies.md)。
