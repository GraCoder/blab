# BLab · Blender 几何实验

用 Visual Studio 2026 打开 [BLab.slnx](D:/04_Dev/0/blab/BLab.slnx)，选择 x64 Debug。建议从 026_SimpleDeform 开始（005_Manifold 依赖暂缺，未编译）。也可以直接运行 [Debug 目录](D:/04_Dev/0/blab/bin/Debug) 中的 exe。

每个 case 的用途、参数与自检说明见 [Cases.md](Cases.md)（索引），源码同名 md 在 cases 目录下。

OSG Trackball 使用左键旋转、中键平移、滚轮缩放、空格复位。数字键从 1 开始选择场景，左右方向键循环切换，Esc 退出。窗口标题列出可用视图，控制台输出当前选择。黄色点线关闭深度测试，方便检查模型背面的交线。

## 第一组实验

| 程序 | 断点和观察目标 |
|---|---|
| [000](cases/000_BlenderMath.cpp) | 在 math::cross 处进入 BLI_math_vector.hh。交换两个向量，观察法线的符号。此例仅输出到控制台。 |
| [001](cases/001_Viewer.cpp) | 进入 [draw](viewer/View.cpp)，看一组线段如何成为 osg::Geometry，红绿蓝对应 XYZ。 |
| [002](cases/002_CreateCube.cpp) | 在 cube 中看 8 个顶点如何按位编号，6 个面拆成 12 个三角形。线框包含对角线。 |
| [003](cases/003_TwoCubes.cpp) | 按 1 看两输入，2 和 3 各看一个。B 相对 A 平移 (0.8, -0.6, 0.7)。 |
| [004](cases/004_TriangleIntersection.cpp) | 在第二次求交时进入 [math_geom.cc](third_party/blender/source/blender/blenlib/intern/math_geom.cc#L2344)。side 保存平面方程值，range 是两段在交线方向上的投影。公共段端点为 (0, ±1, 0)。该函数对共面输入返回 false，不能据此判断共面区域是否重叠。 |
| [005](cases/005_Manifold.cpp) | 1 差集、2 并集、3 交集、4 输入。先预测重叠体积 1.2 × 1.4 × 1.3 = 2.184，再检查 Volume。GetMeshGL 输出的顶点按 numProp 跨步读取。 |
| [006](cases/006_BooleanDebug.cpp) | 1 输入、2 命中的三角形、3 叠加交线、4 单看交线。检查 144 对三角形，交线总长应为 7.8。黄点包含三角化引入的分段点。 |
| [007](cases/007_BMesh.cpp) | 在 p=p->next 处跟踪 [BMLoop](third_party/blender/source/blender/bmesh/bmesh_class.hh)。按 1 至 3 看起点和出边。每条边只有一个面，radial_next 指向自身。这里只手工连接单面局部结构，没有分配完整 BMesh。 |

## 交互实验（x64 Debug）

所有窗口都可以在左上角选择场景。和本机 osgviewer.cpp 一样，[View.cpp](viewer/View.cpp) 使用 GuiViewer。在 Event 阶段处理快捷键，在 Update 阶段绘制 ImGui，每帧只执行一次。新增实验可以向 show 传入一个 Panel，参数变化时写入新场景并返回 true，观察角度会保留。当前 OSG 的 Release 库未导出 GuiViewer，Release 仅显示预设场景并支持键盘切换。

| 程序 | 操作与断点 |
|---|---|
| [008 RayCast](cases/008_RayCast.cpp) | 调 Origin XY 和 Tilt X，在 isect_ray_tri_v3 观察射线如何错过三角形。命中时显示三个顶点的权重 (1−u−v, u, v)。方向未归一化，t 是射线参数。 |
| [009 ClosestPoint](cases/009_ClosestPoint.cpp) | 用 Face、Edge、Vertex 切换三个查询点，再拖动 XYZ。在 closest_on_tri_to_point_v3 观察最近点 Q 如何从面内滑向边界。 |
| [010 Bisect](cases/010_Bisect.cpp) | 调 Height 和 Slope 看黄线截面。Square 周长 8，Hexagon 周长 6√2。Blender 的 isect_line_plane_v3 负责求交，实验负责筛选立方体边、去重和排序。只绘制截面，不切开网格或封口。 |

## 013 至 025 交互实验

保留原编号，跳过 011、012。每个项目都能单独启动。推荐先试 021 的分段数，再比较 010 的截面和 019 的封口结果。

| 项目 | 操作和观察目标 |
|---|---|
| [013_Snap](cases/013_Snap.cpp) | 悬停预览，左键单击或拖动后松开设置落点。A 自动、V 顶点、E 边、F 面。Backspace 撤销，Alt + 左键或从空白处拖动旋转。 |
| [014_Triangulate](cases/014_Triangulate.cpp) | 改变凹槽深度，对比 Ear clip 和 Beauty，检查 6 个三角形的面积之和。 |
| [015_BVHTree](cases/015_BVHTree.cpp) | 移动射线，查看访问的包围盒和实际检测的三角形数量。用 1681 条射线对照暴力遍历。 |
| [016_Shrinkwrap](cases/016_Shrinkwrap.cpp) | 将网格沿负 Z 投影到半径 1.5 的球面，调整偏移和网格密度。 |
| [017_BMeshCreate](cases/017_BMeshCreate.cpp) | 从顶点和面建立完整棱柱，检查 V、E、F 分别为 2n、3n、n+2。 |
| [018_BMeshSplit](cases/018_BMeshSplit.cpp) | 先分裂一条边，再从新增顶点分割顶面。打开 Points 观察插入位置。 |
| [019_BisectPlane](cases/019_BisectPlane.cpp) | 改变切割高度、倾斜度和保留侧，切开立方体并封口。 |
| [020_Extrude](cases/020_Extrude.cpp) | 切换点、边、面挤出，比较新增顶点数 1、2、4。 |
| [021_Bevel](cases/021_Bevel.cpp) | 调整宽度、分段、轮廓，观察角部拓扑。 |
| [022_Inset](cases/022_Inset.cpp) | 调整顶面内插厚度与深度。 |
| [023_Subdivide](cases/023_Subdivide.cpp) | 调节切割次数与平滑度，观察每面生成的四边形。 |
| [024_Decimate](cases/024_Decimate.cpp) | Collapse 调球面折叠比例，Planar 和 Unsubdivide 在 96 面立方体上演示平面融并与反细分。 |
| [025_BoxBoolean](cases/025_BoxBoolean.cpp) | 平移第二个立方体，对比精确差、并、交。默认交集体积 2.184。 |

013 和 015 直接调用提取的 Blender BLI 函数，可从 C++ 单步进入 math_geom.cc。吸附目标搜索以及 BVH 的中位数建树、遍历由案例实现。015 使用射线盒和射线三角形求交函数。

014 和 016 至 025 使用 [BlenderLab.cpp](viewer/BlenderLab.cpp)，参数定义位于各自的 cpp 文件，算法在 [Topology.cpp](viewer/Topology.cpp) 中按案例输入用 C++ 重写自 Blender 源码（三角化、BMesh 建面与分裂、剪裁封口、挤出、倒角、内插、细分、简化、收缩包裹、盒布尔）。参数变化时同步计算，返回顶点、原始边和显示用三角形。Edges 仅显示拓扑边，Points 标记顶点，Reset 恢复默认参数。014 和 016 至 025 全部在本进程内计算，无需后台 Blender 或脚本，可在 Visual Studio 中直接单步。

`--test` 会测试每个参数的上下界、各枚举选项和默认值。025 已改为只针对固定轴对齐盒的占位实现，通用精确布尔需 Manifold，见 [Dependencies.md](Dependencies.md)。

## 026 至 038 修改器实验

建议使用 x64 Debug。左键拖动黄色控制点，Alt + 左键旋转，空白处滚轮缩放。部分实验在模型上滚轮修改参数，可用 Alt + 滚轮缩放。R 复位，Backspace 撤销。029、031、032、038 拖点时可按 X、Y、Z 切换轴约束，再按一次解除。029 只支持 X 和 Z。控制点可穿透表面选取，隐藏 Guides 后不显示也不拾取控制点。

| 工程 | 视口操作 |
|---|---|
| [026_SimpleDeform](cases/026_SimpleDeform.cpp) | 左右拖柱体调强度，拖上下环的黄点调作用区间。Mode 切换扭转、弯曲、锥化、拉伸。 |
| [027_Mirror](cases/027_Mirror.cpp) | 拖黄点移动镜像平面，拉到接缝附近，观察顶点数从 8 变 6。 |
| [028_Solidify](cases/028_Solidify.cpp) | 上下拖折板调厚度，比较 Simple 与 Complex 的边界。 |
| [029_Screw](cases/029_Screw.cpp) | 拖动 XZ 剖面黄点。Shift + 单击在正 X 半平面按高度插点。上下拖表面调螺距，滚轮改分段。螺距为零时只转一圈。 |
| [030_Weld](cases/030_Weld.cpp) | 拖动右片靠近左片。All 可跨片合并，Connected 只在连通部分内焊接。 |
| [031_Subsurf](cases/031_Subsurf.cpp) | 拖控制笼的角点，滚轮调层级。比较 Catmull-Clark 与 Simple。 |
| [032_Skin](cases/032_Skin.cpp) | 移动骨架黄点（Y 形 4 点 3 边），指向节点滚轮调半径，Subdivision 叠加 Catmull-Clark 细分。 |
| [033_SmoothCompare](cases/033_SmoothCompare.cpp) | 上下拖峰值，滚轮调迭代次数。蓝色为普通平滑，橙色为拉普拉斯平滑。Preserve 控制后者的体积保持。 |
| [034_Remesh](cases/034_Remesh.cpp) | 左右拖动改变两个球的间距，滚轮调体素尺寸。需要 OpenVDB，暂未编译，见 [Dependencies.md](Dependencies.md)。 |
| [035_Wireframe](cases/035_Wireframe.cpp) | 左右拖杆件改变粗细，Replace 控制是否保留原始面。 |
| [036_Array](cases/036_Array.cpp) | 拖末端黄点调间距和高度差，滚轮修改实例数。Step 为 0.75 且 Rise 为 0 时可观察相邻合并。 |
| [037_EdgeSplit](cases/037_EdgeSplit.cpp) | 上下拖折页改夹角，滚轮改锐边阈值。Separate 沿法线拉开断开的面以显示分离结果。 |
| [038_Cast](cases/038_Cast.cpp) | 拖中心点移动作用区域，滚轮改半径，切换球、柱、方盒。 |

[ModifierLab.cpp](viewer/ModifierLab.cpp) 的 Cursor 负责屏幕投影、平面拖动和三角形拾取，Editor 管理输入、历史与预览。026 在 C++ 调用由 Extract.cmake 生成的 Deform.inl；027 至 038 的算法在 [NativeModifiers.cpp](viewer/NativeModifiers.cpp)（镜像、实体化、螺旋、焊接、细分、骨架、线框、阵列、锐边分离、投射）和 [Smooth.cpp](viewer/Smooth.cpp)（平滑与拉普拉斯平滑）中直接用 C++ 实现，全部在本进程内同步计算，不再启动后台 Blender。032 的骨架半径可用滚轮调节。034 Remesh 需要 OpenVDB，暂未编译，见 [Dependencies.md](Dependencies.md)。Release 可用鼠标和快捷键，ImGui 面板仍限 Debug。

## 039 等价欧拉角

矩阵分解出的欧拉角不唯一：同一旋转有 `(x, y, z)` 与 `(x+π, π-y, z+π)` 两组解，每组还可加减 2π。每帧独立取“绝对值之和最小”的一组会在角度回绕 ±π、或两组解 L1 大小反转时跳变；按上一帧角度选最近等价解（compatible euler）可保持旋转曲线连续。

[039_CompatibleEuler](cases/039_CompatibleEuler.cpp) 提供三条旋转路径（Z 轴跨 π、俯仰跨万向锁、固定轴大角度扫描），左右视图分别显示当前旋转与上下两排（Naive / Compatible）的 X/Y/Z 角度曲线，橙线标出跳变采样。算法在 [Rotation.cpp](viewer/Rotation.cpp)（XYZ 顺序，R = Rz * Ry * Rx），面板可拖 t、自动播放与切换路径，细节见 [cases/039_CompatibleEuler.md](cases/039_CompatibleEuler.md)。

新项目支持 --test 参数边界测试，以及 --smoke 窗口拖动、撤销和适用的滚轮、插点、分支测试。

## 实现范围

[修改器源码索引](ModifierCases.md) 包含修改器入口及初步验证结果。

005 依赖 Manifold 静态库，本机 vcpkg 前缀暂无该包，因此暂不编译该实验（见 [Dependencies.md](Dependencies.md)）。可对照 Blender 的 `mesh_boolean_manifold.cc` 阅读（仓库未保留该文件）。示例省略 Mesh 属性转换、修改器和 Exact 求解器。006 用 BLI 独立演示求交，不能视为 Manifold 的内部执行记录。修改输入时同步更新固定测试值。

[Extract.cmake](Extract.cmake) 从仓库内的 [Blender 源码](third_party/blender/README.md) 提取九个几何函数和五个变形函数，生成 Intersection.cc 与 Deform.inl。#line 保留调试位置。升级 Blender 后应检查提取边界。BLI_assert.cc 单独关闭依赖 Blender 系统模块的回溯。Blender 代码遵循源文件中的 GPL 许可，参见 [COPYING](third_party/blender/COPYING)。其余几何与修改器逻辑按案例输入在 C++ 中改写自对应源码，本地改动不重新编译任何 Blender 模块。

## 本机重建

在 D:/04_Dev/blab 下运行 PowerShell。预设沿用本机 VS 默认的 x64 平台。安装包缺少的两个 ImGui 头文件已放入 [third_party/osgViewer/imgui](third_party/osgViewer/imgui)。CMake 自动部署 OSG、OpenThreads 和 vcpkg 的 z.dll。未修改系统 PATH。第三方依赖见 [Dependencies.md](Dependencies.md)。

~~~powershell
& D:/02_SDK/cmake/bin/cmake.exe --preset vs
& D:/02_SDK/cmake/bin/cmake.exe --build D:/04_Dev/0/blab --config Debug --parallel 5
& D:/02_SDK/cmake/bin/ctest.exe --test-dir D:/04_Dev/0/blab -C Debug --output-on-failure
& D:/04_Dev/0/blab/bin/Debug/026_SimpleDeform.exe --test
~~~

CTest 使用 --test 检查计算或场景构造。--smoke 会打开窗口，每个视图绘制两帧后退出。


