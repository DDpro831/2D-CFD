# 2D-CFD (C++)

已按模块化重构为可扩展的二维流体仿真工程，便于后续替换/扩展算法。

## 目录结构

- `include/matrix`：矩阵数据结构、拉普拉斯组装、矩阵列出接口
- `include/io`：模型配置读取、场数据输出
- `include/boundary`：边界条件接口与实现
- `include/material`：材料属性与材料库
- `include/interpolation`：插值接口与双线性插值
- `include/solver`：线性求解器接口与 Gauss-Seidel 实现
- `include/fluid`：流场数据结构与仿真驱动器
- `src/*`：对应实现
- `model.cfg`：示例模型配置
- `main.cpp`：入口程序（组合各模块）

## 构建与运行

```bash
g++ -std=c++17 -O2 -Iinclude \
  main.cpp \
  src/material/MaterialLibrary.cpp \
  src/boundary/SimpleBoundary.cpp \
  src/interpolation/BilinearInterpolator.cpp \
  src/matrix/MatrixAssembler.cpp \
  src/matrix/MatrixLister.cpp \
  src/solver/GaussSeidelSolver.cpp \
  src/io/ModelLoader.cpp \
  src/io/FieldWriter.cpp \
  src/fluid/FluidSimulator.cpp \
  -o fluid2d

./fluid2d
```

运行后输出：
- `density_final.ppm`：最终密度场
- 控制台输出：部分拉普拉斯矩阵项 + 中心密度采样

## 可扩展接口说明

- 替换插值算法：继承 `Interpolator`
- 替换求解器：继承 `LinearSolver`
- 替换边界条件：继承 `BoundaryCondition`
- 扩展矩阵构造：继承/改写 `MatrixAssembler`
- 扩展材料数据库：向 `MaterialLibrary` 注册新材料
