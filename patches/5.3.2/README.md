# 5.3.2 replay modules

Official base: 63f379494f2a95a49a977b235e5f48f06e883877
Target: cfb9fd25ce357934340ede861556cb0497641e7a

Apply in historical port order (08/09 before EE because shared files were integrated in that order):

- `08-smart-file-selection.patch`
- `09-smart-preview.patch`
- `01-peer-filter-engine.patch`
- `02-shadow-ban-engine.patch`
- `03-peer-protection-integration.patch`
- `04-dialog-geometry-state.patch`
- `05-update-feed-branding.patch`
- `06-build-release.patch`
- `07-misc-ux-and-rss.patch`
- `10-windows-ci.patch`
- `11-enhanced-x-branding.patch`
- `12-descending-first-sorting.patch`
- `13-enhanced-x-update-checker.patch`

Patches generated from GitHub commit comparisons; actual git apply and tree equality not yet verified. Historical modules retained. Documentation and patch archives excluded from replay; source, tests, packaging and workflows included. Module 10 includes disabling unrelated automatic workflows.

## Module 12: Descending-first sorting

[Patch](12-descending-first-sorting.patch) sets `Qt::InitialSortOrderRole` to `Qt::DescendingOrder` for every column in Torrents, Peers and Trackers. Switching columns starts descending; clicking the same column toggles the order. Existing comparison algorithms and saved sort state are unchanged. Only three GUI source files change (eight added lines). No libtorrent or download logic changes.

Source: `7a1a1841b67f7376497b3dcee59fa8977b7265cd`. [Windows EXE CI 52871732825](https://github.com/byronlai99/qBittorrent-Enhanced-Edition/actions/runs/52871732825) succeeded. Interactive UI and independent patch replay have not been verified.

## Module 13: Enhanced X update checker

Checks the repository's GitHub latest stable release, compares numeric version and revision, and opens the release page. Current embedded release revision is 2 (publish as `532-r2`); increment `RELEASE_REVISION` for subsequent same-version releases. Compact tags use single-digit version components; use dotted tags for multi-digit components. No automatic installation. Build, UI and patch replay verification pending.
