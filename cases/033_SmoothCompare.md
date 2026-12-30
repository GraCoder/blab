# 033 SmoothCompare

## 目的
并排比较普通平滑与拉普拉斯平滑（体积保持开关）对同一块带局部凸起的网格的效果和体积变化。

## 参数与操作
- 输入为 8×8 网格、底部封口的立方体，面板蓝色为普通 Smooth，橙色为 Laplace。
- `Peak`（0..1.4）：局部凸起高度，拖顶部黄色手柄调整。
- `Passes`（1..10，整数）：迭代次数，滚轮调整。
- `Strength`（0.05..1）：平滑强度。
- `Preserve`：`Off` / `On`，拉普拉斯求解后是否按体积比例整体缩放以保持体积。
- 面板显示两种结果的体积和顶点数。

## 实现与自检
- 普通平滑：逐点累加相邻边中点并按 Strength 插值。
- 拉普拉斯平滑：均匀权重的隐式系统用 Eigen3 `SimplicialLDLT` 求解（`Smooth.cpp`，依赖 vcpkg 的 Eigen3 头文件）。
- `--test` 遍历参数边界保证网格非空；`--smoke` 拖动凸起、滚轮改 Passes、撤销。

## 相关源码
- `viewer/Smooth.cpp`、`viewer/NativeModifiers.cpp`（对应 `MOD_smooth.cc` 与 `MOD_laplaciansmooth.cc`）
