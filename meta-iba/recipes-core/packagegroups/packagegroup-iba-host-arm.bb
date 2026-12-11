SUMMARY = "IBA Host ARM Software Support"

inherit packagegroup

RDEPENDS:${PN} += "\
    host-arm-net-mod \
    host-arm-dma-mod \
    host-arm-dma-user \
    "
