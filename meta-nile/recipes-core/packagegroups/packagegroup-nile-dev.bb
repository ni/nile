SUMMARY = "NILE development support packages"

inherit packagegroup

RDEPENDS:${PN} += "\
    btrfs-tools \
    devmem2 \
    python3 \
    tcpdump \
    valgrind \
    "
