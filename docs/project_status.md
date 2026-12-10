# 项目状态

版本：V1.1

日期：2026-12-10

## 当前版本

FastVideoPlayer V1.1 是基于纯 C、Win32、Media Foundation `IMFMediaEngine` 和 D3D11/DXGI/DirectComposition 的 MP4 播放器。支持工作目录媒体清单、自动联播、随机播放、试播模式、快捷键控制、删除视频、窗口/全屏切换、无底色透明媒体信息叠层，以及窗口模式右侧隐藏列表和随视频比例调整的完整画面显示。

## 构建与验证

- 构建命令：`build\build.bat`；V1.1 正式输出：`dist\V1.1\FastVideoPlayer.exe`（x64）和 `dist\V1.1\FastVideoPlayer-x86-msvcrt.exe`（x86）。
- 工具链：Visual Studio 2022 Build Tools x64，MSVC 14.44.35207，Windows SDK 10.0.26100.0。
- 无头测试：`.\tools\smoke_test.ps1 -Executable .\dist\V1.1\FastVideoPlayer.exe`。
- V1.0.0 使用 `4test` 样片验证了隐藏启动、媒体元数据/交换链更新、静音播放时切换视频和窗口/全屏往返；测试退出码为 0。
- V1.0.1 使用 `4test` 样片完成更新后的无头冒烟测试，包含快速全屏/窗口往返、视频切换和窗口画面比例调整。
- V1.1 更新了 x86 运行库组合、选中文件路径测试和快速全屏切换请求合并；构建及多次无头回归通过。
- 实际屏幕上的启动直入全屏、透明信息叠层和全屏尺寸由用户确认。

## 未验证事项

HEVC 硬件解码、不同设备的功耗、长期连续播放稳定性和多种异常编码的恢复能力尚未验证。功耗结论需以目标设备上的实际测量为准。

## 2026-12-10 窗口布局修正

- 窗口模式播放列表上移，缩小标题栏下方的空隙。
- 底部播放状态改为两行显示，视频文件名单独占一行，增高状态区避免文字被裁切。
- 验证：`build\build.bat` 成功；`tools\smoke_test.ps1` 无头冒烟测试通过；`git diff --check` 通过。未进行可见界面复核。
- 代码提交：`702d746`。

## 2026-12-10 黑色列表主题

- 播放列表和底部状态栏使用黑色背景、浅色文字，移除列表默认灰色凹边。
- 验证：`build\build.bat` 成功；`tools\smoke_test.ps1` 无头冒烟测试通过；`git diff --check` 通过。未进行可见界面复核。

## 2026-12-10 全屏切换与窗口外观

- 全屏切换期间延迟并合并 DirectComposition 视频表面刷新，避免 `WM_SIZE` 与切换逻辑重复同步刷新 UI 线程。
- 增加暗色标题栏、浅色标题文字和可见的浮雕边框；全屏时移除窗口边缘样式，退出全屏后恢复。
- 无头冒烟测试连续切换全屏/窗口并等待合并刷新；正式构建、冒烟测试和 `git diff --check` 均通过。未进行可见界面复核。

## 2026-12-10 窗口播放列表与画面填充

- 窗口模式播放列表移到右侧，默认隐藏；`L` 切换显示，`Ctrl+L` 打开文件选择框。
- 视频区域随侧栏显隐变化；使用完整视频源，并根据视频宽高比调整窗口和手动缩放比例，避免画面裁切或黑边。
- 正式构建、无头冒烟测试和 `git diff --check` 均通过；未进行可见界面复核。

## 2026-12-10 Clang/LLD 最小体积构建

