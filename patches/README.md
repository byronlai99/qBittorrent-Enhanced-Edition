# Module index: qBittorrent Enhanced X 5.3.2

Official base: `63f379494f2a95a49a977b235e5f48f06e883877`. Validated source/CI: `e7becb099521ac07068e84aefef7a7d9f0211eea` (run 51939318461, 24/24 tests).

| Module | Purpose | Status |
|---|---|---|
| 01 | Peer filter engine | Historical EE patch; ported |
| 02 | Shadow ban engine | Historical EE patch; ported |
| 03 | Peer protection integration | Historical EE patch; ported |
| 04 | Dialog geometry | Historical EE patch; ported |
| 05 | Update feed and branding | Historical EE patch; ported; upstream EE feed retained |
| 06 | Build/release | Partial port; upstream release automation excluded |
| 07 | Misc UX/RSS | Historical EE patch; ported |
| 08 | Smart File Selection | Historical patch; ported |
| 09 | Smart Preview | Historical patch; ported |
| 10 | Windows x64 CI | Active workflow snapshots |
| 11 | Enhanced X branding | 5.3.2 patch against pre-branding integrated tree |
| 12 | Descending-first sorting | Windows EXE build passed; interactive UI verification pending |
| 13 | Enhanced X update checker | Build and UI verification pending |

01–07: [EE archive](enhanced/v5_3_x/README.md). 08–11: [custom modules](custom/README.md). The historical patches are not a verified replay chain against official 5.3.2. Regenerated [5.3.2 replay modules 01–13](5.3.2/README.md) are available; replay verification remains pending. Module 11 retains original EE credits. Only classic EXE CI is automatically triggered on dev/532; other builds manual, existing keepalive scheduled.

Module 10 snapshot comparison at validated SHA:
- ci_windows.yaml: matches active workflow
- ci_windows_cache_keepalive.yaml: matches active workflow
- ci_windows_exe.yaml: matches active workflow
- ci_windows_incremental.yaml: matches active workflow
- ci_windows_libtorrent2_exe.yaml: matches active workflow

## Module 12: Descending-first sorting

[Patch](5.3.2/12-descending-first-sorting.patch) sets `Qt::InitialSortOrderRole` to `Qt::DescendingOrder` for every column in Torrents, Peers and Trackers. Switching columns starts descending; clicking the same column toggles the order. Existing comparison algorithms and saved sort state are unchanged. Only three GUI source files change (eight added lines). No libtorrent or download logic changes.

Source: `7a1a1841b67f7376497b3dcee59fa8977b7265cd`. [Windows EXE CI 52871732825](https://github.com/byronlai99/qBittorrent-Enhanced-Edition/actions/runs/52871732825) succeeded. Interactive UI and independent patch replay have not been verified.

## Module 13: Enhanced X update checker

Checks the repository's GitHub latest stable release, compares numeric version and revision, and opens the release page. Current embedded release revision is 2 (publish as `532-r2`); increment `RELEASE_REVISION` for subsequent same-version releases. Compact tags use single-digit version components; use dotted tags for multi-digit components. No automatic installation. Build, UI and patch replay verification pending.
