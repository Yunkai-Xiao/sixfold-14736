# 一发开六瓣 · 来源与授权范围

本单项目原创部分由 Playcheck 使用开发 Agent 制作。在项目提供方有权授权的范围内，委托方可非独占地复制、修改、改写、加工这些原创材料，制作衍生任务，用于约定的 AI 模型训练、测试及评测。该许可不覆盖第三方引擎、运行库、字体、编译器或工具。训练数据请只取原创内容。运行程序、含引擎界面的截图及演示片用于复验。

|路径|来源|
|---|---|
|brief、playtest、README、ENVIRONMENT|根据本题原创的规则、题面、复验和评分方案|
|starter/BudLab、reference/Sixfold|本单独立编写的弹道、判定、关卡、控制及界面。基础 Unreal 画布、项目框架、按键注入与构建脚本沿用项目提供方自有的通用实现。仅使用引擎空地图 Entry 和模块接口|
|art/grow.cjs 和两份 Content/Print|从本单矢量绘图代码和种子 14736 生成。Garden 为花房与框架，Bug、Bee 为甲虫与蜜蜂，Cannon 为发射器，Pod 为种荚，Dart 为花刺，Halo、Spark、Rosette、Petal 为命中圈、微光、花饰与粒子。没有外部图像或素材包|
|Controls.h 中的 Fx|本题程序生成的短促交互声，使用衰减、滑频和噪声，无录音及背景曲|
|tests、Walk.ps1、Build.ps1、evidence 中的状态数据|本单投标原型、规则测试和输入序列，独立方程检查。打包和录制脚本改编自自有工具，未使用客户私有账号或生产数据|

两套工程已经含所需贴图。在副本中运行 node art/grow.cjs 可重建贴图，开发时使用 Node.js 24.22.3 与 sharp 0.35.5。生成脚本覆写两边的 Print 目录同名文件。Node、sharp、libvips、Python、PyAV、Pillow、编解码器和 Microsoft 构建工具均不随源码交付，也不属于训练授权内容。

## 运行依赖

- 使用者另行取得 [Unreal Engine](https://www.unrealengine.com/eula/unreal) 5.9.0。源码包不带引擎源代码、安装文件、商城资产或编辑器。Windows 版本包含引擎的运行组件，仅供运行和测试本游戏。
- 字体使用引擎内的 Droid Sans Fallback，Digitized data copyright Google Corporation © 2006，见 [Apache License 2.0](https://www.apache.org/licenses/LICENSE-2.0)。源码没有附带字体文件。
- Windows 试玩包保留 Windows/NOTICES.txt、PLAYER-TERMS.txt、Runtime.txt、ThirdPartyNotices，包括 AOSP、FreeType、libogg、libvorbis、oneTBB、MsQuic、ONNX Runtime、DirectML、DirectX 12 Agility SDK 和 NVIDIA Aftermath 相关声明。DbgHelp 与 XAudio2 作为随引擎部署的微软运行依赖使用。
- Sixfold uses Unreal® Engine. Unreal® is a trademark or registered trademark of Epic Games, Inc. in the United States of America and elsewhere. Unreal® Engine, Copyright 1998 – 2026, Epic Games, Inc. All rights reserved.

