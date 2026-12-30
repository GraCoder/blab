# 依赖记录

本机 vcpkg 安装前缀固定为 `D:/02_SDK/vcpkg/installed/x64-windows`，额外第三方库优先从这里取。OSG 仍在 `D:/04_Dev/osg/1/osg`，不属于 vcpkg。表内“当前状态”指本仓库当前是否编入 CMake。

## 已满足

| 用途 | 库 | 位置 | 状态 |
|---|---|---|---|
| 033 SmoothCompare 拉普拉斯平滑 | Eigen3（仅头文件，`Eigen/Sparse`） | `${sdk}/include/eigen3` | 自动检测，存在即编译 033 |
| 运行时 zlib | zlib | `${sdk}/bin/z.dll` | 由 CMake 部署 |
| 视口 | OSG 3.9.0 / OpenThreads | `D:/04_Dev/osg/1/osg` | 已有 |
| 其余实验 | 仅 Blender 源码快照头文件与提取函数 | `third_party/blender` | 已编译 |

## 暂缺，实验先不编译

| 实验 | 需要的库 | vcpkg 中的包名 | 说明 |
|---|---|---|---|
| 005 Manifold | Manifold 3.5+ | `manifold` | `cases/005_Manifold.cpp` 调用 `manifold::Manifold::Boolean`、`GetMeshGL`、`Volume`。目前 vcpkg 前缀里没有 `manifold` 头文件和库，CMakeLists 已注释该目标。安装后补 `target_link_libraries(005_Manifold manifold)` 并恢复 `lab(005_Manifold ...)`。 |
| 034 Remesh | OpenVDB + oneTBB + blosc/zlib | `openvdb`（会拉取 `tbb`、`blosc`、`zlib`） | Blender 的体素重网格（`mesh_remesh_voxel.cc` 的 `WITH_OPENVDB` 分支）用 `openvdb::tools::MeshToVolume` / `VolumeToMesh`。vcpkg 前缀里已有 `oneapi/tbb`（`tbb12.lib`）但没有 OpenVDB，034 暂不实现。 |

安装缺失包的参考命令（需在 vcpkg 目录执行，本机未运行）：

```powershell
& D:/02_SDK/vcpkg/vcpkg.exe install manifold openvdb --triplet x64-windows
```
