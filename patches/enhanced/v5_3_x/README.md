# Enhanced Edition modules (qBittorrent v5.3.x)

This directory preserves the Enhanced Edition changes as **feature-oriented patch modules** so they can be reviewed, selected, and ported independently when the official qBittorrent source moves forward.

## Pinned source range

- Official base: `qbittorrent/qBittorrent` at `f3cfbccd42dc07e7aa174b525f6d6dfd2d0595a0` (branch `v5_3_x`)
- Enhanced target: `c0re100/qBittorrent-Enhanced-Edition` at `4521235ed075c51618bbf17b40812625b665e2c0` (branch `v5_3_x`)
- Difference captured: 12 commits, 92 changed files, 7 modules
- These patches are an archival snapshot of that comparison. They are not guaranteed to apply unchanged to later qBittorrent versions.

## Module map

| Order | Patch | Purpose | Dependency / note |
|---|---|---|---|
| 1 | `01-peer-filter-engine.patch` | Generic Peer plugin framework, blacklist/whitelist file parser, built-in bad-Peer detection, tests | Core Peer filtering |
| 2 | `02-shadow-ban-engine.patch` | Shadow Ban Peer plugin, PeerInfo state, IP-list dialog | Uses libtorrent Peer plugin API |
| 3 | `03-peer-protection-integration.patch` | Session registration, settings, Advanced Options, Peer list, WebAPI and WebUI wiring | Integration layer for modules 1 and 2; contains shared files |
| 4 | `04-dialog-geometry-state.patch` | Shared dialog geometry helper and persistence across Qt dialogs, including remembered add-torrent state | Independent UX module |
| 5 | `05-update-feed-branding.patch` | Enhanced RSS-based application update feed, User-Agent and application/WebUI identity | Optional; review update source before adopting |
| 6 | `06-build-release.patch` | Enhanced build, AppImage, cross-build, WinGet and Windows installer metadata | Optional packaging/CI layer |
| 7 | `07-misc-ux-and-rss.patch` | RSS rule default save-path fallback and small WebUI/table/UI adjustments | Optional behavior/UI fixes |

The patch files are grouped by feature, but a few source files necessarily remain in the integration module because they contain multiple feature hooks. In particular, `sessionimpl.cpp`, `preferences.cpp`, `optionsdialog.cpp` and `optionsdialog.ui` are shared integration points. Do not split those files by simply moving them into separate source folders.

## Important findings from the source comparison

### Peer filtering

- `peer_blacklist.txt` and `peer_whitelist.txt` are read from qBittorrent's application Data directory.
- Each rule contains a Peer ID regular expression and a client-name regular expression.
- The built-in filters identify selected Peer ID/client-name patterns, some GeoIP-dependent cases, selected offline-downloader signatures and BitTorrent media-player signatures.
- The filter plugin factory skips private torrents. The rule set is heuristic: Peer ID/client strings can be spoofed, and GeoIP-dependent checks need an initialized GeoIP database.

### Shadow Ban

- Shadow Ban is separate from normal IP banning.
- The implementation keeps a manual IP list and intercepts Peer request handling through a libtorrent Peer plugin.
- It does not add a new libtorrent engine or change the wire protocol.

### Tracker URL refresh is not a new EE engine feature in this baseline

The official `v5_3_x` base already contains the additional-Tracker URL setting, download/update logic and 24-hour refresh timer. The EE comparison adds migration of older Enhanced preferences into the official settings. Do **not** attribute the underlying 24-hour Tracker refresh implementation to this EE patch set.

### Optional update-feed replacement

The updater module replaces the official update metadata source with the Enhanced maintainer's RSS feed. Treat this as a release-channel choice, not a BitTorrent enhancement. For an independently maintained build, either retain the official updater or point it at a feed under your control.

### Build workflow

The release workflow is not required to compile the qBittorrent source itself. Adopt it only if its build targets, toolchain versions, release permissions and publishing destinations match the new project.

## Applying the modules to a newer official version

1. Start from a clean official qBittorrent tag/branch and record its exact commit SHA.
2. Copy this module directory into a temporary work branch.
3. Apply the patches in numeric order, using `git apply --check` before each `git apply`.
4. Resolve conflicts one module at a time. Keep upstream fixes; port only the Enhanced behavior that remains useful.
5. Run the Peer filter tests and relevant qBittorrent tests, then build the GUI and WebUI.
6. Update the base SHA and module notes only after the port has been verified.

For the current pinned baseline, the repository workflow `.github/workflows/verify-enhancement-patches.yml` checks that all modules apply cleanly. A successful patch check proves patch applicability, not runtime correctness or build success.
