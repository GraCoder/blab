# 026 SimpleDeform

## 目的
演示 SimpleDeform 修改器的四种模式：扭转、弯曲、锥化、拉伸。逐点变形函数直接由 `Extract.cmake` 从 Blender 的 `MOD_simpledeform.cc` 提取到构建目录 `Deform.inl`，与官方 Blender 逐点一致。

## 参数与操作
- `Amount`（-2.6..2.6）：变形量。
- `Mode`：`Twist` / `Bend` / `Taper` / `Stretch`。
- `Lower` / `Upper`（-1.5..1.5，不交叉）：作用区间，模型轴线沿 Z。
- 输入网格为 37 环 × 4 角的柱体；拖动柱身改 Amount，拖动两道限位环改 Lower/Upper。
- 弯曲绕 Y 轴，其余模式沿 Z 轴；限位由 `axis_limit` 完成。

## 自检
- `--test`：遍历参数边界保证网格非空、坐标有限；并验证 `Amount=π/2, Mode=Twist, Lower=-1, Upper=1` 时点 `(1,0,1.5)` 变为 `(0.70710678, 0.70710678, 1.5)`（返回 15 表示失败）。
- `--smoke`：窗口模式模拟拖动末端手柄并检查 undo 还原。

## 相关源码
- `third_party/blender/source/blender/modifiers/intern/MOD_simpledeform.cc`
- `Extract.cmake` 生成的 `Deform.inl`（含 `axis_limit`、`simpleDeform_twist/bend/taper/stretch`）
- `viewer/ModifierLab.cpp` 中的 `deform` 与 `column`
