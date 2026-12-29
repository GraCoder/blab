# Blender 5.2 修改器筛选

依据本机 [modifier_type_init](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_util.cc#L204) 的 85 个注册项。扣除 None 和 26 个 Grease Pencil 项后有 58 项，包含内部类型、缓存与模拟。下表保留二星以上的网格实验。026 至 038 已实现，具体操作见 [README](README.md)。星级按实现可交互实验的估计成本划分。

## 13 个修改器实验

每行的名称链接到本机源码。交互列记录最初设计，实测列来自 Blender 5.2.0 LTS 后台求值，每行只覆盖样本参数。普通平滑和拉普拉斯平滑使用不同参数，位移量不能直接用于比较算法优劣。

| 编号与源码 | 鼠标操作和观察目标 | 样本实测 | 难度 |
|---|---|---|---|
| [026 SimpleDeform](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_simpledeform.cc#L79) | 拖动端部扭转、弯曲、锥化或拉伸，拖两道限位环控制作用区间 | 98 顶点，最大位移 0.7681 | ★★ |
| [027 Mirror](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_mirror.cc#L68) | 拖动镜像平面，让两片网格贴合，标出焊接缝 | 4 → 6 顶点，共享一条边 | ★★★ |
| [028 Solidify](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_solidify.cc#L61) | 拖动开口边调厚度，切换简单与复杂算法，观察凹角和侧壁 | 单面 → 8 顶点、6 面 | ★★★★ |
| [029 Screw](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_screw.cc#L193) | 在轴向剖面画折线，拖手柄调螺距，滚轮调分段 | 一条边旋转一圈 → 16 面 | ★★★ |
| [030 Weld](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_weld.cc#L88) | 拖近两块网格，显示距离阈值内的候选点，对比全局与连通模式 | 间隙 0.01，阈值 0.02，8 → 6 顶点 | ★★★ |
| [031 Subsurf](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_subsurf.cc#L192) | 拖动控制笼，叠加 Catmull-Clark 曲面，滚轮切换层级 | 立方体 6 → 24 面、26 顶点 | ★★★★ |
| [032 Skin](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_skin.cc#L2071) | 点选枝端拖出新分支，滚轮调节点半径，观察分叉补面 | Y 形骨架 3 边 → 44 面 | ★★★★ |
| [033 SmoothCompare](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_smooth.cc#L64) | 拖出局部凸起，同步比较普通平滑、拉普拉斯平滑和体积变化 | 最大位移分别 0.1500、0.2855 | ★★★ |
| [034 Remesh](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_remesh.cc#L139) | 拖动两个实体，改变体素尺寸，观察间隙何时消失 | 边长 2 的立方体，体素 0.2 → 726 面 | ★★★★ |
| [035 Wireframe](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_wireframe.cc#L72) | 拖边调整杆件厚度，对比拓扑线框和实体线框 | 立方体 6 → 48 面 | ★★★ |
| [036 Array](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_array.cc#L268) | 拖第二个实例定义步长，滚轮调数量，检查首尾合并 | 默认 8 → 16 顶点 | ★★ |
| [037 EdgeSplit](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_edgesplit.cc#L98) | 拖折页改变二面角，分离后沿法线拉开观察裂缝 | 立方体 8 → 24 顶点，仍为 6 面 | ★★★ |
| [038 Cast](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_cast.cc#L81) | 移动作用中心，拖半径球，将网格压向球面、柱面或方盒 | 98 顶点，最大位移 0.4152 | ★★ |

## 代码怎么拆

- **直接进入 C++ 调试**。SimpleDeform 的 axis_limit、simpleDeform_taper、stretch、twist、bend 是相对独立的逐点函数。Extract.cmake 已扩展到 modifiers/intern。026 采用 Z 轴限位，弯曲绕 Y 轴，其他模式沿 Z 轴。SimpleDeformParity 逐点对照官方 Blender。
- **可拆循环**。Smooth 的核心是累加相邻边中点，Cast 需分离物体变换与权重。拉普拉斯平滑另有 [稀疏求解和体积保持](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_laplaciansmooth.cc#L459)。
- **先用完整 Blender 求值**。Mirror、Screw、Weld、Solidify、Wireframe、EdgeSplit、Skin 依赖 Mesh 或 BMesh。Solidify 分成 [简单挤出](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_solidify_extrude.cc#L150) 与 [复杂拓扑](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_solidify_nonmanifold.cc#L138) 两条路径。Subsurf 和体素 Remesh 还涉及细分和体积库。后台求值可以验证结果，F11 仍只能进入 BLab 自身代码。
- **交互层**。[ModifierLab.cpp](viewer/ModifierLab.cpp) 实现鼠标拾取、控制点、轴约束及异步预览。后台协议传递参数、点坐标、半径和父节点编号，OSG 独立显示控制笼和骨架。

## 已有 Case 的增量

- 024 在折叠之外已增加 [平面融并与反细分](C:/Users/t/dev/blender/source/blender/modifiers/intern/MOD_decimate.cc#L187)。在每面 4×4 的立方体上，96 面分别变为 6 面和 24 面。反细分使用两次迭代。
- 023 是 BMesh 分段加平滑。031 的控制笼细分改变顶点位置，适合并排比较。018 的边插点和 037 的沿锐边断开也是不同操作。
- 014 已涵盖三角化，016 可增加最近表面与投影对比，021 可增加角度限制与权重，005、025 可共用可拖动的布尔操作数。

## 其余方向

- **控制器与绑定**。Hook、Warp、Curve、Lattice 适合做鼠标拖控制点的下一组。MeshDeform、SurfaceDeform、LaplacianDeform、CorrectiveSmooth 需要保留绑定或参考状态。Armature、ShapeKey、Multires 还需要骨架、形态键或多级数据。
- **属性与着色**。NormalEdit、WeightedNormal 需支持面角法线，DataTransfer、WeightVGEdit、WeightVGMix、WeightVGProximity、Mask 适合先做权重热图。UVProject、UVWarp 需要 UV 和棋盘纹理。当前只显示位置、边与三角形，很多变化不可见。
- **时间与外部数据**。Displace、Wave、Build 可共用纹理或时间轴。MeshCache、MeshSequenceCache 依赖缓存输入。Cloth、Softbody、Collision、Surface、Fluid、Ocean、DynamicPaint、ParticleSystem、ParticleInstance、Explode 需要按帧求值、模拟或粒子场景。
- **其他数据类型**。MeshToVolume、VolumeDisplace、VolumeToMesh 适合合成一个体积往返实验。Nodes 需要先选定节点图。Grease Pencil 另需笔画数据与显示支持。

## 复现实测

[ModifierProbe.py](ModifierProbe.py) 在独立后台进程里构建临时输入，不保存场景。脚本检查输出是否有面，以及拓扑不变时是否发生顶点位移。每行两组三元组分别为输入和输出的顶点数、边数、面数。拓扑不变时附最大顶点位移。

~~~powershell
& D:/04_Dev/0/blab/blender-5.2.0-windows-x64/blender.exe -b --factory-startup --disable-autoexec --python-exit-code 1 --python ./ModifierProbe.py
~~~

