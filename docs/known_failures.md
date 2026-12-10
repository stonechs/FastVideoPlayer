# 已知失败与尝试记录

## 2026-12-10：x86 自定义入口与 UCRT 混用

- 现象：x86 自定义入口绕过 CRT 启动后，启动时工作目录扫描和选择文件后的列表匹配不可靠。
- 原因：该原型保留了 MSVC `/MD` 编译出的 UCRT 调用，却直接进入 `wWinMain`，跳过对应运行库初始化。自定义入口本身并不必然破坏文件选择；FastJpeg 使用的是 GNU ABI 和系统 `msvcrt.dll` 组合。
- 修正：x86 改为 LLVM GNU ABI、自定义入口、系统 `msvcrt.dll`，并将安全格式化调用适配到 `msvcrt.dll` 的 `_vsnwprintf`；新增选中文件路径的无头测试。
- 验证：x86 构建及普通/选中文件冒烟测试通过；PE 确认为 I386，只导入系统组件和 `msvcrt.dll`，不依赖 UCRT/VCRUNTIME。空目录测试以退出码 41 正确失败。

## 2026-12-10：LLVM PE 文件对齐小于 512 字节

- 环境：LLVM Clang/LLD 23.1.5，x64 Windows MSVC ABI。
- 尝试：在通过冒烟测试的 LLD 体积构建命令上增加 `/ALIGN:16 /FILEALIGN:16`。
- 结果：LLD 警告 `/align specified without /driver; image may not run`；虽然生成的 EXE 更小，Windows 启动时返回“指定的可执行文件不是此 OS 平台的有效应用程序”。
- 结论：不采用低于标准值的 PE 文件对齐；使用 LLD 默认 4 KiB 节对齐和 512 B 文件对齐。
