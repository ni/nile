require qemu-xilinx-8.2.inc

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append:class-nativesdk:qemu-xilinx-8-2 = " file://0001-qemu-xilinx-sched-attr-glibc-version.patch"
