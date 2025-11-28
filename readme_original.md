# ONNX 模型查看工具

这是一个基于 ONNX Runtime 的命令行工具，用于查看 ONNX 模型的信息。

## 编译说明

确保系统中安装了支持 C++11 或更高版本的编译器以及 CMake。

### Windows 平台

在 Windows 上，您可以使用 Visual Studio 或 MinGW-w64 进行编译。

使用 MinGW-w64 编译：
```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

使用 Visual Studio 编译：
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Linux/macOS 平台

```bash
mkdir build
cd build
cmake ..
make
```

## 使用方法

```bash
onnx_model_viewer [选项] <模型文件路径>
```

### 选项

- `-h`, `--help`: 显示帮助信息
- `-i`, `--info`: 显示模型基本信息（默认）
- `-n`, `--nodes`: 显示模型节点信息
- `-t`, `--inputs`: 显示模型输入信息
- `-o`, `--outputs`: 显示模型输出信息

### 示例

```bash
# 显示模型基本信息
onnx_model_viewer -i model.onnx

# 显示模型节点信息
onnx_model_viewer --nodes model.onnx

# 显示完整模型信息
onnx_model_viewer model.onnx
```

## 功能特性

- [x] 支持 Windows、Linux、macOS
- [x] 支持 ONNX 模型查看
- [x] 支持 ONNX Runtime 库加载
- [x] 支持模型信息查看
- [x] 支持模型结构查看
- [x] 支持模型数据查看
- [x] 支持模型参数查看
- [ ] 支持模型推理
- [ ] 支持代码生成

## 注意事项

1. 确保 ONNX 模型文件路径正确
2. 工具依赖 ONNX Runtime v1.17.3
3. 当前版本主要实现模型信息查看功能