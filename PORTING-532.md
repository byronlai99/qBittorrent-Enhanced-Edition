# qBittorrent v5.3.2 module port (532)

Base: official qbittorrent/qBittorrent tag release-5.3.2, commit `63f379494f2a95a49a977b235e5f48f06e883877`.

Ported custom modules from the fork's dev branch:
- 08 Smart File Selection, including background adds, magnet metadata selection, Add Torrent controls, and Content Smart Select.
- 09 Smart Preview, opening the largest existing previewable file on completed-torrent double click.

All 08 and 09 patch hunks matched the official 5.3.2 source verbatim when ported. No engine stop_when_ready or resume DB change was reintroduced.

**Important:** This branch is based on official qBittorrent 5.3.2, not the EE fork. Original EE-only customizations (patches/enhanced 01–07) are **not yet ported**. The dev branch remains the full existing EE-based build. Windows CI 10 requires adaptation and validation before it can build this branch. Do not merge into dev until full EE feature parity and CI verification.
