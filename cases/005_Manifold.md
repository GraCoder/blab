# 005 Manifold

## 目的
调用 Manifold 库对两个立方体做布尔运算，对比差集、并集、交集与输入，并验证体积与 `GetMeshGL` 跨步顶点读取。

## 运行与观察
- 两个边长 2 的立方体，B 平移 `(0.8, -0.6, 0.7)`，重叠体积 `1.2 × 1.4 × 1.3 = 2.184`。
- 视图 1 差集（体积 5.816）、2 并集（13.816）、3 交集（2.184）、4 输入。
- `GetMeshGL()` 输出顶点属性按 `numProp` 跨步读取，三角形索引用 `triVerts`。
- 控制台打印每个结果的 `Volume`；状态非 `NoError` 或体积误差超过 1e-5 时返回 1。

## 当前状态
本机 vcpkg 前缀没有 `manifold` 包，该目标未加入 CMake，见 [Dependencies.md](../Dependencies.md)。安装 Manifold 后恢复 `lab(005_Manifold ...)` 并链接 `manifold` 即可运行。
