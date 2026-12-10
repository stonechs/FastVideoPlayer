# 构建环境

核验日期：2026-12-10

- Windows 10 SDK `10.0.26100.0`（`C:\Program Files (x86)\Windows Kits\10`）。
- Visual Studio 2022 Build Tools，MSVC `14.44.35207`，x64；vcvars 脚本：`C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat`。
- 构建命令：`build\build.bat`。V1.0.1 构建输出为 `dist\FastVideoPlayer.exe`；对象文件放入 `work\`。
- 编译器选项：C 模式 `/TC`、UTF-8 源码 `/utf-8`、优化 `/O2`；使用系统 Media Foundation、D3D11、DXGI 与 Win32 库。
- 尚未确认 HEVC 解码路径、硬件加速是否启用或功耗表现；这些需要在目标设备上播放样片验证。
