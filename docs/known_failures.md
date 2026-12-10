# 已知失败与尝试记录

## 2026-12-10：快速全屏切换后 Media Engine 视频画面冻结且窗口无响应

- 现场：用户报告视频停在开始画面，音频继续一段时间后停止，Windows 将窗口标为“未响应”。现场进程为 `dist\FastVideoPlayer-x86-msvcrt.exe`，与 V1.1 目录 x86 文件 SHA-256 一致；未结束或操作该进程。
- 只读线程检查：窗口线程处于 Wait/Unknown、累计 CPU 约 0.33 秒；另一条高 CPU 线程的 Win32 起始地址落在系统 `msmpeg2vdec.dll`。Wait Chain Traversal 未报告循环依赖。没有线程栈，因此这只能说明窗口线程停在等待、媒体解码路径活跃，不能据此确认唯一根因。
- 源码路径：`WM_SIZE`、全屏后的刷新定时器及 `MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA` 都可能在窗口线程同步调用 `IMFMediaEngineEx::UpdateVideoStream` 并取得交换链。微软的 DirectComposition 示例将 Media Engine 初始化/更新排入 MF 工作队列，并说明这样可避免锁反转。
- 修正：V1.1.1 将 windowless swapchain 初始化和 `UpdateVideoStream` 移至 MF 工作队列；窗口线程收到完成消息后才更新 DirectComposition 内容。期间的新尺寸会合并处理，旧请求结果会被丢弃。
- 验证：x64 播放/全屏切换和 x86 选择文件的隐藏冒烟测试通过。真实桌面快速切换仍需用户验证；无头测试不能证明目标机器上的显卡驱动/媒体解码器组合不再挂起。

## 2026-12-10：快速全屏/窗口切换偶发无响应

- 现象：用户报告快速切换全屏和窗口时仍会偶发卡死；当前可见界面未复现，因此根因尚未由实机复现确认。
- 排查：旧路径会对每个 `F`/回车 `keydown` 同步修改窗口样式和尺寸；同时 DirectComposition 表面刷新定时器每次 `WM_SIZE` 都被取消并重新计时，快速连按可能持续推迟交换链刷新。
- 修正：合并 80 ms 内的全屏目标请求并忽略按键自动重复；刷新定时器保持首次到期时间，若仍有待处理切换则再延后刷新。
- 验证：x64 无头快速切换压力冒烟连续 3 次通过；x86 选中文件冒烟通过；构建和 `git diff --check` 通过。未做可见屏幕验证，用户反馈仍是最终确认依据。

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
