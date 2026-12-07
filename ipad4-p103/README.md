# OrchardLinux kernel patches for iPad 4 (P103 / iPad3,6, Apple A6X)

Patches against OrchardLinux/linux `1412c7e48`.

| Patch | What | Status on P103 |
|---|---|---|
| 0001 | simpledrm: NEON rotated copy with fused 2x zoom, damage-clipped; accel hook for a GPU copy | works: ~18.6 ms -> full frame (was ~53.6 ms in C) |
| 0002 | apple-sgx: SGX554MP4 (A6X) variant, staged bring-up (`stage=` param), 2D engine, simpledrm accel | stages A-D pass: 4 cores, microkernel up (~330 MHz), 2D blits verified, full-screen turned+zoomed copy ~1.6 ms |
| 0003 | ASoC s5l-audio: `apple,s5l8955x-audio` (A6X NCO sequence, CDMA v5); cs35l19 volume limit + stereo control | speakers play |
| 0004 | apple-h2fmi / SFTL: P103 PPN geometry, read-only | reads the LwVM Linux partition |
| 0005 | defconfig | |

Device tree: `dts/p103-full.dts` (+ `p103-audio.dtsi`, `p103-gpu.dtsi` appended). Build with `dtc -I dts`.

No Apple binaries are included. The SGX554 microkernel (`apple/sgx554.fw`) and other firmware must be extracted
from your own device/IPSW.

Known 554 differences from 543 (A5): transfer-command tail word pair at +0x114 (543: +0x104);
2D back-end (PBE) state word for a linear surface 0x00108000 (543: 0x00110000); cores = CORE_ID[11:8]+1.

---
Copyright (C) 2026 Danro / danrogit. Licensed GPL-2.0.
