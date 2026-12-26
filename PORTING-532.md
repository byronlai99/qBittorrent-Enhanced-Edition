# qBittorrent v5.3.2 module port (532)

Base: official qbittorrent/qBittorrent tag release-5.3.2, commit `63f379494f2a95a49a977b235e5f48f06e883877`.

Ported custom modules from the fork's dev branch:
- 08 Smart File Selection, including background adds, magnet metadata selection, Add Torrent controls, and Content Smart Select.
- 09 Smart Preview, opening the largest existing previewable file on completed-torrent double click.

All 08 and 09 patch hunks matched the official 5.3.2 source verbatim when ported. No engine stop_when_ready or resume DB change was reintroduced.

**Important:** This branch is based on official qBittorrent 5.3.2, not the EE fork. Original EE-only customizations (patches/enhanced 01–07) are **not yet ported**. The dev branch remains the full existing EE-based build. Windows CI 10 requires adaptation and validation before it can build this branch. Do not merge into dev until full EE feature parity and CI verification.

## CI and module portability
- Custom 08 and 09 patches below were originally authored against the EE baseline and have been independently replayed on official 5.3.2; they are not regenerated 5.3.2-specific diffs.
- Manual-only Windows x64 EXE workflow copied from Module 10, with libtorrent 1.2.20, Qt 6.10.3, sccache and dependency caches; compilation and runtime verification are pending.
- Old Enhanced Edition 01–07 modules remain separately maintained under dev/maintenance. They require a separate integration pass before this branch provides EE feature parity.
