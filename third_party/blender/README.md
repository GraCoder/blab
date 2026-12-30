# BLab 的 Blender 依赖

本目录随仓库保存 Blender 源码的最小快照，只包含当前编译实际引用到的文件。BLab 的 OSG 安装、zlib 和 Visual Studio 工具链由本机提供。

## 保留范围

源码快照来自 Blender 5.2.6 LTS，提交为 `7ff2de0bb2c1752308c125a2c78ef6bd20d8156f`。保留上游的目录结构与版权头，见 [AUTHORS](AUTHORS)、[COPYING](COPYING) 和 [GPL](doc/license/GPL-license.txt)。

- [Extract.cmake](../../Extract.cmake) 读取 [math_geom.cc](source/blender/blenlib/intern/math_geom.cc)、[math_vector.cc](source/blender/blenlib/intern/math_vector.cc) 和 [MOD_simpledeform.cc](source/blender/modifiers/intern/MOD_simpledeform.cc)，生成的 #line 指回本目录。BLI_assert.cc 单独编译。头文件覆盖 BLab 当前 Windows x64 Debug 与 Release 编译所需的依赖。
- 007 直接用 [bmesh_class.hh](source/blender/bmesh/bmesh_class.hh)。
- 014 和 016 至 038 的算法已在 [viewer](../../viewer) 中用 C++ 按案例固定输入改写（Topology.cpp、NativeModifiers.cpp、Smooth.cpp），不启动后台 Blender，也不依赖 Python。改写时对照过的其他 Blender 源码文件（blenkernel、geometry、bmesh 操作、其余 modifiers 等）已从仓库移除，只保留阅读和修改所需的提交信息；完整源码请查看上游仓库该提交。
- 034 Remesh 需要的 OpenVDB 与 005 需要的 Manifold 暂缺，见 [Dependencies.md](../../Dependencies.md)。
