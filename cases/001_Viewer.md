# 001 Viewer

## 目的
最小 OSG 视图实验：把三条坐标轴线段和一个原点画成 `Scene`，熟悉 `lab::show` 与 `View.cpp` 的多视图框架。

## 运行与观察
- 红、绿、蓝三条线分别沿 X、Y、Z 轴，长度 2；金色点是原点。
- 进入 `draw()`（`viewer/View.cpp`）可看一组线段顶点如何变成 `osg::Geometry`、`osg::Vec4Array` 颜色和 `osg::DrawArrays`。
- 相机：左键旋转、中键平移、滚轮缩放、空格复位；数字键从 1 开始切换视图，左右方向键循环，Esc 退出。
- 金色点线关闭深度测试并放在单独渲染 bin，便于检查模型中背面交线。

## 相关源码
- `viewer/View.cpp`：`Scene::lines` / `points` / `draw`
- `cases/001_Viewer.cpp`
