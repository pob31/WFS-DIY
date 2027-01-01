# Prebuilt GPU plugins (Windows)

This directory holds prebuilt GPU vendor plugins that the Windows CI cannot build
itself, so they can still be bundled into the released installer.

## `wfs_hip.dll` — AMD / HIP plugin

The GitHub Windows runner has the CUDA toolkit (so CI builds `wfs_cuda.dll` fresh),
but **no AMD HIP SDK**, and installing it in CI is multi-gigabyte. So `wfs_hip.dll`
is built locally on a machine with the AMD HIP SDK and committed here; the release
workflow copies it next to the exe before packaging.

It is force-tracked via a `!` rule in the repo `.gitignore` (the global `*.dll`
rule would otherwise ignore it).

**Current binary**: built 2027-01-01 from spatcore `98b8a49` (its `gpu/` is that of
`4579ee8`) with ROCm 7.1 clang++ and the MSVC 14.44 toolset. New since the binary of
2026-07-26 (`d1e6f66`): adjusting the length or trim of an impulse response no longer
cuts its tail (`IrConvHostState.h`), and a floor-reflection filter that is switched on
starts empty instead of with a burst of what it last held (`WfsFrHostState.h`).
Update this paragraph whenever you recommit the DLL, and `wfs_hip.dll.sha256` with it
(`(Get-FileHash wfs_hip.dll).Hash`): the release refuses a DLL that does not match.

Validated the same day on gfx1103 (Radeon 780M), Windows 11, ROCm 7.1, AMD driver
32.0.32029.2010: `test-gpu-plugin.exe` 7/7 PASS exit 0, SDN peak `0.0633`, and both
mapping lines under `WFS_SDN_TRACE=1` (`lockstep minDelay=1` + `node-parallel
minDelay=349`). `offline-render --path gpu` gives the same 20 hashes twice
(`baselines/win-780m-gpu.json`): the WFS ones are those of the same chip on Linux
(`linux-780m-gpu.json`), the reverb ones those of an NVIDIA card on Windows.

> **The stale-DLL trap.** The plugin ABI is the seven `extern "C"` entry points and
> they rarely change, so a DLL older than the spatcore it is paired with **loads
> happily and silently runs the older kernel** — no error, no warning. Zero `[sdn]`
> lines under `WFS_SDN_TRACE=1` means this DLL is stale, *not* that the port failed.
> Rebuild before trusting any HIP-vs-CUDA/Metal comparison.

### Rebuild + recommit when the HIP backend changes

This DLL is a binary snapshot of `spatcore/gpu/Hip*Backend.cpp` +
`plugin/GpuVendorPlugin.cpp`. Whenever that source changes, rebuild and recommit:

1. On a Windows box with the AMD HIP SDK **and** the MSVC toolchain, from a
   Developer PowerShell (so `cl.exe` and `hipcc` are on `PATH`):
   `tools\windows\build-gpu-plugins.ps1`
   This builds both plugins into `Builds\VisualStudio2022\x64\Release\App\`.
   With Visual Studio 2026 open the shell with the older toolset
   (`vcvars64.bat -vcvars_ver=14.44`): the headers of MSVC 14.52 refuse the clang of
   ROCm 7.1.
2. Copy the fresh `wfs_hip.dll` over the one here and commit it:
   `Copy-Item Builds\VisualStudio2022\x64\Release\App\wfs_hip.dll tools\windows\prebuilt\ -Force`

### Runtime dependencies (not bundled)

`wfs_hip.dll` loads `amdhip64_7.dll` and `hiprtc0701.dll` from the user's AMD HIP
runtime at load time (`hiprtc0701.dll` in turn pulls `hiprtc-builtins0701.dll`).
Those are **not** shipped in the installer (they come from the AMD driver / HIP
install). On a machine without them, `GpuDeviceManager` simply enumerates no AMD
device and the plugin is never loaded — a clean no-op.

**This binary requires a ROCm 7.x HIP SDK.** Those import names are version-pinned
at link time, so the committed DLL will not resolve against a ROCm 6.x install even
though the *source* supports 6.x and 7.x alike (see `docs/AMD_Windows_HIP_Validation.md`).
Whoever rebuilds decides the floor: build on ROCm 6.x and the imports come out
`amdhip64_6.dll` / `hiprtc*` instead. Restate the version here when that changes.

Note this is a different mechanism from the app's own device enumeration, which
`dlopen`s `amdhip64.dll` with versioned fallbacks and is therefore version-flexible.
