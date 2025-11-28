# ONNX 模型查看工具

这是一个基于 ONNX Runtime 的跨平台命令行工具，用于查看 ONNX 模型的信息。

![Platform](https://img.shields.io/badge/platform-windows%20%7C%20linux%20%7C%20macos-lightgrey)
![Language](https://img.shields.io/badge/language-C%2B%2B-blue)
![License](https://img.shields.io/badge/license-MIT-green)

## 功能特性

- [x] 支持 Windows、Linux、macOS
- [x] 支持 ONNX 模型查看
- [x] 支持 ONNX Runtime 库加载
- [x] 支持模型信息查看
- [x] 支持模型结构查看
- [x] 支持模型数据查看
- [x] 支持模型参数查看
- [x] 支持模型元数据查看
- [ ] 支持模型推理
- [ ] 支持代码生成

## 编译说明

### 系统要求

- C++11 或更高版本的编译器
- CMake 3.10 或更高版本

### Windows 平台

使用 Visual Studio 编译：
```bash
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -T v143 -A x64
cmake --build . --config Release
```

### Linux/macOS 平台

```bash
mkdir build
cd build
cmake ..
make
```

> 注意：首次编译时，CMake 会自动从 GitHub 下载 ONNX Runtime 库，确保网络连接正常。

## 使用方法

编译完成后，在 `build/Release` (Windows) 或 `build` (Linux/macOS) 目录下会生成可执行文件。

```bash
onnx_model_viewer [选项] <模型文件路径>
```

### 选项

- `-h`, `--help`: 显示帮助信息
- `-i`, `--info`: 显示模型基本信息（默认）
- `-n`, `--nodes`: 显示模型节点信息
- `-t`, `--inputs`: 显示模型输入信息
- `-o`, `--outputs`: 显示模型输出信息
- `-m`, `--metadata`: 显示模型元数据信息

### 示例

```bash
# 显示模型基本信息
onnx_model_viewer -i model.onnx

# 显示模型节点信息
onnx_model_viewer --nodes model.onnx

# 显示完整模型信息
onnx_model_viewer model.onnx

# 显示模型元数据
onnx_model_viewer -m model.onnx
```

## 项目结构

```
.
├── src/                    # 源代码目录
│   ├── main.cpp           # 主程序入口
│   ├── ModelViewer.h      # 模型查看器头文件
│   └── ModelViewer.cpp    # 模型查看器实现
├── CMakeLists.txt         # CMake 构建配置
└── README.md              # 项目说明文档
```

## 技术细节

### 依赖库

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) - 用于加载和解析 ONNX 模型

### 架构设计

1. 使用 ONNX Runtime 加载模型文件
2. 提取模型的输入/输出信息
3. 解析模型的结构和参数
4. 通过命令行界面展示相关信息

## 注意事项

1. 确保 ONNX 模型文件路径正确
2. 首次编译时需要网络连接以下载 ONNX Runtime 库
3. 当前版本主要实现模型信息查看功能
4. 工具会自动适配不同平台的 ONNX Runtime 库

## 许可证

本项目采用 MIT 许可证，详情请见 [LICENSE](LICENSE) 文件。