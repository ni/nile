SUMMARY = "VB-8034 SFP CD-ROM image for the update bundle"
DESCRIPTION = "sfp.iso from the lci-sfp-vb package in the ni-lci feed."
LICENSE = "CLOSED"

COMPATIBLE_MACHINE = "vb8034"
PACKAGE_ARCH = "${MACHINE_ARCH}"
INHIBIT_DEFAULT_DEPS = "1"
DEPENDS = "binutils-native xz-native"

LCI_SFP_VER ?= "27.0.0.31-0+d31"
LCI_SFP_ARCH ?= "cortexa9t2hf-neon"
NILE_LCI_FEED_BASE ?= "http://argohttp.natinst.com/ni/linuxpkg/feeds/ipk/ni-l/ni-lci"
NILE_LCI_FEED_MAJOR ?= "27.0.0"

LCI_SFP_FILE = "lci-sfp-vb_${LCI_SFP_VER}_${LCI_SFP_ARCH}.ipk"
SRC_URI = "${NILE_LCI_FEED_BASE}/${NILE_LCI_FEED_MAJOR}/${LCI_SFP_VER}/inline/${LCI_SFP_FILE};unpack=0"
SRC_URI[sha256sum] = "bb9c7a36ef2a34488a69dce704e922f6e4e08230f21c4993e3c0d2599a3cc1a3"

inherit deploy

do_configure[noexec] = "1"
do_compile[noexec] = "1"
do_install[noexec] = "1"

do_deploy() {
    cd ${WORKDIR}
    ar x ${UNPACKDIR}/${LCI_SFP_FILE} data.tar.xz
    tar --no-same-owner -xJf data.tar.xz -C ${WORKDIR}
    install -d ${DEPLOYDIR}
    install -m 0644 ${WORKDIR}/usr/local/natinst/share/lci/sfp.iso ${DEPLOYDIR}/sfp.iso
}
addtask deploy after do_compile

PACKAGES = ""
EXCLUDE_FROM_WORLD = "1"