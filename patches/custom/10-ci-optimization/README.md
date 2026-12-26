# Module 10: Windows x64 CI optimization

532 branch workflow snapshots. Only ci_windows_exe.yaml runs on push to 532; all other builds are manual. Full ZIP, incremental experiment and libtorrent 2.1.2 EXE retain dev settings. Qt 6.10.3, pinned sccache, dependency caches, Release and timing summaries are retained. The old Linux module verification workflow is intentionally not copied: its baseline is obsolete for 532. Regenerate patches before implementing a Windows verification workflow. Incremental cache remains experimental. Keep snapshots synchronized.
