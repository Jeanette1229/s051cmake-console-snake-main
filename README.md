# 双字节版的贪吃蛇
这个存储库是一个用 C++ 实现的双字节版的贪吃蛇游戏，用 CMake 构建。 

[![Build Status](https://github.com/xLab-HDU/s051cmake-console-snake/actions/workflows/ci.yml/badge.svg)](https://github.com/xLab-HDU/s051cmake-console-snake/actions)

## How to Use

### 标准编译
```sh
# configure the project
cmake -B build

# build the project
cmake --build build

# test the project
cd build
ctest --output-on-failure

# run the project
./build/bin/main.exe
```

### 静态编译（推荐部署）
```sh
# 配置为Release版本并启用静态链接
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-static -static-libgcc -static-libstdc++"

# 编译项目
cmake --build build --config Release -j4

# 输出文件: build/bin/main.exe (可直接双击运行)
```

### VS Code 快速编译
- 按 `Ctrl+Shift+B` 进行默认编译（静态Release版本）
- 或 `Ctrl+Shift+P` → Tasks: Run Task → compile-static

### 打包
```sh
cpack -G ZIP
# or
cpack -G NSIS
```

## 部署说明

✅ **静态编译优势**：
- 生成独立可执行文件（2.7 MB）
- 双击直接运行，无需安装依赖
- 支持 Windows 10/11 开箱即用
- 无需外部 DLLs（libgcc, libstdc++）

📦 **分发 main.exe** 到任何 Windows 10/11 电脑即可运行

详见 [COMPILE_GUIDE.md](COMPILE_GUIDE.md) 获取完整编译配置说明。

## License

The source code is dual licensed under Public Domain and MIT -- choose whichever you prefer.
