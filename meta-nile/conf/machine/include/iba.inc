# NI settings shared by IBA boards. These are product decisions (image layout,
# A/B updates, FIT image, board device tree additions) rather than properties of
# the hardware design, so gen-machine-conf does not produce them.
#
# A machine conf requires this AFTER its gen-machine-conf generated machine conf,
# so the generated settings are already in place and can be overridden here.
# The machine conf also sets MACHINEOVERRIDES =. "iba:" itself, before requiring
# the generated conf, so the iba override keeps its rank above the SoC overrides.

# Board-level device tree additions, kept in conf/dts/${MACHINE}/system-user.dtsi.
# Only applied to the Linux (cortexa72-linux.dts) device tree, as it contains
# settings that are invalid for the microblaze-pmc and microblaze-psm device trees.
IBA_SYSTEM_USER_DTSI := "${@bb.utils.which(d.getVar('BBPATH'), 'conf/dts/${MACHINE}/system-user.dtsi')}"
EXTRA_DT_INCLUDE_FILES += "${@d.getVar('IBA_SYSTEM_USER_DTSI') if (d.getVar('CONFIG_DTFILE') or '').endswith('cortexa72-linux.dts') else ''}"

# Enable FIT image generation
KERNEL_CLASSES += "kernel-fitimage"
KERNEL_IMAGETYPES += "fitImage"
FIT_IMAGE = "fitImage"

# Ensure the DTB is included inside the FIT image
EXTERNAL_KERNEL_DEVICETREE = "${DEPLOY_DIR_IMAGE}/devicetree"
FIT_CONF_FDT = "cortexa72-linux.dtb"
# This is the name of the DTB image section inside the fitImage file. This variable is used by
# u-boot-xlnx-scr.bbappend to generate the u-boot boot.scr boot script.
FIT_DTB_IMAGE_NAME = "fdt-${FIT_CONF_FDT}"

# Use a non-default disk partition layout.
WKS_FILES = "iba.wks"

# Generate WIC images for both QEMU and real hardware
IMAGE_FSTYPES += "wic"

# Even though we are using a wks file, tell wic not to update the fstab file but leave it
# alone. This way we get the same fstab file in our .wic[.qemu-sd] images that we get in
# our RAUC update bundles.
WIC_CREATE_EXTRA_ARGS += "--no-fstab-update"

# Since we are using a non-default disk partition layout, we must override variables that
# indicate the A/B partitions containing the fitImage and rootfs. These partition numbers
# must be consistent with the contents of the .wks file. These variables are used by
# u-boot-xlnx-scr.bb and .bbappend to generate the u-boot boot.scr boot script.
FIT_IMAGE_PARTITION_A = "2"
FIT_IMAGE_PARTITION_B = "3"
ROOTFS_PARTITION_A = "5"
ROOTFS_PARTITION_B = "6"
RAUC_SLOT_A = "rootfs.0"
RAUC_SLOT_B = "rootfs.1"
KERNEL_ROOT_SD = "root=/dev/${bootdev}${rootfs_partition} ro rootwait rauc.slot=${rauc_slot}"

# These sizes must match the kernel and rootfs partition sizes defined in the .wks file.
# Units are kbytes.
KERNEL_PARTITION_SIZE = "204800"
ROOTFS_PARTITION_SIZE = "614400"
