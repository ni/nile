# Settings shared by the LCI devices (VirtualBench and Digilent ADP). A machine
# conf sets its product identity and requires its family include, which sets
# the family's daemon and boot inputs and requires this file.

MACHINEOVERRIDES =. "lci:"

require conf/machine/zynq-generic.conf

# Keep LCI eudev packages distinct from systemd packages built for other
# Cortex-A9 machines that share the same tune architecture.
PACKAGE_ARCH:pn-eudev:lci = "${MACHINE_ARCH}"

# The LCI hardware exports are from Vivado 2015.4, which this XSCT cannot
# read, so use the prebuilt FSBL and the kernel's device tree.
XILINX_WITH_ESW = ""
PREFERRED_PROVIDER_virtual/kernel:lci = "linux-nilrt"
PREFERRED_VERSION_linux-nilrt:lci = "6.18%"
KERNEL_DEVICETREE:lci = "xilinx/ni-${LCI_DEVICECODE}.dtb"
IMAGE_BOOT_FILES:append:lci = " boot.bin"
EXTRA_IMAGEDEPENDS:append:lci = " virtual/boot-bin"

# The FSBL comes from the ni-lci feed's lci-boot-inputs IPK, staged into the
# sysroot by the lci-boot-inputs recipe (built from ni-central
# lci-legacy-artifacts). fsbl reads it via ${STAGING_DATADIR}.
FSBL_FILE:lci = "${STAGING_DATADIR}/lci-boot-inputs/${LCI_FSBL}"
DEPENDS:append:pn-fsbl = " lci-boot-inputs"
# FSBL_DEPENDS tells fsbl the file is produced by a build dep, skipping its
# parse-time file-existence check (the file only exists after do_install).
FSBL_DEPENDS = "lci-boot-inputs:do_populate_sysroot"
PREFERRED_PROVIDER_virtual/fsbl:lci = "fsbl"

# U-Boot goes at its NAND partition (CONFIG_MTD_UBOOT_OFFSET, CONFIG_BOARD_SIZE_LIMIT).
# U-Boot loads the FPGA image and device tree from the FIT, not BOOT.BIN.
BIF_BITSTREAM_ATTR:lci = ""
BIF_DEVICETREE_ATTR:lci = ""
BIF_PARTITION_ATTR[u-boot-xlnx] = "offset=0x20000, reserve=0x80000"
DEPENDS:remove:pn-xilinx-bootbin = "device-tree"

# Update-bundle identity for nile-image-lci.bb do_bundle. The updater rejects a
# bundle whose DeviceCode differs from the one in the U-Boot environment.
MANIFEST_TARGETCLASS ?= "VirtualBench"
MANIFEST_DEVICECODE ?= "0x${LCI_DEVICECODE}"
LCI_BUNDLE_NAME ?= "${LCI_BUNDLE_BASENAME}.cfg"

# VirtualBench serves the SFP over a USB CD-ROM; ADP machines override these.
LCI_SFP ?= "vb"
LCI_GADGET_CDROM ?= "1"
LCI_GADGET_MANUFACTURER ?= "National Instruments"

# The LCI U-Boot boots a FIT (lci.itb) from UBI and mounts a read-only
# squashfs root, on a fixed NAND/UBI layout.

# The FIT embeds the RAW kernel Image (u-boot 'bootm' supplies the header at
# load 0x8000); uImage is not used inside the FIT.
KERNEL_IMAGETYPES:append:lci = " Image"

# The root is an LZO-compressed squashfs with every file owned by root.
IMAGE_FSTYPES:append:lci = " squashfs"
SQUASHFS_COMPRESSION_TYPE:lci = "lzo"
EXTRA_IMAGECMD:squashfs:append:lci = " -all-root -xattrs"

# LCI NAND UBI geometry: 2KB min I/O, 126KB LEB (128KB PEB - 2KB), <=250 LEBs.
MKUBIFS_ARGS:lci = "-m 2048 -e 129024 -c 250"
UBINIZE_ARGS:lci = "-m 2048 -p 128KiB"

# Build the FIT (lci-kernel.itb) and bootfs UBI volume alongside any LCI image.
EXTRA_IMAGEDEPENDS:append:lci = " lci-fitimage"
