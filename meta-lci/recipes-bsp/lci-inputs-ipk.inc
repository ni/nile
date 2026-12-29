# Fetches one LCI build-input IPK (LCI_IPK) from a pinned ni-lci feed build.
LICENSE = "CLOSED"

COMPATIBLE_MACHINE = "lci"
PACKAGE_ARCH = "${MACHINE_ARCH}"
INHIBIT_DEFAULT_DEPS = "1"
# ar (unpack the .ipk) and xz (its data.tar.xz payload).
DEPENDS = "binutils-native xz-native"

# Bump LCI_INPUTS_VER and the checksums together with NILE_LCI_FEED_VER when the
# feed advances; the IPK version tracks the ni-central lci-legacy-artifacts build.
LCI_INPUTS_VER ?= "27.0.0.31-0+d31"
LCI_INPUTS_ARCH ?= "cortexa9t2hf-neon"
NILE_LCI_FEED_BASE ?= "http://argohttp.natinst.com/ni/linuxpkg/feeds/ipk/ni-l/ni-lci"
NILE_LCI_FEED_MAJOR ?= "27.0.0"

LCI_INPUTS_SHA256[lci-boot-inputs-vb8012] ?= "d11c463bdf9f639eb5980b7bdd1966752972e83374aa6a7d1b8296a0160bcd16"
LCI_INPUTS_SHA256[lci-boot-inputs-vb8034] ?= "0c1e0bc5665684a83b16157498ce26e6d25531608119dcd463e387e1d84fb737"
LCI_INPUTS_SHA256[lci-boot-inputs-vb8054] ?= "16bf88ffd33f4bb723ec38b9d5b2958d6f913f958ce0f6809bc09b118bfea499"
LCI_INPUTS_SHA256[lci-sfp-vb] ?= "bb9c7a36ef2a34488a69dce704e922f6e4e08230f21c4993e3c0d2599a3cc1a3"
LCI_INPUTS_SHA256[lci-sfp-adp] ?= "b6594192c78121e4f26463846dcd461ecbbb9ce9514852237a982aadf0852f53"

LCI_IPK_FILE = "${LCI_IPK}_${LCI_INPUTS_VER}_${LCI_INPUTS_ARCH}.ipk"
SRC_URI = "${NILE_LCI_FEED_BASE}/${NILE_LCI_FEED_MAJOR}/${LCI_INPUTS_VER}/inline/${LCI_IPK_FILE};unpack=0"
SRC_URI[sha256sum] = "${@d.getVarFlag('LCI_INPUTS_SHA256', d.getVar('LCI_IPK')) or ''}"

do_configure[noexec] = "1"
do_compile[noexec] = "1"

# The IPK is an ar archive (debian-binary, control.tar.gz, data.tar.xz).
lci_extract_ipk() {
    cd ${WORKDIR}
    ar x ${UNPACKDIR}/${LCI_IPK_FILE} data.tar.xz
    tar --no-same-owner -xJf data.tar.xz -C ${WORKDIR}
}

PACKAGES = ""
EXCLUDE_FROM_WORLD = "1"
