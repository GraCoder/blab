# BLab Case 索引

每个实验的详细说明在对应 md 中，源码在 `cases/` 下同名 `.cpp`。运行方式、按键约定和公共代码见 [README.md](README.md)。

- 运行：`bin/Debug/<编号>_<名称>.exe`，加 `--test` 做参数边界/数值自检，加 `--smoke` 走窗口自动交互测试。
- 视图按键：数字键选视图，左右方向键循环，空格复位视角，Esc 退出。
- 修改器实验（026 至 038）额外按键：左键拖控制柄或网格，`x` / `y` / `z` 轴约束，滚轮调面板指定的参数，`Backspace` 或 `Ctrl+Z` 撤销，`r` 或面板 `Reset` 复位，`Alt+左键` 旋转相机。
- 编译状态：005、034 因缺少三方库暂未编译，见 [Dependencies.md](Dependencies.md)。

## 公共几何与框架（000 至 015）

| 编号 | 名称 | 说明 | 文档 | 源码 |
|---|---|---|---|---|
| 000 | BlenderMath | 直接使用 BLI 数学头，控制台验证 cross/dot | [000_BlenderMath.md](cases/000_BlenderMath.md) | [cpp](cases/000_BlenderMath.cpp) |
| 001 | Viewer | 最小 OSG 场景：XYZ 三轴与原点 | [001_Viewer.md](cases/001_Viewer.md) | [cpp](cases/001_Viewer.cpp) |
| 002 | CreateCube | `cube()` 生成的 36 顶点 / 12 三角形立方体 | [002_CreateCube.md](cases/002_CreateCube.md) | [cpp](cases/002_CreateCube.cpp) |
| 003 | TwoCubes | 多输入场景与视图切换 | [003_TwoCubes.md](cases/003_TwoCubes.md) | [cpp](cases/003_TwoCubes.cpp) |
| 004 | TriangleIntersection | `isect_tri_tri_v3_ex` 三角形求交与公共线段 | [004_TriangleIntersection.md](cases/004_TriangleIntersection.md) | [cpp](cases/004_TriangleIntersection.cpp) |
| 005 | Manifold | Manifold 库布尔运算（差/并/交）；**缺 manifold，未编译** | [005_Manifold.md](cases/005_Manifold.md) | [cpp](cases/005_Manifold.cpp) |
| 006 | BooleanDebug | 穷举两立方体三角形对求交，交线总长 7.8 | [006_BooleanDebug.md](cases/006_BooleanDebug.md) | [cpp](cases/006_BooleanDebug.cpp) |
| 007 | BMesh | 栈上手工搭建 BMesh 单三角形拓扑与面环 | [007_BMesh.md](cases/007_BMesh.md) | [cpp](cases/007_BMesh.cpp) |
| 008 | RayCast | 交互式射线-三角形求交与重心坐标 | [008_RayCast.md](cases/008_RayCast.md) | [cpp](cases/008_RayCast.cpp) |
| 009 | ClosestPoint | 交互式点到三角形最近点 | [009_ClosestPoint.md](cases/009_ClosestPoint.md) | [cpp](cases/009_ClosestPoint.cpp) |
| 010 | Bisect | 倾斜平面截切立方体的截面多边形 | [010_Bisect.md](cases/010_Bisect.md) | [cpp](cases/010_Bisect.cpp) |
| 013 | Snap | 鼠标吸附到立方体顶点/边/面并放置标记 | [013_Snap.md](cases/013_Snap.md) | [cpp](cases/013_Snap.cpp) |
| 015 | BVHTree | 自制 BVH 建树与射线遍历，对比暴力遍历 | [015_BVHTree.md](cases/015_BVHTree.md) | [cpp](cases/015_BVHTree.cpp) |

## 网格拓扑实验（014、016 至 025）

由 `viewer/Topology.cpp` 按固定输入改写实现，界面用 `BlenderLab.cpp` 的通用参数面板。

