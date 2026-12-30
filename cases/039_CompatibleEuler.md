# 039 CompatibleEuler

## 目的
演示旋转矩阵求欧拉角时的跳变问题：同一个旋转对应两组等价欧拉角，而且每组角度都可以加减 2π。直接每帧从矩阵分解并选“绝对值之和最小”的那组（思路同 Blender 的 `mat3_normalized_to_eul2` + `mat3_normalized_to_eul`）会在角度回绕 ±π 或两组等价解切换时跳变；用上一帧角度挑选最近的等价表示（思路同 `compatible_eul`）可保持连续。

## 参数与操作
- `t`（0..1）：沿旋转路径采样位置；`Play` 自动播放；`Path` 切换三条测试路径；`Reset` 复位。
- 路径 `Z spin (wrap)`：只绕 Z 轴从 0.4 rad 转到 5.6 rad，跨过 ±π，Naive 在 z 从 +π 回绕到 -π 时跳 2π。
- 路径 `Tumble (gimbal)`：x、z 在 2.0 rad 附近小幅变化，y 从 0.2 增到 1.9 rad。y≈0.7 时两组等价解的 L1 大小反转，Naive 的 x、z 跳约 π；随后穿过 y=±π/2 万向锁。
- 路径 `Fixed axis (sweep)`：固定轴 `(0.25, 0.85, 0.45)` 的轴角从 0.5 转到 11.5 rad，综合出现多次跳变。

## 视图与判读
- 左侧：按当前矩阵旋转的立方体和红 X / 绿 Y / 蓝 Z 三轴，确认视角中的旋转本身是平滑的。
- 右侧：上排为 Naive，下排为 Compatible，横轴是 t，纵轴是欧拉角（缩放到 ±π）；红、绿、蓝曲线分别是 X、Y、Z 角。
- 橙色竖线标出相邻采样（1/240）单步变化超过 1 rad 的跳变位置，金点是跳变处的 X 角。
- 面板显示当前两组的度数、跳变次数与最大单步。

## 自检
- `--test`：
  1. Euler → 矩阵 → 再分解还原矩阵（含 y=±π/2 万向锁样本）。
  2. `compatible` 不改变旋转，并把 3.0 rad 之后的 3.3 rad 展开为连续值。
  3. 三条路径 Naive 均至少有 1 次跳变，Compatible 跳变次数为 0、最大单步 < 0.25 rad，且每个采样还原矩阵误差 < 1e-3。
  - 失败返回码 1 至 8，分别对应还原、兼容角度、跳变与重建检查。

## 相关源码
- `viewer/Rotation.h` / `viewer/Rotation.cpp`：XYZ 顺序 `R = Rz * Ry * Rx` 的 `fromEuler`、`toEuler2`、`toEuler`、`compatible`、`wrapAngle`
- `cases/039_CompatibleEuler.cpp`：路径生成、曲线绘制、面板与测试
