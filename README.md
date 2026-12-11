# FastVideoPlayer V1.1.6

FastVideoPlayer 是一个使用纯 C 和 Win32 API 编写的轻量 MP4 播放器。播放和视频输出采用 Windows Media Foundation `IMFMediaEngine`、D3D11、DXGI 与 DirectComposition 系统组件。x64 版本动态链接 UCRT/VCRUNTIME，目标机可能需要安装 Microsoft Visual C++ Runtime；x86 版本使用系统 `msvcrt.dll`。

## 构建

在 Windows 命令行运行：

```bat
build\build.bat
```

构建脚本读取 `VERSION`，生成 x64 `dist\V1.1.6\FastVideoPlayer.exe` 和 x86 `dist\V1.1.6\FastVideoPlayer-x86-msvcrt.exe`；中间文件放在 `work\x64\` 和 `work\x86-msvcrt\`。x64 使用 LLVM Clang/LLD 与 `/MD`，x86 使用 LLVM Clang GNU 目标和 GNU ld，并链接系统 `msvcrt.dll`。`/EHs-c-` 关闭 x64 语言级 C++ 异常；x64 系统栈展开元数据仍保留。

构建后可运行隐藏冒烟测试，不会显示播放器窗口：

```powershell
.\tools\smoke_test.ps1 -Executable .\dist\V1.1.6\FastVideoPlayer.exe
```

如果项目目录下存在 `4test\` MP4 样片，冒烟测试会静音播放并切换样片，再检查窗口/全屏布局；否则检查媒体与图形组件初始化。

## 使用

从含有 MP4 文件的工作目录启动 `dist\FastVideoPlayer.exe`，播放器会直接全屏播放该目录中的 MP4。扫描不递归子目录。若目录没有 MP4，播放器会打开文件选择框；选中文件后开始播放并载入其所在目录的 MP4 清单。

| 按键 | 操作 |
|---|---|
| F 或 Enter | 全屏 / 窗口切换 |
| Esc | 退出播放器 |
| L | 窗口模式显示 / 隐藏右侧播放列表 |
| Ctrl+L | 选择 MP4 并载入该目录清单 |
| R | 开启 / 关闭随机播放 |
| Ctrl+R | 视频顺时针旋转 90° |
| 空格 | 播放下一个视频 |
| Tab | 显示 / 隐藏文件名、音视频编码、码率和尺寸 |
| 9 / 1 / 2 / 3 | 5 / 10 / 20 / 30 秒试播 |
| 0 | 恢复正常连续播放 |
| 上 / 下 | 音量加 / 减 2.5% |
| 左 / 右 | 前 / 后跳 10 秒 |
| `[` / `]` | 上一个 / 下一个视频 |
| Shift+Delete | 删除列表选中视频；没有选择时删除当前视频 |

播放器默认静音并正常连续播放。按上方向键从静音开始逐步增加音量，每次 2.5%；试播模式应用于当前及后续视频。窗口模式下播放列表默认隐藏，按 L 显示；双击清单项可立即播放。切换视频时会保留当前画面，等新视频首帧就绪后再更新画面。窗口比例会跟随视频画面，显示完整画面而不裁切。

## 兼容性

可播放格式取决于 Windows 上安装的媒体解码器和设备能力。HEVC 硬件解码状态、不同设备上的功耗，以及长时间播放稳定性尚未在多种目标设备上验证。当前版本没有字幕、进度拖动、安装程序或自动错误恢复。

详细变更见 [发布说明](docs/CHANGELOG.md)。
