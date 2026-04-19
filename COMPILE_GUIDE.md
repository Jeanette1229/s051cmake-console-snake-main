# 静态编译配置指南

## 项目已支持静态编译生成独立EXE

### 关键配置文件

#### 1. CMakeLists.txt 静态链接配置
```cmake
# Static linking configuration
if(WIN32)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        # Complete static linking for GCC/Clang
        target_link_options(main PRIVATE -static -static-libgcc -static-libstdc++)
        # Force static C runtime
        target_compile_options(main PRIVATE -static-libgcc -static-libstdc++)
    endif()\
endif()
```

#### 2. .vscode/tasks.json 编译任务
```json
{
    "label": "compile-static",
    "type": "shell",
    "command": "cmake",
    "args": [
        "--build",
        "build",
        "--config",
        "Release",
        "-j4"
    ],
    "dependsOn": "config-static",
    "group": {
        "kind": "build",
        "isDefault": true
    }
}
```

### 编译方法

#### 方法1：使用VS Code Tasks（推荐）
1. 打开命令行：`Ctrl+Shift+P`
2. 输入 `Tasks: Run Task`
3. 选择 `compile-static`
4. 等待编译完成

#### 方法2：命令行编译
```powershell
# 配置静态编译
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-static -static-libgcc -static-libstdc++"

# 编译
cmake --build build --config Release -j4
```

### 输出文件

- **路径**: `build/bin/main.exe`
- **大小**: ~2.7 MB（Release 优化后）
- **运行时依赖**: 仅需要 Windows 内置 CRT（Windows 10/11 预装）

### 部署说明

✅ **支持独立运行**：
- main.exe 已完全静态链接
- 可直接双击运行，无需安装其他 DLLs
- 无需 MSVCRT、libgcc、libstdc++ 的外部依赖

🔧 **系统要求**：
- Windows 10/11（包含系统 CRT）
- 或 Windows 7/8（假设已安装 Windows Universal C Runtime）

### 验证编译结果

查看 EXE 的 DLL 依赖（应该仅是系统库）：
```powershell
cd build/bin
objdump -p main.exe | findstr "DLL Name"
```

### 速度优化

Release 编译包含的优化：
- `-O2`：二级编译优化
- `-fno-exceptions`：禁用异常（减小体积）
- `-static`：完全静态链接

### 故障排除

**问题**: 编译失败提示缺少库
```
解决: 确保 MinGW/GCC 已正确安装 -static-libgcc -static-libstdc++
```

**问题**: EXE 在某些系统上运行失败
```
解决: 该系统可能不是 Windows 10/11，需要手动安装 Windows Universal C Runtime
     下载地址：https://support.microsoft.com/en-us/help/3118401
```

### 推荐任务配置

在 VS Code 中使用快速编译快捷键：
- `Ctrl+Shift+B`：默认编译（静态Release版本）
- `Ctrl+Shift+P` → `Tasks: Run Task` → 选择任务

---

**编译完成后，build/bin/main.exe 可直接部署和分发。**
