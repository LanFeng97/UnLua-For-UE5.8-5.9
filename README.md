![LOGO](./Docs/Images/UnLua.png)

[![license](https://img.shields.io/badge/license-MIT-blue)](https://github.com/Tencent/UnLua/blob/master/LICENSE.TXT)
[![release](https://img.shields.io/github/v/release/LanFeng97/UnLua-For-UE5.8-5.9)](https://github.com/LanFeng97/UnLua-For-UE5.8-5.9/releases/latest)
[![PRs Welcome](https://img.shields.io/badge/PRs-welcome-brightgreen.svg)](https://github.com/Tencent/UnLua/pulls)

## [插件下载 · v1.1.0](https://github.com/LanFeng97/UnLua-For-UE5.8-5.9/releases/tag/UE5.8-5.9_v1.1.0)

**按项目的引擎版本只选一个 ZIP。** 两个源码包均含 UnLua、LuaProtobuf、LuaRapidjson 和 LuaSocket。

| 项目版本 | 插件源码包 | 示例工程分支 |
| --- | --- | --- |
| **UE 5.8.x** | [UE5.8-UnLua-Plugins-v1.1.0-Source.zip](https://github.com/LanFeng97/UnLua-For-UE5.8-5.9/releases/download/UE5.8-5.9_v1.1.0/UE5.8-UnLua-Plugins-v1.1.0-Source.zip) | [`UE5.8`](https://github.com/LanFeng97/UnLua-For-UE5.8-5.9/tree/UE5.8) |
| **UE 5.9.x** | [UE5.9-UnLua-Plugins-v1.1.0-Source.zip](https://github.com/LanFeng97/UnLua-For-UE5.8-5.9/releases/download/UE5.8-5.9_v1.1.0/UE5.9-UnLua-Plugins-v1.1.0-Source.zip) | [`UE5.9`](https://github.com/LanFeng97/UnLua-For-UE5.8-5.9/tree/UE5.9) |

把压缩包内 `Plugins` 下的文件夹复制到项目的 `Plugins` 目录，再用对应版本的 UE 编译 Development Editor。具体步骤见包内的安装说明。

GitHub 自动生成的 `Source code (zip)` 和 `Source code (tar.gz)` 是发布时的 `master` 仓库快照（UE 5.9）。只安装插件请使用上表链接。

# Fork
本仓库fork from Tencent/UnLua(https://github.com/Tencent/UnLua/pulls)      
于2026年9月3日对源仓库master分支fork并完成UE5.8适配，于2026年11月13日继续完成UE5.9适配。

源插件基于UnLua 2.3.6。将其直接用于较新引擎时会出现UBT、UHT或C++编译错误，导致Development Editor无法构建或启动。

特别备注：本项目由Deepseek flash参与生成修改，使用暂未发现问题。

## UE5.8适配

Build.bat KB5p8Editor Win64 Development验证通过。

主要修改：
- 把 Lua 内部类型 TString 重命名为LuaTString，避免与 UE5.8 Core 新增的 TString 模板别名冲突；仅为内部改名，不影响数据结构布局与 ABI。
- ThirdParty/Lua/Lua.Build.cs：VisualStudio2019 分支改为仅在 UE5.4 之前编译(该枚举已在 5.4 移除)；并将废弃告警属性替换为 UE5.5/5.6 新 API，消除 CS0618。
- UnLua UBT 插件 (.cs / .ubtplugin.csproj)：TargetFramework 由写死的 net6.0改为跟随引擎当前 .NET 版本(UE5.8 为 net10)，移除 .NET10 下报错的Microsoft.CSharp 包引用；UHT 导出器改用 UE5.5+ 的 Session.Modules /UhtModule API，解决 DLL 缺失导致构建失败的问题。
- UnLua C++ 源码（9 个文件）：
* UnLuaSettings.h：MetaClass 改为完整路径 /Script/CoreUObject.Object，适配 UE5.8 更严格的 UHT 校验；
* UnLuaTemplate.h：补回 UE5.7+ 已移除的 TChooseClass / TIsTriviallyDestructible；
* LuaEnv.cpp：使用 5.6+ 的 EInternalObjectFlags_AsyncLoading；
* LuaFunction.cpp：UMetaData 在 5.8 已废弃，改调 FMetaData::CopyMetadata；
* LuaOverridesClass.cpp：适配 5.7+ 的 UField::Next 变为 TObjectPtr<UField>；
* PropertyRegistry.cpp：改用 UE5.8 新的基于名称的属性构造 API；
* UnLuaBase.cpp / UnLuaConsoleCommands.cpp：适配 UE5.8 新增的编译期格式串校验；
* FunctionDesc.cpp：ProcessMulticastDelegate 已废弃，改调 ProcessDelegate。
- UnLuaExtensions（3 个 Build.cs）：更新为 UE5.5/5.6+ 的告警设置 API；LuaProtobuf / LuaRapidjson 改用 NoPCHs（避免共享 PCH 引入的告警/类型冲突，LuaRapidjson 同时关闭 shadow 告警以规避 C4459）。

## UE5.9适配

在UE5.8适配代码基础上补充以下修改：

- UnLuaDefaultParamCollectorUbtPlugin：转义UE5.9元数据中的换行、引号和反斜杠，避免包含多行注释的字符串默认值生成非法C++代码。
- LuaLib_Object.cpp：为FSoftObjectPtr::LoadSynchronous增加无参包装，适配UE5.9新增的LoadFlags参数，同时保持Lua侧原有调用方式。
- UnLuaDebugBase.cpp：将Lua整数和UInt64输出格式改为对应的64位格式串，适配UE5.9更严格的编译期格式串校验。

验证结果：
- Advancedsession5p9Editor Win64 Development构建通过。
- UnLua自动化烟雾测试`Advancedsession5p9.UnLua.UE59Smoke`通过，覆盖Lua环境、UObject加载、RapidJSON、Protobuf、LuaSocket和软对象加载。


## TPSProject 运行验证

本分支的示例工程关联 UE 5.9。修改后的代码在 Win64 Development 下验证，使用对应分支的源码即可复测。

在仓库根目录打开 PowerShell，把 `$UE` 改为本机引擎安装目录。

~~~powershell
$UE = 'D:\Epic Games\UE_5.9'
$Project = (Resolve-Path .\TPSProject.uproject).Path
& "$UE\Engine\Build\BatchFiles\Build.bat" TPSProjectEditor Win64 Development "-Project=$Project" -WaitMutex
if ($LASTEXITCODE) { throw "TPSProjectEditor build failed" }
& "$UE\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" $Project -unattended -nullrhi -nosound '-ExecCmds=Automation RunTests UnLua.; Quit' '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$PWD\Saved\UnLuaReport"
~~~

检查 `Saved/UnLuaReport/index.json` 中的 `failed` 和 `notRun`，二者应为 0。`UnLua.TPSProject` 组覆盖 Lua 扩展、软对象加载和跨 GC 持有及释放对象。`UnLua.API.Binding` 组验证 Lua 生成的蓝图 Actor 能收到 `ReceiveTick` 和销毁回调。

# 概述
**UnLua**是适用于UE的一个高度优化的**Lua脚本解决方案**。它遵循UE的编程模式，功能丰富且易于学习，UE程序员可以零学习成本使用。

# 在UE中使用Lua
* 直接访问所有的UCLASS, UPROPERTY, UFUNCTION, USTRUCT, UENUM，无须胶水代码。
* 替换蓝图中定义的实现 ( Event / Function )。
* 处理各类事件通知 ( Replication / Animation / Input )。

更详细的功能介绍请查看[功能清单](Docs/CN/Features.md)。

# 优化特性
* UFUNCTION调用，包括持久化参数缓存、优化的参数传递、优化的非常量引用和返回值处理。
* 访问容器类（TArray, TSet, TMap），内存布局与引擎一致，Lua Table和容器之间不需要转换。
* 高效的结构体创建、访问、GC。
* 支持自定义静态导出类、成员变量、成员函数、全局函数、枚举。

# 平台支持
* 运行平台：Windows / Android / iOS / Linux / OSX
* 引擎版本：Unreal Engine 4.17.x - Unreal Engine 5.x

**注意**: 4.17.x 和 4.18.x 版本需要对 Build.cs 做一些修改。

# 快速开始
## 安装
  1. 复制 `Plugins` 目录到你的UE工程根目录。
  2. 重新启动你的UE工程

## 开始UnLua之旅
**注意**: 如果你是一位UE萌新，推荐使用更详细的[图文版教学](Docs/CN/Quickstart_For_UE_Newbie.md)继续以下步骤。
  1. 新建蓝图后打开，在UnLua工具栏中选择 `绑定`（可同时按住`Alt`键自动生成第2步的路径）
  2. 在接口的 `GetModule` 函数中填入Lua文件路径，如 `GameModes.BP_MyGameMode`
  3. 选择UnLua工具栏中的 `创建Lua模版文件`
  4. 打开 `Content/Script/GameModes/BP_MyGameMode.lua` 编写你的代码

# 更多示例
  * [01_HelloWorld](Content/Script/Tutorials/01_HelloWorld.lua) 快速开始的例子
  * [02_OverrideBlueprintEvents](Content/Script/Tutorials/02_OverrideBlueprintEvents.lua) 覆盖蓝图事件（Overridden Functions）
  * [03_BindInputs](Content/Script/Tutorials/03_BindInputs.lua) 输入事件绑定
  * [04_DynamicBinding](Content/Script/Tutorials/04_DynamicBinding.lua) 动态绑定
  * [05_BindDelegates](Content/Script/Tutorials/05_BindDelegates.lua) 委托的绑定、解绑、触发
  * [06_NativeContainers](Content/Script/Tutorials/06_NativeContainers.lua) 引擎层原生容器访问
  * [07_CallLatentFunction](Content/Script/Tutorials/07_CallLatentFunction.lua) 在协程中调用 `Latent` 函数
  * [08_CppCallLua](Content/Script/Tutorials/08_CppCallLua.lua) 从C++调用Lua
  * [09_StaticExport](Content/Script/Tutorials/09_StaticExport.lua) 静态导出自定义类型到Lua使用
  * [10_Replications](Content/Script/Tutorials/10_Replications.lua) 覆盖网络复制事件
  * [11_ReleaseUMG](Content/Script/Tutorials/11_ReleaseUMG.lua) 释放UMG相关对象
  * [12_CustomLoader](Content/Script/Tutorials/12_CustomLoader.lua) 自定义加载器
  * [13_AnimNotify](Content/Script/Tutorials/AN_FootStep.lua) 动画通知

# 最佳实践示例

[Lyra with UnLua](https://github.com/xuyanghuang-tencent/LyraWithUnLua) 基于UE官方 **Lyra初学者游戏包** 的完整示例项目，目前正在施工中

# 文档

常用文档：[设置选项](Docs/CN/Settings.md) | [调试](Docs/CN/Debugging.md) | [智能提示](Docs/CN/IntelliSense.md) | [控制台命令](Docs/CN/ConsoleCommand.md) | [FAQ](Docs/CN/FAQ.md)

详细介绍：
* [编程指南](Docs/CN/UnLua_Programming_Guide.md)：介绍 UnLua 的主要功能和编程模式
* [插件与模块](Docs/CN/Plugins_And_Modules.md)：介绍 Plugins 目录下的插件列表以及它们所包含的模块
* [功能清单](Docs/CN/Features.md)：更详细的功能列表
* [实现原理](Docs/CN/How_To_Implement_Overriding.md)：介绍 UnLua 的两种覆盖机制
* [API](Docs/CN/API.md)：更详细的 UnLua API 说明

# 技术支持
- 官方交流QQ群：936285107
- 推荐VSCode插件：[Lua Booster](https://marketplace.visualstudio.com/items?itemName=operali.lua-booster)
