# 架构决策

## 2026-12-10：默认使用 Clang/LLD 构建 x64 最小体积版本

- 保持 C、Win32、Media Foundation、D3D11、DXGI 和 DirectComposition 实现不变；用 `clang-cl` 的 `-Oz` 和 LLD 的 `/OPT:REF`、`/OPT:ICF`、COMDAT 节裁剪与只读节合并减小最终 EXE。
- 使用 Windows 标准 PE 对齐（节对齐 4 KiB、文件对齐 512 B）。16 B 文件对齐会让 Windows 拒绝启动，已记录在 `docs/known_failures.md`。
- 为减少最终文件，使用 `/FIXED /DYNAMICBASE:NO`，移除最终映像 `.reloc` 并关闭 ASLR；这是明确的体积与地址随机化安全性取舍。对象文件链接重定位不受影响。
- 对 `FastVideoPlayer` V1.0.1 源码的验证结果：Clang/LLD 产物 157,696 B，MSVC 基线 159,232 B；无头冒烟测试通过。
