# 项目状态

版本：V1.0.0

日期：2026-12-10

## 当前版本

FastVideoPlayer V1.0.0 是基于纯 C、Win32、Media Foundation `IMFMediaEngine` 和 D3D11/DXGI/DirectComposition 的 MP4 播放器。支持工作目录媒体清单、自动联播、随机播放、试播模式、快捷键控制、删除视频、窗口/全屏切换、无底色透明媒体信息叠层。

## 构建与验证

- 构建命令：`build\build.bat`；输出：`dist\FastVideoPlayer.exe`。
- 工具链：Visual Studio 2022 Build Tools x64，MSVC 14.44.35207，Windows SDK 10.0.26100.0。
- 无头测试：`.\tools\smoke_test.ps1 -Executable .\dist\FastVideoPlayer.exe`。
- V1.0.0 使用 `4test` 样片验证了隐藏启动、媒体元数据/交换链更新、静音播放时切换视频和窗口/全屏往返；测试退出码为 0。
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
