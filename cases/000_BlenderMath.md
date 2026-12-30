# 000 BlenderMath

## 目的
验证从 `third_party/blender` 直接包含的 BLI 数学头文件可以独立编译使用：调用 `blender::math::cross` 与 `math::dot` 计算 `(1,0,0) × (0,1,0)`。

## 运行与观察
- 只输出到控制台，不开窗口：`x cross y = 0 0 1`。
- 在 `math::cross`（`BLI_math_vector.hh`）下断点，交换两个向量可看到法线方向反转。
- 返回码：结果等于 `(0,0,1)` 且点积为 0 时返回 0，否则返回 1。

## 相关源码
- `third_party/blender/source/blender/blenlib/BLI_math_vector.hh`
- `viewer/View.h`（公共类型 `lab::P` 等）
