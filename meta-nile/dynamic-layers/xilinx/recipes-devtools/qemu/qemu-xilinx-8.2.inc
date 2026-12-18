# The SRCREV pin and glibc >= 2.41 fix only apply to the QEMU 8.2.x based
# qemu-xilinx recipes (meta-xilinx <= 2026.1). Newer versions already include them.
QEMU_XILINX_8_2_OVERRIDE = "${@'qemu-xilinx-8-2' if os.path.basename(d.getVar('FILE')).split('_')[-1].startswith('8.2.') else ''}"
OVERRIDES .= ":${QEMU_XILINX_8_2_OVERRIDE}"

BRANCH:qemu-xilinx-8-2 = "master"
SRCREV:qemu-xilinx-8-2 = "e04ff21b1a160e2230ae96542464ac9467ecb62f"
