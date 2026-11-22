# Kernel Tree for Itel P65 (P671L - Unisoc Tiger T615 / UMS9230)

[![Compile Itel P65 Kernel](https://github.com/placeholder/kernel_itel_p65/actions/workflows/compile.yml/badge.svg)](https://github.com/placeholder/kernel_itel_p65/actions)
[![Kernel Version](https://img.shields.io/badge/Kernel-5.15%20GKI-blue.svg)](https://kernel.org)
[![KernelSU](https://img.shields.io/badge/KernelSU-Next%20Integrated-success.svg)](https://github.com/tiann/KernelSU)

Complete, standalone Linux Kernel source tree for **Itel P65 (Model: `P671L` / `itel-P671L`)** running **Android 13 (GKI 5.15)** on **Unisoc Tiger T615 (UMS9230 / Qogirl6)**.

---

## Device Specifications

| Feature | Specification |
| :--- | :--- |
| **Model** | Itel P65 (`itel-P671L`) |
| **SoC / Platform** | Unisoc Tiger T615 (UMS9230 / Qogirl6) |
| **CPU Architecture** | 8 Cores: 2x Cortex-A75 (1.82 GHz) + 6x Cortex-A55 (1.61 GHz) |
| **GPU** | ARM Mali-G57 MC1 (Valhall Natt architecture) |
| **Kernel Base** | Linux 5.15 GKI (Android 13) |
| **Target Compiler** | Android Clang 14.0.7 (`clang-r450784e`) |
| **BTF / Pahole** | Pahole v1.23 (KMI ABI Compatible) |
| **Root Solution** | Built-in KernelSU / SuSFS support |

---

## Features

- **Genuine Factory Defconfig:** Configured via `arch/arm64/configs/itel_p65_defconfig` extracted directly from the stock kernel.
- **Device Tree Source:** Full SoC and board DTS located at `arch/arm64/boot/dts/sprd/ums9230-p671l.dts` alongside 24 decompiled DTBO overlays.
- **KernelSU & SuSFS Ready:** Directly integrated in `drivers/kernelsu` and `fs/susfs.c`.
- **AnyKernel3 Flashable ZIP:** One-click packaging into recovery-flashable ZIPs.
- **GitHub Actions CI:** Fully configured `.github/workflows/compile.yml` for automated cloud compilation.

---

## How to Build

### 1. Local Build (Ubuntu / Linux)
Make sure you have basic build essentials installed, then execute:

```bash
chmod +x build.sh
./build.sh
```

The script will automatically detect local Clang or clone `clang-r450784e`, compile the kernel, and package the flashable ZIP in the root directory.

### 2. Regenerate Defconfig
To update defconfig after modifying with `menuconfig`:

```bash
./build.sh --regen
```

---

## Credits & Acknowledgments

- **Google / AOSP:** For the Android Common Kernel (ACK 5.15).
- **Tiann:** For [KernelSU](https://github.com/tiann/KernelSU) and [Cuh-Kernel](https://github.com/tiann/Cuh-Kernel) architecture reference.
- **Unisoc & Transsion:** For the hardware platform and vendor drivers.
- **AnyKernel3:** By osm0sis for the universal Android flashing template.
