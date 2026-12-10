# 发布记录

## V1.0.0

首个正式版本，基于纯 C、Win32、Media Foundation `IMFMediaEngine`、D3D11/DXGI 和 DirectComposition。

- 启动时直接全屏播放工作目录中的 MP4；空目录可通过文件选择框载入视频目录。
- 自动联播、顺序/随机切换、5/10/20/30 秒试播、静音/音量和时间跳转快捷键。
- DirectComposition 窗口化视频交换链，窗口/全屏切换后刷新视频表面。
- Tab 显示透明媒体信息叠层，包含文件名、编码、码率和尺寸。
- 切换视频前分离并释放旧的 DirectComposition 视频表面。
- 隐藏 `--smoke-test` 模式用于构建后的无界面冒烟测试。

验证：Visual Studio 2022 Build Tools x64 构建成功；使用本机 `4test` MP4 样片完成隐藏启动、媒体元数据/交换链更新、静音播放中切换到下一条视频，以及窗口/全屏往返冒烟测试。实际 HEVC 硬件解码及跨设备功耗仍未验证。
