# C++17 代码风格

这套配置采用 Google 排版，并对命名和缩进做了项目级调整。适用于普通 C++ 项目和 OpenCV 教学示例。完整规则见 [AGENTS.md](AGENTS.md)。

| 对象 | 写法 |
| --- | --- |
| 类、结构体、枚举类型 | `BinaryThreshold` |
| 函数、方法 | `applyToPixel` |
| 变量、参数、命名空间、文件名 | `gray_image`、`image_processing`、`image_processor.cpp` |
| 私有成员、常量 | `threshold_`、`MAX_THRESHOLD` |
| 排版 | 4 空格、100 列、左大括号同行、`const cv::Mat& src` |

## 接入已有项目

在目标项目根目录执行以下命令。假设两个仓库位于同一父目录，已有同名文件会跳过，请逐项合并差异，特别是 AGENTS.md 中的项目指令。

```sh
cp -n ../cplus_style/{.clang-format,.clang-tidy,.editorconfig,AGENTS.md} .
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

编译数据库使用 Ninja 或 Unix Makefiles 生成。多目录独立构建的教学项目从各课的 CMakeLists.txt 所在目录执行 CMake。仅复制四个规则文件，保留目标项目自己的构建入口。

## 在本仓库验证

macOS 缺少工具时可用 `brew install llvm cmake`，再执行 `export PATH="$(brew --prefix llvm)/bin:$PATH"`。

```sh
cmake -S . -B build
clang-format --dry-run --Werror examples/threshold.cpp
clang-tidy --verify-config
clang-tidy -p build examples/threshold.cpp
cmake --build build
ctest --test-dir build --output-on-failure
```

[灰度二值化示例](examples/threshold.cpp) 只依赖 C++17。编译期检查阈值前后及相等时的输出，CTest 检查黑色像素。迁移到其他项目时替换示例路径。

编辑器通过 .editorconfig 统一换行和缩进。用 clang-format -i 格式化选定文件，检查头文件重排是否影响编译。clang-tidy 检查命名、大括号、资源管理、性能及潜在错误，默认告警不阻断构建。保留显式类型和短坐标名，不强制尾置返回类型或为每个数学系数命名。文件名、算法语义和教学注释由人工或 Codex 审查。

## 参考

- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) 与 [C++ Best Practices](https://github.com/cppbestpractices/cppbestpractices)
- [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) 与 [OpenCV Coding Style](https://github.com/opencv/opencv/wiki/Coding_Style_Guide)
- [LLVM Coding Standards](https://llvm.org/docs/CodingStandards.html)、[ClangFormat](https://clang.llvm.org/docs/ClangFormatStyleOptions.html) 与 [Clang-Tidy](https://clang.llvm.org/extra/clang-tidy/)
