# 项目状态

更新时间：2026-12-02

## 当前发布

| 项目 | 状态 |
|---|---|
| Release | [`v1.3.0-mobile.13-chs.2`](https://github.com/cloudxox/fallout2-ce-mobile-chs/releases/tag/v1.3.0-mobile.13-chs.2) |
| Android variant | `release`, arm64-v8a |
| versionName | `1.3.0-mobile.13` |
| APK SHA-256 | `61d3a04fb28c62fa6884d4ddd057d7f1144381efc6da2a3b6445d996c5991cb3` |
| 证书 SHA-256 | `0A:14:0D:6B:39:0F:FF:5A:31:A0:3D:AF:D8:F5:A3:81:AB:83:A1:EA:C0:E9:AF:33:32:76:29:85:88:37:CC:43` |

发布运行：
[46902202260](https://github.com/cloudxox/fallout2-ce-mobile-chs/actions/runs/46902202260)

## 已验证

- C++ CJK 编码、字体覆盖、字体包回退和游戏语言测试通过。
- JVM 语言/更新兼容测试在 CI 通过。
- Android `testDebugUnitTest` 在 CI 通过。
- arm64 `assembleRelease` 在 CI 通过。
- `apksigner verify` 通过，签名方案为 APK Signature Scheme v2。
- APK 证书指纹与发布 workflow 的固定指纹一致。
- Release 已发布，APK 与 `.sha256` 附件均存在。
- 提供的简体归档识别为 `chs`，`data/Text/CHS`。
- 提供的繁体归档识别为 `cht`，`master.dat` 内包含 `TEXT\CHT`。
- 导入计划：简体 16,542 个文件，繁体 69 个文件。

## 真机结果（2026-12-02）

已发布的 `v1.3.0-mobile.13-chs.2` 在真机上失败。CI 通过不等于这些现象已修好。
下面的引擎改动是候选，未经同一批设备复测，不能写成“已解决”。

- Redmi `23117RK66C`，Android 14：游戏能进主菜单，没有闪退。触控 UI 按钮仍是英文
  （Continue / New game / Load game）。说明、设定值、传记、开场字幕、NPC 对话和
  物品名都是问号，没有汉字，也没有乱码。错误报告里可见 `mods: fo2tweaks.dat, chs`；
  这里的 `chs` 按引擎格式是语言，不是第二个 mod。
- 同一局里 Continue 读档失败，代码 `save-part (dude)`。这和问号不是同一条已证实的
  原因，本次没有改存档读取。
- vivo 上导入约 580 MB 繁体目录后，复制看起来结束，引擎在主菜单前退出。再按开始游戏
  会再次闪退。本次没有改 Android 导入（`GameImport` / `GameFiles`）。仍需要该次的
  logcat 或 tombstone 才能判断是不是引擎路径、编码或字体初始化崩溃。
- 启动器界面在那次繁体导入里已经是繁体中文。问题在游戏引擎内的 UI 和游戏文本，不在
  `strings.xml`。

## 尚待真实设备确认

CI 和本地测试不能证明以下项目：

- 候选改动装到手机后，简体主菜单、设定、对话和物品栏是否出现汉字而不是问号或英文按钮。
- 繁体游戏文本和引擎 UI 是否使用 `text/cht`，以及完整繁体目录导入后是否还能进主菜单。
- 所有原生 Activity 是否都随游戏语言显示简体或繁体。
- 新签名 APK 在用户手机上是否可直接安装并覆盖后续同签名版本。
- 音频、触控帧率、设备字形和厂商 ROM 特例。
- `save-part (dude)` 读档失败是否仍在。

在用户完成手机测试前，本状态页不会把这些问题标记为“已解决”。

## 真机失败时所需证据

见 [android-cjk-diagnosis.md](android-cjk-diagnosis.md)，最少包括：

1. 失败发生在导入、首次启动、菜单还是读档。
2. 失败步骤的截图或短视频。
3. 设备型号、Android 版本和 CPU ABI。
4. 安装目录顶层与 `TEXT`/`Text` 结构。
5. `fallout2.cfg` 中 `[system] language` 的准确值。
6. 干净复现后的 `adb logcat -d -v threadtime`。

## 本地维护边界

- `dist/` 是可清理的本地 APK 副本；正式交付以 GitHub Release 为准。
- `fallout2ce-dualscreen-chs/` 是独立仓库，不在本仓库提交。
- `.android-signing/` 是 Git 忽略的签名材料，必须离线备份。
- 本机没有 Docker 时不能运行 `fix_formatting.sh --check`；该事实不应被隐藏。
