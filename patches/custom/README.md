# Current 5.3.2 modules

Module 11: 11-enhanced-x-branding.patch. Module 10 snapshots include cache keepalive. Historical 08/09 patches require regeneration for 5.3.2; see PORTING-532.md.

# Custom enhancement modules

Baseline: `maintenance/modular-enhancements` at `1288cda919a65bc084381c19cd8943024f7a81b2`.

| Module | Patch | Purpose |
| --- | --- | --- |
| 08 | `08-smart-file-selection.patch` | Select large files by configurable size ratio, including background adds and magnets; Content Smart Select. |
| 09 | `09-smart-preview.patch` | On finished torrent double-click with Preview action, open the largest existing previewable file directly. |

Module 09 is independent of module 08. It changes only `src/gui/transferlistwidget.cpp`. Unfinished torrents and explicit context-menu Preview retain the original selection dialog. If no existing previewable file is found for a finished torrent, open its destination folder. No changes to libtorrent, priorities, or storage.

## Porting to a newer Enhanced Edition

From the target source tree, use the patches from this directory (copy them outside the target tree if necessary):

```sh
git apply --check /path/to/08-smart-file-selection.patch
git apply /path/to/08-smart-file-selection.patch
git apply --check /path/to/09-smart-preview.patch
git apply /path/to/09-smart-preview.patch
```

Module 09 can also be applied alone. If a check fails on a new upstream version, inspect the affected functions and port the intended behavior rather than forcing the patch. Regenerate each patch separately against the new baseline, and build/test the resulting tree.

The manual `verify-smart-file-selection.yml` workflow verifies module 08's selection algorithm, reconstructs both modules separately and checks their combined application against the current source. It does not run on every push.

## Module 10: CI optimization

See [CI workflow templates](10-ci-optimization/README.md). Full workflow snapshots are portable independently of C++ patches; optional verification requires modules 08/09. Fixed malformed incremental YAML caused by regex replacement expansion; runtime validation remains pending. Keep snapshots synchronized when changing workflows.

## Module 12: Descending-first sorting

[Patch](../5.3.2/12-descending-first-sorting.patch) sets `Qt::InitialSortOrderRole` to `Qt::DescendingOrder` for every column in Torrents, Peers and Trackers. Switching columns starts descending; clicking the same column toggles the order. Existing comparison algorithms and saved sort state are unchanged. Only three GUI source files change (eight added lines). No libtorrent or download logic changes.

Source: `7a1a1841b67f7376497b3dcee59fa8977b7265cd`. [Windows EXE CI 52871732825](https://github.com/byronlai99/qBittorrent-Enhanced-Edition/actions/runs/52871732825) succeeded. Interactive UI and independent patch replay have not been verified.

## Module 13: Enhanced X update checker

Checks the repository's GitHub latest stable release, compares numeric version and revision, and opens the release page. Current embedded release revision is 2 (publish as `532-r2`); increment `RELEASE_REVISION` for subsequent same-version releases. Compact tags use single-digit version components; use dotted tags for multi-digit components. No automatic installation. Build, UI and patch replay verification pending.
