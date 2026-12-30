# 003 TwoCubes

## 目的
演示多输入场景与多视图切换：立方体 B 相对 A 平移 `(0.8, -0.6, 0.7)`。

## 运行与观察
- 按数字键选择视图：1 `Inputs`（两个立方体叠加，A 蓝 B 橙）、2 `A`、3 `B`。
- 左右方向键循环切换，空格复位视角，Esc 退出。

## 相关源码
- `viewer/View.cpp`：`show` 的多 `Scene` 与 `Select` 事件处理
- `cases/003_TwoCubes.cpp`
