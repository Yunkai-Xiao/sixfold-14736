# 一发开六瓣 · Sixfold

花房里有四只红甲虫和一只金蜂。发射一颗旋转的种荚，再按一次让它炸开成六根花刺。只有在同一发里击中四虫且不碰到金蜂，下一扇门才会打开。

[观看 30 秒无声实机回放](evidence/Sixfold.mp4) · [开发题面](brief/Problem.md) · [环境和命令](ENVIRONMENT.md) · [复验结果](evidence/Report.md) · [试玩评分](playtest/Trials.md) · [来源与许可](RIGHTS.md)

![第一间花房的分裂时刻](evidence/window/Splitting.png)

## 直接玩

完整解压独立的 Sixfold-Win64.zip，阅读随包的 PLAYER-TERMS.txt，运行 Windows/Sixfold.exe。准备时按空格发射，种荚到达标记会停住，再按空格分裂。看到“误伤”时按 V 回看，注意蜂旁边经过的那一刺。按 V 返回，再按 R 重试。三间花房分别考查保护友方、调整分裂时机和移动发射线。

|操作|按键|
|---|---|
|移动发射器|W A S D|
|瞄准、恢复水平|按住鼠标右键或上下键，C 复位|
|调整偏角、定位步|Q / E、左右键|
|发射、分裂、确认|空格、回车或在场地上点左键|
|定位与自由切换|准备时 Tab|
|回看最近一发、切速|V、F|
|失败后重试、静音、暂停|R、M、H 或 Esc|
|退出|先 Esc，再 X|

## 开发和验收

- [BudLab 起始工程](starter/BudLab/BudLab.uproject) 和 [Sixfold 参考工程](reference/Sixfold/Sixfold.uproject) 都能独立构建。起点保留路径、角色图形、输入和开火请求，作答者自行实现分裂、伤害与三室结算。
- 参考规则在 [Bloom.h](reference/Sixfold/Source/Sixfold/Bloom.h)，每帧输入见 [Controls.h](reference/Sixfold/Source/Sixfold/Controls.h)，按键回放见 [Walk.h](reference/Sixfold/Source/Sixfold/Walk.h)。
- 完整试玩包可直接运行 Walk.ps1。源码中的 tests/Rules.cpp 测试同一份游戏规则，tests/verify.py 对状态记录作独立复算。运行步骤和预期返回值见 [环境和命令](ENVIRONMENT.md)。交给解题者的文件范围见该文档，参考答案不必交给解题者。


## v1.0.0 下载与验收

[Windows 试玩包](https://github.com/Yunkai-Xiao/sixfold-14736/releases/download/v1.0.0/Sixfold-Win64.zip) · [独立源码快照](https://github.com/Yunkai-Xiao/sixfold-14736/releases/download/v1.0.0/Sixfold-Source.zip) · [SHA256](SHA256SUMS.txt)

默认分支含两套完整工程、测试和实机证据。源码快照与此处的工程一致，仓库首页另附下载说明和摘要。用 Get-FileHash 核对下载包。解压 Windows 包后，从包根目录运行 powershell.exe -NoProfile -File .\Walk.ps1，再加 -Compact 复测。Windows x64、D3D11、UE 5.9.0，实测两次各通过 15 个状态检查，终局 1650 分。脚本为自动输入，不代表真人评价。

|原始要求|可检查的达标条件|
|---|---|
|G1 操控、G2 二次开火|第三室在 y=92 发射后移动不改弹道。定位等待，手动超时失败，重新引爆成功。|
|G3 花刺、G4 三室|首室第 30 步偏角 −1 得 31（误伤），0 档得 15（安全）。第三室原线仅命中两只，换线四中。|
|G5 反馈、G6 复验|回看不改分，能重试、过关、重开。两工程独立启动，成品输出 PASS,Sixfold。|

逐项证据见 [复验记录](evidence/Report.md) 和 [评分表](playtest/Trials.md)。建议至少 85 分且满足必过项。Playcheck 原创题面、项目逻辑、自绘素材及测试允许委托方按约定用于 AI 训练、评测和改写加工。引擎、字体与第三方运行组件不在此授权内，运行包和实机影像只供复验，详见 [来源清单](RIGHTS.md)。
