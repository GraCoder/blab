# 034 Remesh

## 目的
演示体素重网格（OpenVDB 路径）：两块球体实体按给定体素尺寸重建，观察间隙何时消失或细节被抹平。

## 参数与操作
- `Spacing`（0.7..2.2）：两个球体中心的间距，拖动实体调整。
- `Voxel`（0.09..0.32）：体素尺寸，滚轮调整；体素越小面数越多。
- `Adaptivity`（0..0.6）：自适应简化量。

## 自检
- 若编译：参数边界遍历保证网格非空、坐标有限；`--smoke` 拖动与滚轮。

## 当前状态
Blender 的体素重网格走 `WITH_OPENVDB`（`MeshToVolume` / `VolumeToMesh`）。本机 vcpkg 前缀只有 oneTBB，没有 OpenVDB，因此该目标暂未加入 CMake，见 [Dependencies.md](../Dependencies.md)。安装 `openvdb`（及依赖 `oneapi-tbb`、`blosc` 等）后可恢复构建。
