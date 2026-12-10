# 构建环境

核验日期：2026-12-10

- Windows 10 SDK `10.0.26100.0`（`C:\Program Files (x86)\Windows Kits\10`）。
- Visual Studio 2022 Build Tools，MSVC `14.44.35207`，x64；用于提供 Windows SDK/系统导入库与 vcvars 环境。脚本：`C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat`。
- 默认构建命令：`build\build.bat`。使用 LLVM `clang-cl 23.1.5` 与 LLD `23.1.5`，先调用 `vcvarsall x64` 再调用 `vcvarsall x86`；分别生成 x64 `dist\FastVideoPlayer.exe` 和 x86 `dist\FastVideoPlayer-x86.exe`。两种架构均使用 `/MD` 动态 CRT、`/EHs-c-` 关闭语言级 C++ 异常；对象文件分别放入 `work\x64\` 和 `work\x86\`。
- 体积优化：`-Oz`、`/Gy`、`/Gw`、`/OPT:REF`、`/OPT:ICF`、`.pdata/.fptable/_RDATA` 合并进只读 `.rdata`、禁用 manifest 和最终映像基址重定位。V1.0.1 Clang/LLD 文件为 157,696 B，MSVC 基线为 159,232 B；减少 1,536 B（约 0.96%）。
- PE 取舍：`/FIXED /DYNAMICBASE:NO` 移除了最终映像 `.reloc` 并关闭 ASLR，以减小文件；对象文件照常保留链接重定位。
- 使用系统 Media Foundation、D3D11、DXGI 与 Win32 库。
- 动态 CRT 产物导入 `VCRUNTIME140.dll` 与 UCRT API-set DLL。Windows 10 提供 UCRT；VCRuntime DLL 可能需要 Visual C++ Redistributable。为了标准 CRT 启动与 `/GS`，少量 CRT startup/security 对象仍从静态归档链接进 EXE。
- x64 PE `.pdata` / `.xdata` 栈展开数据仍保留；该数据是 Windows x64 调用约定支持的运行时展开信息，不等同于语言级 C++ 异常。
- 尚未确认 HEVC 解码路径、硬件加速是否启用或功耗表现；这些需要在目标设备上播放样片验证。
