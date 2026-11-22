#!/bin/bash
# ==============================================================================
# Compile script for Itel P65 (Unisoc Tiger T615 / UMS9230)
# Inspired by Tiann Cuh-Kernel & GKI Android 13 Build Pipeline
# ==============================================================================

SECONDS=0
DATE=$(date +"%Y%m%d-%H%M")
ZIPNAME="Itel-P65-KernelSU-Next-5.15-${DATE}.zip"
DEFCONFIG="itel_p65_defconfig"
AK3_DIR="AnyKernel3"

# Toolchain detection (Local environment or CI/GitHub Actions fallback)
if [ -d "/root/android-kernel/prebuilts/clang/host/linux-x86/clang-r450784e" ]; then
    TC_DIR="/root/android-kernel/prebuilts/clang/host/linux-x86/clang-r450784e"
    BUILD_TOOLS="/root/android-kernel/prebuilts/kernel-build-tools/linux-x86/bin"
    export PATH="$TC_DIR/bin:$BUILD_TOOLS:$PATH"
elif [ -d "$HOME/tc/clang" ]; then
    TC_DIR="$HOME/tc/clang"
    export PATH="$TC_DIR/bin:$PATH"
else
    echo "Clang not found locally. Cloning Android Clang r450784e..."
    mkdir -p "$HOME/tc"
    git clone --depth=1 https://android.googlesource.com/platform/prebuilts/clang/host/linux-x86/clang-r450784e "$HOME/tc/clang"
    TC_DIR="$HOME/tc/clang"
    export PATH="$TC_DIR/bin:$PATH"
fi

export ARCH=arm64
export SUBARCH=arm64
export CC=clang
export LD=ld.lld
export AR=llvm-ar
export NM=llvm-nm
export OBJCOPY=llvm-objcopy
export OBJDUMP=llvm-objdump
export READELF=llvm-readelf
export STRIP=llvm-strip
export LLVM=1
export LLVM_IAS=1
export CROSS_COMPILE=aarch64-linux-gnu-

echo "========================================="
echo " Building Kernel for Itel P65 (UMS9230)  "
echo " Compiler: $(clang --version | head -n 1)"
echo "========================================="

# Regenerate defconfig option (-r or --regen)
if [[ $1 = "-r" || $1 = "--regen" ]]; then
    make O=out ARCH=arm64 $DEFCONFIG savedefconfig
    cp out/defconfig arch/arm64/configs/$DEFCONFIG
    echo "Defconfig regenerated!"
    exit 0
fi

mkdir -p out
make O=out ARCH=arm64 $DEFCONFIG

echo -e "\nStarting compilation with $(nproc --all) threads...\n"
make -j$(nproc --all) O=out ARCH=arm64 Image Image.lz4

# Verify Output
if [ -f "out/arch/arm64/boot/Image" ]; then
    echo -e "\n[✓] Kernel compiled successfully! Packaging AnyKernel3 ZIP...\n"
    cp out/arch/arm64/boot/Image "$AK3_DIR/"
    [ -f "out/arch/arm64/boot/Image.lz4" ] && cp out/arch/arm64/boot/Image.lz4 "$AK3_DIR/"
    
    cd "$AK3_DIR"
    zip -r9 "../$ZIPNAME" * -x '*.git*' README.md *placeholder
    cd ..
    
    echo -e "\n[✓] Created Flashable ZIP: $ZIPNAME ($(du -h "$ZIPNAME" | awk '{print $1}'))"
    echo -e "Completed in $((SECONDS / 60)) minute(s) and $((SECONDS % 60)) second(s)!"
else
    echo -e "\n[-] Compilation failed: Image not found in out/arch/arm64/boot/!"
    exit 1
fi
