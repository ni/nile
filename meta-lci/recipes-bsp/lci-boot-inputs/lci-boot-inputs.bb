SUMMARY = "LCI boot build-time hardware inputs from the ni-lci feed"
DESCRIPTION = "FSBL ELF and FIT FPGA bitstream for the LCI boot chain."

LCI_IPK = "lci-boot-inputs-${LCI_FAMILY}"
require recipes-bsp/lci-inputs-ipk.inc

LCI_BOOT_INPUTS_DIR = "${datadir}/lci-boot-inputs"

do_install() {
    lci_extract_ipk
    install -d ${D}${LCI_BOOT_INPUTS_DIR}
    install -m 0644 ${WORKDIR}/usr/local/natinst/share/lci-boot-inputs/* ${D}${LCI_BOOT_INPUTS_DIR}/
}

SYSROOT_DIRS += "${LCI_BOOT_INPUTS_DIR}"
