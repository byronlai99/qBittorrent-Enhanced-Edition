# Module 10: Windows CI optimization

This module is a set of complete workflow templates, not a source patch. It is independent of the C++ modules. Copy the three ci_windows*.yaml files to .github/workflows/ after reviewing target versions, dependencies and runner configuration. The optional verify-smart-file-selection.yml requires modules 08/09 and their pinned baseline; update its baseline when porting. Preserve manual-only experimental and verification triggers. The incremental workflow is experimental and not yet validated. The EXE workflow builds libtorrent 1.2.20, Qt 6.10.3, Boost 1.86.0, Release x64, with tests and sccache 0.22.0. Review cache keys when changing toolchain or dependencies. Do not overwrite newer upstream workflow changes blindly.

- `ci_windows_libtorrent2_exe.yaml`: manual-only EXE build using libtorrent 2.1.2 and Boost 1.91.0, with separate Boost/libtorrent cache keys. Register on the default branch for manual dispatch.
