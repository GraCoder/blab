# 035 Wireframe

## 目的
演示 Wireframe 修改器：把立方体每个面替换成有厚度的杆件框架，对比拓扑线框与实体线框。

## 参数与操作
- `Thickness`（0.025..0.45）：杆件厚度，拖杆件调整。
- `Offset`（-1..1）：杆件相对原表面的内外偏移。
- `Replace`：`Off` 保留原面仅加线框，`On` 用线框替代原面。

## 实现与自检
- 每面缩进形成外框与内壁，生成封闭杆件网格；默认参数下立方体 6 面变为 48 面。
- 参数边界遍历保证非空；`--test` 检查体积/拓扑（与其它 modifier 共用检查）。

## 相关源码
- `viewer/NativeModifiers.cpp` 中的 wireframe 实现（对应 `MOD_wireframe.cc`）