| 编号 | 名称 | 说明 | 文档 | 源码 |
|---|---|---|---|---|
| 014 | Triangulate | 凹八边形耳切三角化，Ear clip 与 Beauty 对比 | [014_Triangulate.md](cases/014_Triangulate.md) | [cpp](cases/014_Triangulate.cpp) |
| 016 | Shrinkwrap | 平面网格沿 -Z 投影到解析球面 | [016_Shrinkwrap.md](cases/016_Shrinkwrap.md) | [cpp](cases/016_Shrinkwrap.cpp) |
| 017 | BMeshCreate | 从顶点/面建立棱柱的 BMesh 盘环与径向环 | [017_BMeshCreate.md](cases/017_BMeshCreate.md) | [cpp](cases/017_BMeshCreate.cpp) |
| 018 | BMeshSplit | 分裂边插入顶点并可选分裂顶面 | [018_BMeshSplit.md](cases/018_BMeshSplit.md) | [cpp](cases/018_BMeshSplit.cpp) |
| 019 | BisectPlane | 平面切开立方体并封口，保留一侧 | [019_BisectPlane.md](cases/019_BisectPlane.md) | [cpp](cases/019_BisectPlane.cpp) |
| 020 | Extrude | 点/边/面三种挤出 | [020_Extrude.md](cases/020_Extrude.md) | [cpp](cases/020_Extrude.cpp) |
| 021 | Bevel | 立方体全部边角圆角倒角 | [021_Bevel.md](cases/021_Bevel.md) | [cpp](cases/021_Bevel.cpp) |
| 022 | Inset | 顶面区域内插与深度偏移 | [022_Inset.md](cases/022_Inset.md) | [cpp](cases/022_Inset.cpp) |
| 023 | Subdivide | 边切割 + 网格填充 + 平滑 | [023_Subdivide.md](cases/023_Subdivide.md) | [cpp](cases/023_Subdivide.cpp) |
| 024 | Decimate | Collapse / Planar / Unsubdivide 三种简化 | [024_Decimate.md](cases/024_Decimate.md) | [cpp](cases/024_Decimate.cpp) |
| 025 | BoxBoolean | 固定轴对齐双盒布尔（差/并/交），旧 `025_BooleanExact` 的替代 | [025_BoxBoolean.md](cases/025_BoxBoolean.md) | [cpp](cases/025_BoxBoolean.cpp) |

## 修改器实验（026 至 038）

由 `viewer/NativeModifiers.cpp`（部分在 `Smooth.cpp`）按固定输入改写实现，交互层在 `viewer/ModifierLab.cpp`。

| 编号 | 名称 | 说明 | 文档 | 源码 |
|---|---|---|---|---|
| 026 | SimpleDeform | Twist / Bend / Taper / Stretch，直接提取 Blender 逐点函数 | [026_SimpleDeform.md](cases/026_SimpleDeform.md) | [cpp](cases/026_SimpleDeform.cpp) |
| 027 | Mirror | 平面镜像与阈值焊接 | [027_Mirror.md](cases/027_Mirror.md) | [cpp](cases/027_Mirror.cpp) |
| 028 | Solidify | 单层折板加厚成封闭壳体 | [028_Solidify.md](cases/028_Solidify.md) | [cpp](cases/028_Solidify.cpp) |
| 029 | Screw | XZ 剖面绕 Z 轴旋转扫描，可加节点调螺距/分段 | [029_Screw.md](cases/029_Screw.md) | [cpp](cases/029_Screw.cpp) |
| 030 | Weld | 两片网格按距离阈值合并顶点 | [030_Weld.md](cases/030_Weld.md) | [cpp](cases/030_Weld.cpp) |
| 031 | Subsurf | 可拖动控制笼的 Catmull-Clark / Simple 细分 | [031_Subsurf.md](cases/031_Subsurf.md) | [cpp](cases/031_Subsurf.cpp) |
| 032 | Skin | Y 形骨架蒙皮成管，可调节点半径与细分 | [032_Skin.md](cases/032_Skin.md) | [cpp](cases/032_Skin.cpp) |
| 033 | SmoothCompare | 普通平滑与拉普拉斯平滑（Eigen，体积保持）并排对比 | [033_SmoothCompare.md](cases/033_SmoothCompare.md) | [cpp](cases/033_SmoothCompare.cpp) |
| 034 | Remesh | 体素重网格；**缺 OpenVDB，未编译** | [034_Remesh.md](cases/034_Remesh.md) | [cpp](cases/034_Remesh.cpp) |
| 035 | Wireframe | 立方体面替换为有厚度的杆件框架 | [035_Wireframe.md](cases/035_Wireframe.md) | [cpp](cases/035_Wireframe.cpp) |
| 036 | Array | 立方体实例阵列，可焊接接缝 | [036_Array.md](cases/036_Array.md) | [cpp](cases/036_Array.cpp) |
| 037 | EdgeSplit | 折页锐边按二面角阈值断开并拉开 | [037_EdgeSplit.md](cases/037_EdgeSplit.md) | [cpp](cases/037_EdgeSplit.cpp) |
| 038 | Cast | 网格向球面/柱面/盒体投影 | [038_Cast.md](cases/038_Cast.md) | [cpp](cases/038_Cast.cpp) |

## 旋转与欧拉角

| 编号 | 名称 | 说明 | 文档 | 源码 |
|---|---|---|---|---|
| 039 | CompatibleEuler | 矩阵求欧拉角的跳变，以及按上一帧选等价解的连续化 | [039_CompatibleEuler.md](cases/039_CompatibleEuler.md) | [cpp](cases/039_CompatibleEuler.cpp) |

## 相关文档

- [README.md](README.md)：总览、断点建议与构建重建命令
- [ModifierCases.md](ModifierCases.md)：Blender 修改器筛选与实测样本
- [Dependencies.md](Dependencies.md)：已用与暂缺的第三方依赖
- [third_party/blender/README.md](third_party/blender/README.md)：保留的 Blender 源码范围
