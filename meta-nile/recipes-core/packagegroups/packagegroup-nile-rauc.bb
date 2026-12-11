SUMMARY = "NILE RAUC support packages"

inherit packagegroup

RDEPENDS:${PN} += "\
    libubootenv-bin \
    rauc \
    "
