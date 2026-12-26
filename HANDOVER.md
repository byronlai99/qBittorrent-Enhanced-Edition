# Current state: 5.3.2 Enhanced X

Default dev now integrates 532 (e7160b5). See PORTING-532.md. Module 11 adds branding and EX user agent. Historical details below refer to 5.3.1 unless otherwise noted. Old patch verification is deferred until regeneration. Windows EXE only automatic on dev/532; existing cache keepalive retained.

# 当前分支政策（2026-12-21）

最新开发统一使用 `dev`，此前 `dev-smart-file-selection` 及其他旧分支仅作为历史归档，不再继续开发。旧分支实际重命名及默认分支切换待仓库管理员完成。历史基线 SHA 保持不变。

# 项目交接 / Handover

更新：2026-12-21（马来西亚时间）。本文件记录 fork 的维护状态；实时 CI 状态以 Actions 为准。

## 仓库与分支

- Fork: byronlai99/qBittorrent-Enhanced-Edition
- 上游 EE: c0re100/qBittorrent-Enhanced-Edition；官方: qbittorrent/qBittorrent
- 默认分支 v5_3_x；当前开发分支 dev-smart-file-selection。不要未经授权合并或改变默认分支。
- 官方基线 f3cfbccd42dc07e7aa174b525f6d6dfd2d0595a0；EE 基线 4521235ed075c51618bbf17b40812625b665e2c0。
- maintenance/modular-enhancements 基线 1288cda919a65bc084381c19cd8943024f7a81b2。
- 本次交接前 HEAD: 0f208c04d478b98e0e00a73a230e046ae8d01d8a。

## 模块

01–07 为 EE 补丁组，位于 patches/enhanced/v5_3_x；它们是按文件分组的补丁，不保证每组单独可编译。08–09 为自定义模块，详见 [模块说明](patches/custom/README.md)。

- 08 Smart File Selection：默认启用，阈值为最大合格文件的 65%，可调整。保留多个相近大文件；支持后台添加及 Magnet 元数据到达后选择。Content 中 Smart Select 按钮旁为比例输入框。
- 09 Smart Preview：完成任务双击且配置为 Preview 时，直接打开最大且实际存在的可预览文件；未完成任务及右键 Preview 保持原对话框。无可预览文件时打开目录。独立补丁，只修改 transferlistwidget.cpp。
- 不要自动删除 Don't Download 文件：v1 共享分片可能影响校验及做种。小文件显示 100% 不等于优先级设置失败。
- 曾经的 stop_when_ready / resume DB 变更导致 Magnet 无法下载，已回滚（5d16ff0）。不要未经要求重新引入。UI 顺序修复 52c59f3。
- 09 独立补丁已与当前源码比较一致；组合验证工作流已更新，尚待实际运行。

## Windows CI

- 云端 Windows x64，libtorrent 1.2.20，Boost 1.86.0，Qt 6.10.3，MSVC/Ninja，Release，保留测试。
- ci_windows_exe.yaml 自动构建，仅上传 qbittorrent.exe；ci_windows.yaml 手动完整 ZIP。无需安装程序、PDB 或 CMake 调试产物。
- 新 push 取消同分支同 workflow 旧任务。EXE CI 按源码、测试、CMake、dist 和自身 workflow 路径触发。其他验证尽量手动。
- sccache 固定 v0.22.0（6ce4d53）。历史 50714156006：17m14s，四个 SDK 缓存命中，sccache 0/279；版本由 0.21.0 自动变为 0.22.0。锁定后 50716733576 在取消前已执行的缓存查询 100% 命中。
- b522727：Boost 单 tar.gz（排除顶层 doc，保留头文件链接目标）、Qt SDK 直接恢复，未命中才运行安装 Action。50716994626 已成功，热缓存性能仍待测。
- eaf7f36：新增 vcpkg installed 缓存，保留二进制缓存及 vcpkg 验证；增加阶段计时。最新 CI 状态需检查，不能假设全部成功。
- ci_windows_incremental.yaml 为手动实验：依赖独立 key、vcpkg 二进制缓存由 vcpkg 校验 ABI、libtorrent 按编译 ABI 和 OpenSSL/zlib 包版本缓存；build 快照使用依赖身份、SHA-256 校验及源码/SDK 时间戳恢复。Issue #2 实验日志：51936254266 7m50s、24/24、sccache 279/279；同提交热跑 51937196424 1m39s、24/24、8/8 实际执行编译命中；干净分支 51937911420 4m28s、24/24，并从 dev 默认缓存恢复 Boost v2/libtorrent v1 后提升至新 key。基线 51933477911 为 17m25s、sccache 1/278。
- verify-smart-file-selection.yml 手动验证 08 算法及 08/09 独立、组合重建。不要恢复每次 push 自动运行。
- 60 秒为研究目标，不是实测结果。优先检查真实日志、缓存命中和构建耗时；不要为速度删除测试。

## 维护原则

- 用户要求只改指定范围，不把推测性小问题升级成严重 bug；不做未经授权的下载引擎修改。
- 保持模块独立、原子提交，尽量一次 push。不要连续推送导致正在填充缓存的 CI 被取消。
- 默认仅使用云端 CI；不要擅自迁移到本地 Runner。
- 新版移植：先确定官方及 EE 基线，按模块检查/应用补丁，冲突时按实际源码移植，分别重建补丁，编译及测试。
- 新会话先读本文件、AGENTS.md、patches/custom/README.md，再核对当前 HEAD 和最新 Actions。遵守上游贡献政策，不代替用户向上游提交 PR/issue。

## Module 10: CI optimization

See [CI workflow templates](patches/custom/10-ci-optimization/README.md). Full workflow snapshots are portable independently of C++ patches; optional verification requires modules 08/09. Windows x64 cold/hot and cross-branch cache behavior is verified; keep snapshots synchronized when integrating cache-key changes into the automatic EXE workflow.
