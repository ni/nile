# VB80X4 platform with the VB-8054 master FPGA: VB-8054 and ADP5490.
LCI_FAMILY = "vb8054"
# lci_fsbl has no VB-8054 variant; VB-8054 is a VB80X4 board like the VB-8034.
LCI_FSBL = "VB8034_fsbl"
LCI_FIT_BITSTREAM = "vb8054_master_synth.bit.bin"

require conf/machine/include/lci.inc
