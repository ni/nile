FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

KBUILD_DEFCONFIG:lci = "nati_zynq_defconfig"
KCONFIG_MODE:lci = "alldefconfig"
SRC_URI:append:lci = " file://lci.cfg"
# Keep the defconfig's suffix rather than kernel-yocto's -yocto-standard.
LINUX_VERSION_EXTENSION:lci = "-ni"

# Load ipv6 at boot rather than on the first IPv6 socket.
KERNEL_MODULE_AUTOLOAD:append:lci = " ipv6"

# The FIT carries the raw Image (KERNEL_IMAGETYPES in the machine conf); uImage
# satisfies packagegroup-core-boot's kernel-image-uimage rdepend.
KERNEL_IMAGETYPE:lci = "uImage"
