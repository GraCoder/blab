# 031 Subsurf

## 目的
演示 Subdivision Surface：拖动控制笼顶点，叠加 Catmull-Clark 细分曲面，并可与 Simple 模式对比控制笼的保留情况。

## 参数与操作
- `Level`（1..3，整数）：细分层级，滚轮切换。
- `Method`：`Catmull-Clark`（平滑）或 `Simple`（只分裂不平滑）。
- 控制笼 8 个顶点均可拖动（在橙色线框中显示）；顶点受 x/y/z 轴约束键影响。

## 实现与自检
- 面数 = `6 × 4^level`；参数边界遍历保证网格非空、坐标有限。
- `--smoke` 拖动控制笼顶点并撤销 / 滚轮切换层级。

## 相关源码
- `viewer/NativeModifiers.cpp` 中的 `refine`（Catmull-Clark 细分）及 `subsurf`（对应 `MOD_subsurf.cc`）
