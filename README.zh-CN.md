# WorkshopDL++

[English](README.md) | **简体中文**

最好用的 Steam 创意工坊下载器。

**下载：**[最新版本](https://github.com/noitavo/workshopdl/releases/latest)（Windows 10/11 64 位）

- 包含你对老版（Clickteam Fusion 2.5）WorkshopDL 所期望的所有功能。
- 内置浏览器，能直接逛创意工坊的物品和合集。
- 支持的游戏还带模组管理器。

有些下载得用拥有这款游戏的 Steam 账号才下得动。<br>
WorkshopDL 是绿色版，数据就存在 exe 旁边，所以请解压到一个能写的文件夹里再用。

版权所有 (c) 2022-2026 noitavo。协议见 [LICENSE](LICENSE)：CC BY-NC-SA 4.0。

<img width="1920" height="1040" alt="创意工坊浏览器" src="https://github.com/user-attachments/assets/b0d999df-bdfb-4253-9b18-c2c0762fd357" />

## 运行环境

- Windows 10 版本 1809 或更新，或者 Windows 11（64 位）。
- 「浏览」页要装 [Microsoft Edge WebView2 运行时](https://developer.microsoft.com/microsoft-edge/webview2/)，Win11 自带。不装的话「浏览」页打不开，「下载」页照常能用。
- 要联网。第一次启动时程序会自己去 Valve 那下 SteamCMD。

## 怎么用

1. 把压缩包解压到一个能写的文件夹，双击 `WorkshopDL.exe`。
2. 在**浏览**页打开一个创意工坊物品或合集，或者把链接粘到**下载**页。
3. 点**立即下载**就行；也可以先**添加到队列**，等会儿再一起开队列。

链接也能从命令行直接传：`WorkshopDL.exe <链接或物品 ID>`。

## 模组页

| 支持程度 | 能干什么 |
| --- | --- |
| 完整 | 安装、启用、调顺序，全在程序里搞定。 |
| 安装 | 在这里装好，再去游戏里启用。 |
| 仅下载 | 只帮你下下来并打开文件夹。想让它直接装，用**文件夹 > 设置模组文件夹**加一条安装规则。 |

配置方案会记住某个游戏启用了哪些模组，还能导出成一串创意工坊链接；导入时会自动把缺的补下来。RimWorld 另外支持自动排加载顺序，依赖没装齐也会提醒你。

## 遇到问题

| 症状 | 怎么办 |
| --- | --- |
| 未登录时下载失败 | 用拥有这款游戏的账号登录一下。 |
| SteamCMD 设置失败 | 先看看网络和安全软件，然后走**设置 > 维护 > 修复 SteamCMD**。 |
| 「浏览」页一片空白 | 装一下 WebView2 运行环境。 |
| 提示物品属于另一款游戏 | 在队列里右键这个物品，选**设置游戏应用 ID**。 |
| 反馈 bug | 把**下载 > 历史记录 > 导出日志**导出的文件一起附上。崩溃报告存在 `data\crashes` 里。 |

---
> [!WARNING]
> 只有本页面和 [nexusmods](https://www.nexusmods.com/site/mods/2493) 上的页面是 **WorkshopDL** 的**官方发布渠道**。
>
> 任何声称分发 WorkshopDL 的第三方网站、仓库或平台均未经授权，且与本项目无关联 。这些来源可能会传播经过修改、恶意或其他不安全的软件版本。
>
> **为了你自己的安全，只从这个官方 GitHub 仓库下载 WorkshopDL。** 避免使用声称代表该项目的非官方下载链接、镜像和网站。

---
感谢 [imwaitingnow](https://github.com/imwaitingnow/WorkshopDL) 在我原来的仓库和账号被删掉之后接手维护 WorkshopDL。

<b>本项目与 Valve 没有任何关系。</b>
