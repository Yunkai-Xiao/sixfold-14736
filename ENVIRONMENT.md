# 环境及复现

Windows x64、Direct3D 11，推荐 1280 × 720 或更大。使用 UE 5.9.0（61469031）、Visual Studio 2022 Build Tools，MSVC 14.44.35226，Windows SDK 10.0.26100.0，引擎自带 .NET 10。安装 C++ 工具及 .NET Framework SDK。本机为构建进程设置 UE_SDKS_ROOT，使 UBT 找到 HostWin64/Win64/Windows Kits/NETFXSDK/4.6.2 下的头文件与库。通常由已注册的 SDK 提供，无需修改系统环境。

## 试玩包

解压整个 Sixfold-Win64.zip，在根目录读 PLAYER-TERMS.txt，双击 Windows/Sixfold.exe。需要 VC++ x64 运行库，游戏无签名，不用安装 Unreal 编辑器。请使用可写目录。运行下列命令可在独立用户目录内测试，默认不播放音效。

~~~powershell
powershell.exe -NoProfile -File .\Walk.ps1
powershell.exe -NoProfile -File .\Walk.ps1 -Compact
~~~

检查每次生成的 test-output 下的 Saved/Walk.csv 和 15 张 PNG。脚本检查新目录、进程、所有行及图片数量。Compact 用 1024 × 768，正常画面上下留边。若单独使用源码目录的脚本，指定 -GameFolder 指向解压后的 Windows 文件夹。

## 从完整源码构建

源码解压到短路径。在根目录打开 PowerShell。将示例引擎路径换成本机安装目录。编辑器直接 Play 也可从内置空地图 Entry 启动。入口由各自的 DefaultEngine.ini 设置。

~~~powershell
$UE = 'D:\Epic Games\UE_5.9'
powershell.exe -NoProfile -File .\Build.ps1 -Engine $UE -Part starter -Walk
powershell.exe -NoProfile -File .\Build.ps1 -Engine $UE -Part reference -Walk
powershell.exe -NoProfile -File .\Build.ps1 -Engine $UE -Part reference -Play
~~~

不加选项时仅编译，-Walk 使用离屏渲染并注入按键，-Play 单独打开可操作窗口。起点发送 S、Q、空格，预期发射点 y=89，偏角 -1，收到请求。成品路线见 playtest/Trials.md。两个工程分别在各自 Saved/ 生成截图与记录。初次运行需编译着色器。结束编辑器后可独立打包。

~~~powershell
powershell.exe -NoProfile -File .\Build.ps1 -Engine $UE -Part reference -Package
powershell.exe -NoProfile -File .\Walk.ps1 -GameFolder .\package\Windows
~~~

打包会创建 package，已有目录时主动停止以免覆盖。若只给作答者起始工程，复制 starter/、Build.ps1、brief/、ENVIRONMENT.md 和 RIGHTS.md 即可。

## 数值检查

在 VS 2022 x64 开发者 PowerShell、源码根目录执行。Rules 直接编译引用成品的模拟代码，Prototype 是投标时的独立数值实验，务必保留 assert。

~~~powershell
cl /nologo /std:c++17 /utf-8 /EHsc /W4 /WX /O2 /Fe:Rules.exe tests\Rules.cpp
.\Rules.exe
.\Rules.exe --negative
cl /nologo /std:c++17 /utf-8 /EHsc /W4 /WX /O2 /Fe:Prototype.exe tests\Prototype.cpp
.\Prototype.exe
python tests/verify.py
python tests/verify.py --negative
~~~

负例故意改变预期掩码，返回 2。其他测试预期退出 0。verify.py 用 Python 3.12 标准库，通过相对运动二次方程独立复算接触时刻。可将新的 Walk.csv 路径作为位置参数传入。

## 复录无声演示

给 Walk.ps1 增加 -Film，记录 896 张 1280 × 720 原始实机帧。预留 1 GB 以上空间。运行 python tests/encode.py "本次输出的 Saved 文件夹" new.mp4。需 PyAV、Pillow 和 libx264。视频记录自动输入路线，播放速度为每秒 30 帧，不表示真人体验。
