# 架构决策

## 2026-12-10：默认使用 Clang/LLD 构建 x64 最小体积版本

- 保持 C、Win32、Media Foundation、D3D11、DXGI 和 DirectComposition 实现不变；用 `clang-cl` 的 `-Oz` 和 LLD 的 `/OPT:REF`、`/OPT:ICF`、COMDAT 节裁剪与只读节合并减小最终 EXE。
- 使用 Windows 标准 PE 对齐（节对齐 4 KiB、文件对齐 512 B）。16 B 文件对齐会让 Windows 拒绝启动，已记录在 `docs/known_failures.md`。
- 为减少最终文件，使用 `/FIXED /DYNAMICBASE:NO`，移除最终映像 `.reloc` 并关闭 ASLR；这是明确的体积与地址随机化安全性取舍。对象文件链接重定位不受影响。
- 对 `FastVideoPlayer` V1.0.1 源码的验证结果：Clang/LLD 产物 157,696 B，MSVC 基线 159,232 B；无头冒烟测试通过。

## 2026-12-10：优先动态链接 C 运行库

- 使用 `/MD` 让 UCRT 和 VCRuntime 主要通过 DLL 提供；保留标准启动与 `/GS` 栈保护要求的少量 CRT 静态启动/安全检查代码。
- 使用 `/EHs-c-` 禁用语言级 C++ 异常。播放器是 C，没有显式 C++ 异常或 SEH 处理代码。
- 不删除 x64 `.pdata` / `.xdata` 展开信息；这是正常栈展开与操作系统异常分派所需的 ABI 元数据。若移除标准 CRT 启动或展开信息，需要自行实现运行时初始化/平台 ABI，当前不采用。
- 验证产物：32,256 B（原静态 CRT 版 157,696 B）；无头冒烟测试通过。运行需要 `VCRUNTIME140.dll` 和 Windows UCRT；因此不等于仅依赖 Windows 10 inbox DLL。
