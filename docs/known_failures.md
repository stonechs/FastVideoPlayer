# 已知失败与尝试记录

## 2026-12-10：LLVM PE 文件对齐小于 512 字节

- 环境：LLVM Clang/LLD 23.1.5，x64 Windows MSVC ABI。
- 尝试：在通过冒烟测试的 LLD 体积构建命令上增加 `/ALIGN:16 /FILEALIGN:16`。
- 结果：LLD 警告 `/align specified without /driver; image may not run`；虽然生成的 EXE 更小，Windows 启动时返回“指定的可执行文件不是此 OS 平台的有效应用程序”。
- 结论：不采用低于标准值的 PE 文件对齐；使用 LLD 默认 4 KiB 节对齐和 512 B 文件对齐。
