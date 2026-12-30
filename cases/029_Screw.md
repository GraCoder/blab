# 029 Screw

## 目的
演示 Screw 修改器：在 XZ 平面画一条剖面折线，绕 Z 轴旋转扫描成回转面，观察螺距与分段变化。

## 参数与操作
- `Pitch`（-1..1）：每圈沿 Z 轴的螺距；拖模型表面也可改螺距。
- `Steps`（6..48，整数）：每圈分段数，滚轮调整。
- `Turns`（1..3，整数）：旋转圈数。
- 剖面节点位于 XZ 平面（x>0.08），拖动节点移动，`Shift + 左键` 在剖面上插入节点（按 z 排序，最多 32 个）。
- 默认节点 5 个，按 z 从小到大排列形成折线轮廓。

## 自检
- `--test`：参数边界检查；`Pitch ≠ 0` 时面数 =（节点数 - 1）× Steps × Turns，`Pitch = 0` 时圈数固定为 1、无 z 抬升，面数 =（节点数 - 1）× Steps。
- `--smoke`：拖动表面、滚轮改 Steps、Shift 插入节点、撤销还原。

## 相关源码
- `viewer/NativeModifiers.cpp` 中的 screw 实现（对应 `MOD_screw.cc` 的 `screw_construct_mesh`）
