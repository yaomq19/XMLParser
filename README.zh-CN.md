# XMLParser

中文 | [English](README.md)

仅依赖 **C++ 标准库** 的轻量 XML 解析实验库：零第三方依赖，适合学习、嵌入式或小工具场景。

当前版本：**0.1.0**（见 `xmlparser::version_string()`）。

## 功能（当前）

- **SAX 风格回调**：`SaxHandler` — `on_start_element` / `on_end_element` / `on_text`
- **解析子集**：嵌套元素、引号属性、空元素 `<tag/>`、文本节点
- **错误**：`std::expected<void, ParseError>`，含错误码与字节偏移

**尚未支持**（规划中，见 [`doc/PLAN.md`](doc/PLAN.md)）：注释、CDATA、处理指令、DOCTYPE、实体与字符引用、完整命名空间规则等。

## 依赖与要求

- **CMake** ≥ 3.20
- **编译器**支持 **C++23**（使用 `std::expected`、`std::span` 等）

## 构建

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

构建产物：

- 静态库：`xmlparser`（链接名依平台而定）
- 示例程序：`xmlparser_example`

## 使用

1. 将本仓库作为子项目，或安装/拷贝 `include/`，并在你的目标中 **链接** `xmlparser`、**包含目录** 指向 `include/`。
2. 继承 `xmlparser::SaxHandler`，实现回调；调用 `xmlparser::parse_sax(std::string_view, SaxHandler&)`。

回调中的 `string_view` **指向调用 `parse_sax` 时传入的缓冲区**，若需长期保存请自行拷贝。

更完整的示例见 [`example/main.cpp`](example/main.cpp)。

## 许可证

本项目以 [MIT 许可证](LICENSE) 发布。

## 文档

- 目标与路线图：[doc/PLAN.md](doc/PLAN.md)
