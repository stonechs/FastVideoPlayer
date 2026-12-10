# 项目状态

日期：2026-12-10

## 当前状态

建立纯 C、Win32 + Media Foundation `IMFMediaEngine` 播放器原型，包含工作目录清单、空目录启动时弹出 L 文件选择、R 随机模式、空格下一段、Tab 媒体信息面板、自动切换、5/10/20/30 秒试播与正常连续播放模式、音量/跳转、全屏切换、Esc 退出和删除快捷键。

## 验证

- Visual Studio 2022 Build Tools x64 编译成功；修正 DirectComposition 偏移方法的 vtable 槽位后，播放器以 `4test` 为工作目录启动并保持运行超过 4 秒。
- 空目录启动会弹出文件选择框；取消后按 Tab 可显示“当前没有正在播放的视频”。
- Tab 信息采用 DirectComposition 视觉叠层，绘制在视频视觉上方；不创建单独顶层窗口。
- 用户反馈普通 HWND 子控件仍被视频盖住。已将视频与信息面板改为同一 DirectComposition 视觉树；Media Engine 无窗口交换链在元数据就绪后关联到视频视觉。
- 构建、`git diff --check` 通过。无头探针确认 DirectComposition 合成表面可通过 GDI 绘制，修正后的视觉偏移调用返回成功。
- 用户反馈启动即退出；WER 记录故障模块为 `dcomp.dll`。`SetOffsetX/Y` 改为槽位 3/5 后，Windows 错误记录捕获 `dcomp.dll` 访问冲突；已回退到此前可启动方案的槽位 4/6。之后隐藏冒烟测试成功初始化并完成视频表面更新和全屏往返。
- `4test` 样片元数据已读到 H.264/AVC、1280×720、614 kbps、AAC 129 kbps。
- HEVC 硬件解码及功耗尚未验证。
- 2026-12-10：针对 Tab 信息层间歇显示黑框，将 DirectComposition `BeginDraw` 返回的表面偏移应用到绘制坐标；用户确认反复切换信息层正常。
- 2026-12-10：Tab 信息层改用预乘 Alpha 的 DirectComposition 表面和 Direct2D/DirectWrite 绘制，背景透明、白字带轻微黑色阴影；用户确认透明叠层视觉正常。
- 2026-12-10：修复窗口/全屏切换后视频交换链尺寸偶尔停留在切换中间态的问题：最终子窗口布局完成后再次调用 `UpdateDCompVideoSurface`。无头冒烟测试已验证窗口/全屏往返时刷新成功；真实屏幕上的灰边消失情况待用户确认。
- 2026-12-10：新增 `--smoke-test` 隐藏冒烟入口和 `tools\smoke_test.ps1`。使用 `4test` 样片验证初始化、元数据/交换链更新、静音播放时切到另一个视频、窗口/全屏往返，退出码 0；没有显示或操作播放器窗口。之后每次构建后运行 `tools\smoke_test.ps1 -Executable <exe路径>`。
- 2026-12-10：视频切换前暂停旧源、从 DirectComposition 视觉树摘除旧视频表面并提交，再释放旧表面引用后调用 `SetSource`。使用上述静音播放中切换到另一个样片的冒烟路径通过；卡死根因尚未由用户复测确认。

## 下一步

在带有常见 H.264/AAC 和 HEVC MP4 的设备上验证实际播放、快捷键、删除、自动切换和硬件解码状态。