- `build\build.bat` 改用 LLVM Clang 23.1.5 与 LLD 23.1.5，使用 `-Oz`、函数/数据节裁剪与合并。
- `dist\FastVideoPlayer.exe` 为 157,696 B，比 MSVC 基线减少 1,536 B（约 0.96%）；无头冒烟测试通过。
- PE 检查确认 x64 GUI、标准 4 KiB 节/512 B 文件对齐、无最终映像重定位目录；为缩小体积关闭 ASLR/基址重定位。
- 正式构建、`tools\smoke_test.ps1` 和 `git diff --check` 均通过；不采用会被 Windows 拒绝启动的 16 B PE 文件对齐方案。
- 本地提交：`07e5f59`（尚未推送）。

## 2026-12-10 动态 C 运行库与异常设置

- 默认构建切换到 `/MD` 动态 C 运行库，添加 `/EHs-c-` 禁用语言级 C++ 异常；播放器源文件是 C，没有显式 C++ 异常或 SEH 处理器。
- 正式产物从 157,696 B 降到 32,256 B。导入 `VCRUNTIME140.dll` 和 UCRT API-set DLL；Windows 10 自带 UCRT，但不保证自带 `VCRUNTIME140.dll`。
- map 检查仍有少量 CRT 启动/安全检查成员来自 `msvcrt.lib`。这是保留标准 CRT 初始化与 `/GS` 栈保护所需的静态部分，并非整套 C 运行库静态链接。
- x64 PE 异常目录仍存在（包含 `.pdata` / `.xdata` 栈展开信息）；`/EHs-c-` 不会、也不应删除 Windows x64 ABI 所需的展开元数据。CRT 启动仍导入 VCRuntime 异常辅助函数，因此不能声称所有异常处理代码均已删除。
- 正式构建与隐藏无头冒烟测试通过；未打开可见窗口。`git diff --check` 通过。

## 2026-12-10 增加 x86 交付件

- `build\build.bat` 现在依次构建 x64 与 x86；交付名分别为 `dist\FastVideoPlayer.exe` 和 `dist\FastVideoPlayer-x86.exe`，对象文件分开放在 `work\x64\`、`work\x86\`。
- 当前产物大小：x64 32,256 B；x86 27,136 B。PE 检查确认机器类型分别为 AMD64 与 I386。
- 两个版本均通过隐藏无头冒烟测试；`git diff --check` 通过。未打开可见窗口。

## 2026-12-10 x86 CRT 启动组合修正

- x86 原型改用 LLVM GNU ABI、自定义入口和系统 `msvcrt.dll`，不再跳过 MSVC/UCRT 初始化后调用 UCRT 函数；x64 构建保持原样。
- x86 产物另存为 `dist\FastVideoPlayer-x86-msvcrt.exe`，暂不覆盖原 `FastVideoPlayer-x86.exe`。
- 增加 `--smoke-select` 无头路径，覆盖选择文件后的目录重扫、列表路径匹配及启动播放；无 MP4 时冒烟测试现返回失败码，避免空列表假通过。
- 验证：`build\build.bat` 成功；x86 `--smoke-test`、`--smoke-test --smoke-select` 与 x64 普通冒烟均通过；空目录返回 41。PE 确认为 I386，依赖系统 DLL 与 `msvcrt.dll`，无 UCRT/VCRUNTIME。未打开可见窗口。

## 2026-12-10 V1.1 快速全屏切换响应修正

- F/回车切换使用 80 ms 请求合并，避免按键自动重复或快速连按触发一串同步窗口样式/位置变更；忽略按住按键生成的重复 `keydown`。
- DirectComposition 刷新只安排一个固定的待处理定时器；若仍有全屏请求排队，则顺延表面更新，避免连续 `WM_SIZE` 一直重置刷新时限或在切换中重复更新视频交换链。
- 无头冒烟在一个测试场景中连续发出 17 次与 15 次切换请求，验证最终进入全屏并返回窗口。构建成功，V1.0.1 目录内 x64 压力冒烟连续 3 次通过，x86 选中文件路径冒烟通过；`git diff --check` 通过。未打开可见窗口，真实屏幕上的卡死是否完全消除仍待用户确认。
