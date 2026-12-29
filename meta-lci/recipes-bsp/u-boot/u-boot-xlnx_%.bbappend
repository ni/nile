FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

UBOOTURI:lci = "git://github.com/ni/u-boot.git;protocol=https"
UBRANCH:lci = "lci/20.0.0"
SRCREV:lci = "16f92d12ef2f814e793bef4916f6a9db3d369b05"
LIC_FILES_CHKSUM:lci = "file://README;beginline=1;endline=4;md5=6f91eb9f8982008da7a93c6941d78813"
UBOOT_INITIAL_ENV:lci = ""
UBOOT_ELF:lci = "u-boot"

SRC_URI:append:lci = " \
	file://0002-u-boot-host-fdt-include-order.patch \
	file://0003-u-boot-gcc13-fix-led-aliases.patch \
	file://0004-u-boot-use-gnu89-c-mode.patch \
	file://0005-u-boot-add-gcc15-compiler-header.patch \
"

# This U-Boot tree uses boards.cfg and does not consume a generated
# device tree. Avoid attaching the unavailable XSCT DTB provider to its
# configure task or passing an EXT_DTB make argument.
PREFERRED_PROVIDER_virtual/dtb:pn-u-boot-xlnx:lci = ""
DTB_FILE_NAME:pn-u-boot-xlnx:lci = ""

do_configure:prepend:lci () {
	unset LDFLAGS
}

do_configure:lci () {
	unset LDFLAGS
	oe_runmake -C ${S} O=${B} ${UBOOT_MACHINE}
}
