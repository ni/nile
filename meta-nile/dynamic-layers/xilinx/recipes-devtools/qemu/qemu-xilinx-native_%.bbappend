require qemu-xilinx-8.2.inc

# qemu-helper-native also stages generic qemu-native, which provides this header.
# Keep the Xilinx copy out of the shared native sysroot to avoid a file collision.
SYSROOT_DIRS_IGNORE += "${includedir}/qemu-plugin.h"
