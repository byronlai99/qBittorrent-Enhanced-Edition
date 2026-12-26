# Module 10: Windows x64 CI optimization

Workflow snapshots for Windows x64. Only ci_windows_exe.yaml runs automatically on dev/532; full ZIP, libtorrent 2.1.x and incremental builds stay manual. Keep Release, tests, artifacts and the existing keepalive schedule.

The incremental experiment separates Boost header archives from compiler/SDK keys, keeps the installed vcpkg tree tied to its exact vcpkg/toolchain revision, and allows vcpkg binary-cache restores across revisions because vcpkg validates package ABI hashes. The libtorrent cache uses its version, build flags, compiler/SDK and installed OpenSSL/zlib package identities. The build snapshot key includes dependency/toolchain identity and records input hashes and timestamps. It saves only a new cache prefix to avoid one large cache entry per commit.

This is an experiment until a Windows x64 cold/hot run and cross-branch/default-branch restore have been measured. Do not copy experimental keys into the automatic EXE workflows before those checks. The 2.1.x workflow remains separate. Keep snapshots synchronized with active workflow edits.
