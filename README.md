# BLab · Blender 几何实验

用 Visual Studio 2026 打开 [BLab.slnx](D:/04_Dev/0/blab/BLab.slnx)，选择 x64 Debug。建议从 005_Manifold 开始。也可以直接运行 [Debug 目录](D:/04_Dev/0/blab/bin/Debug) 中的 exe。

OSG Trackball 使用左键旋转、中键平移、滚轮缩放、空格复位。数字键从 1 开始选择场景，左右方向键循环切换，Esc 退出。窗口标题列出可用视图，控制台输出当前选择。黄色点线关闭深度测试，方便检查模型背面的交线。

## 第一组实验

| 程序 | 断点和观察目标 |
|---|---|
| [000](cases/000_BlenderMath.cpp) | 在 math::cross 处进入 BLI_math_vector.hh。交换两个向量，观察法线的符号。此例仅输出到控制台。 |
| [001](cases/001_Viewer.cpp) | 进入 [draw](viewer/View.cpp)，看一组线段如何成为 osg::Geometry，红绿蓝对应 XYZ。 |
| [002](cases/002_CreateCube.cpp) | 在 cube 中看 8 个顶点如何按位编号，6 个面拆成 12 个三角形。线框包含对角线。 |
| [003](cases/003_TwoCubes.cpp) | 按 1 看两输入，2 和 3 各看一个。B 相对 A 平移 (0.8, -0.6, 0.7)。 |
| [004](cases/004_TriangleIntersection.cpp) | 在第二次求交时进入 [math_geom.cc](C:/Users/t/dev/blender/source/blender/blenlib/intern/math_geom.cc#L2344)。side 保存平面方程值，range 是两段在交线方向上的投影。公共段端点为 (0, ±1, 0)。该函数对共面输入返回 false，不能据此判断共面区域是否重叠。 |
| [005](cases/005_Manifold.cpp) | 1 差集、2 并集、3 交集、4 输入。先预测重叠体积 1.2 × 1.4 × 1.3 = 2.184，再检查 Volume。GetMeshGL 输出的顶点按 numProp 跨步读取。 |
| [006](cases/006_BooleanDebug.cpp) | 1 输入、2 命中的三角形、3 叠加交线、4 单看交线。检查 144 对三角形，交线总长应为 7.8。黄点包含三角化引入的分段点。 |
| [007](cases/007_BMesh.cpp) | 在 p=p->next 处跟踪 [BMLoop](C:/Users/t/dev/blender/source/blender/bmesh/bmesh_class.hh)。按 1 至 3 看起点和出边。每条边只有一个面，radial_next 指向自身。这里只手工连接单面局部结构，没有分配完整 BMesh。 |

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
| [025_BooleanExact](cases/025_BooleanExact.cpp) | 平移第二个立方体，对比精确差、并、交。默认交集体积 2.184。 |

013 和 015 直接调用提取的 Blender BLI 函数，可从 C++ 单步进入 math_geom.cc。吸附目标搜索以及 BVH 的中位数建树、遍历由案例实现。015 使用射线盒和射线三角形求交函数。

014 和 016 至 025 使用 [BlenderLab.cpp](viewer/BlenderLab.cpp) 在每个窗口启动一个后台 Blender 5.2 进程。参数定义位于各自的 cpp 文件，算法调用见 [geometry.py](cases/geometry.py) 中的 operations 映射。参数变化时同步计算，返回顶点、原始边和显示用三角形。Edges 仅显示拓扑边，Points 标记顶点，Reset 恢复默认参数。复杂网格可能使滑块响应变慢。退出窗口时后台脚本退出，不保存场景。当前使用官方 Release 版 Blender，Visual Studio 的 F11 只能跟踪本进程中的代码。

默认使用构建目录下的 blender-5.2.0-windows-x64/blender.exe。新机器可从 [官方目录](https://download.blender.org/release/Blender5.2/) 下载 Windows x64 ZIP，核对官方 SHA256 后解压到构建目录，或在配置时指定 -DBLENDER_EXECUTABLE=已有安装路径/blender.exe。运行时需保留 cases/geometry.py。--test 会测试每个参数的上下界、各枚举选项和默认值。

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
| [032_Skin](cases/032_Skin.cpp) | 移动骨架黄点，Shift + 从节点拖出分支，指向节点滚轮调半径。最多 24 个节点。 |
| [033_SmoothCompare](cases/033_SmoothCompare.cpp) | 上下拖峰值，滚轮调迭代次数。蓝色为普通平滑，橙色为拉普拉斯平滑。Preserve 控制后者的体积保持。 |
| [034_Remesh](cases/034_Remesh.cpp) | 左右拖动改变两个球的间距，滚轮调体素尺寸。 |
| [035_Wireframe](cases/035_Wireframe.cpp) | 左右拖杆件改变粗细，Replace 控制是否保留原始面。 |
| [036_Array](cases/036_Array.cpp) | 拖末端黄点调间距和高度差，滚轮修改实例数。Step 为 0.75 且 Rise 为 0 时可观察相邻合并。 |
| [037_EdgeSplit](cases/037_EdgeSplit.cpp) | 上下拖折页改夹角，滚轮改锐边阈值。Separate 沿法线拉开断开的面以显示分离结果。 |
| [038_Cast](cases/038_Cast.cpp) | 拖中心点移动作用区域，滚轮改半径，切换球、柱、方盒。 |

[ModifierLab.cpp](viewer/ModifierLab.cpp) 的 Cursor 负责屏幕投影、平面拖动和三角形拾取，Editor 管理输入、历史与预览。026 在 C++ 调用由 Extract.cmake 生成的 Deform.inl，正常运行无需启动 Blender。--parity 启动 Blender 对比四种模式、三档强度下的 148 个顶点，允许误差 1e-5。027 至 038 通过 [modifiers.py](cases/modifiers.py) 调用官方 Blender 5.2。每个窗口同时只有一个后台计算，连续拖动时保留最新待算参数，预览可能稍晚更新。Release 可用鼠标和快捷键，ImGui 面板仍限 Debug。

新项目支持 --test 参数边界测试，以及 --smoke 窗口拖动、撤销和适用的滚轮、插点、分支测试。

## 实现范围

[修改器源码索引](ModifierCases.md) 包含修改器入口及初步验证结果。

005 直接链接 Blender 依赖目录里的 Manifold 静态库。可对照 [Blender 的适配代码](C:/Users/t/dev/blender/source/blender/geometry/intern/mesh_boolean_manifold.cc) 阅读。示例省略 Mesh 属性转换、修改器和 Exact 求解器。006 用 BLI 独立演示求交，不能视为 Manifold 的内部执行记录。修改输入时同步更新固定测试值。

[Extract.cmake](Extract.cmake) 从本地 Blender 5.2 按签名与顶格结束花括号截取九个原函数，写入构建目录 Intersection.cc。#line 保留调试位置。升级 Blender 后应检查提取边界。BLI_assert.cc 单独关闭依赖 Blender 系统模块的回溯。Blender 代码遵循源文件中的 GPL 许可，参见 [COPYING](C:/Users/t/dev/blender/COPYING)。

## 本机重建

在 D:/04_Dev/blab 下运行 PowerShell。预设沿用本机 VS 默认的 x64 平台。OSG_SOURCE_INCLUDE 指向与本机 OSG 匹配的源码 include 目录，补充安装包缺少的 osgViewer/imgui 头文件。OSG 3.9.0 的两种配置都用 /MD，因此 Debug 也链接兼容的 manifold.lib。CMake 自动部署 OSG、OpenThreads、TBB 和 vcpkg 的 z.dll。未修改系统 PATH。

~~~powershell
& D:/02_SDK/cmake/bin/cmake.exe --preset vs
& D:/02_SDK/cmake/bin/cmake.exe --build D:/04_Dev/0/blab --config Debug --parallel 5
& D:/02_SDK/cmake/bin/ctest.exe --test-dir D:/04_Dev/0/blab -C Debug --output-on-failure
& D:/04_Dev/0/blab/bin/Debug/005_Manifold.exe --smoke
~~~

CTest 使用 --test 检查计算或场景构造。--smoke 会打开窗口，每个视图绘制两帧后退出。


