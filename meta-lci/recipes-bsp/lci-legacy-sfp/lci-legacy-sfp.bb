SUMMARY = "LCI SFP CD-ROM image for the update bundle"
DESCRIPTION = "sfp.iso from the lci-sfp package in the ni-lci feed."

LCI_IPK = "lci-sfp-${LCI_SFP}"
require recipes-bsp/lci-inputs-ipk.inc

inherit deploy

do_install[noexec] = "1"

do_deploy() {
    lci_extract_ipk
    install -d ${DEPLOYDIR}
    install -m 0644 ${WORKDIR}/usr/local/natinst/share/lci/sfp.iso ${DEPLOYDIR}/sfp.iso
}
addtask deploy after do_compile
