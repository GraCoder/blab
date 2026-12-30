# 030 Weld

## 目的
演示 Weld 修改器：两片四边形在 X 方向靠近，按距离阈值合并重合顶点，对比 All 与 Connected 模式。

## 参数与操作
- `Gap`（0..0.6）：两片网格之间的间隙，拖右侧网格调整。
- `Distance`（0.001..0.5）：顶点合并阈值。
- `Mode`：`All`（全局按阈值合并）或 `Connected`（仅处理连通边，本固定输入下顶点不精确重合，因此保持独立顶点）。
- 黄色线标出两块网格的接缝位置。

## 实现与自检
- 自检：`All` 模式且 `Gap ≤ Distance` 时顶点数必须为 6，其余情况为 8（断言 `Weld count`）。

## 相关源码
- `viewer/NativeModifiers.cpp` 中的 weld 实现（对应 `MOD_weld.cc` 的目标矩阵与距离合并）
