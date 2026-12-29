SUMMARY = "LCI runtime startup"
LICENSE = "CLOSED"

# Starts the machine family's daemon with the machine's gadget defaults.
PACKAGE_ARCH = "${MACHINE_ARCH}"
LCI_DAEMON = "/usr/local/natinst/bin/${LCI_FAMILY}Daemon"

SRC_URI = "file://lci-runtime.init \
           file://lci-runtime.service \
           file://lci-runtime-prepare \
           file://90-lci-runtime.rules \
           file://91-lci-watchdog.rules \
           "

inherit update-rc.d systemd
INITSCRIPT_NAME = "lci-runtime"
INITSCRIPT_PARAMS = "start 27 5 . stop 90 0 1 6 ."
SYSTEMD_SERVICE:${PN} = "lci-runtime.service"

# The feed packages don't declare the daemon's need for avahi-daemon.
RDEPENDS:${PN} = "kernel-module-g-lci kernel-module-usb-f-hid-bulk avahi-daemon"
# The daemon reports the IPv6 addresses in the device info.
RDEPENDS:${PN} += "kernel-module-ipv6"

LCI_RUNTIME_SUBST = "-e 's|@LIBEXECDIR@|${libexecdir}/${BPN}|' -e 's|@LCI_DAEMON@|${LCI_DAEMON}|' \
    -e 's|@LCI_GADGET_MANUFACTURER@|${LCI_GADGET_MANUFACTURER}|'"

do_install() {
    install -d ${D}${libexecdir}/${BPN} ${D}${sysconfdir}/init.d ${D}${systemd_system_unitdir} \
        ${D}${sysconfdir}/udev/rules.d
    sed ${LCI_RUNTIME_SUBST} ${UNPACKDIR}/lci-runtime-prepare > ${D}${libexecdir}/${BPN}/lci-runtime-prepare
    chmod 0755 ${D}${libexecdir}/${BPN}/lci-runtime-prepare
    sed ${LCI_RUNTIME_SUBST} ${UNPACKDIR}/lci-runtime.init > ${D}${sysconfdir}/init.d/lci-runtime
    chmod 0755 ${D}${sysconfdir}/init.d/lci-runtime
    sed ${LCI_RUNTIME_SUBST} ${UNPACKDIR}/lci-runtime.service \
        > ${D}${systemd_system_unitdir}/lci-runtime.service
    install -m 0644 ${UNPACKDIR}/90-lci-runtime.rules ${UNPACKDIR}/91-lci-watchdog.rules \
        ${D}${sysconfdir}/udev/rules.d/
}

# Separate so dev images can leave the daemon's watchdog unarmed for debugging.
PACKAGES =+ "${PN}-watchdog"
FILES:${PN}-watchdog = "${sysconfdir}/udev/rules.d/91-lci-watchdog.rules"
RDEPENDS:${PN}-watchdog = "${PN}"

FILES:${PN} += "${sysconfdir}/init.d/lci-runtime ${systemd_system_unitdir}/lci-runtime.service \
    ${sysconfdir}/udev/rules.d/90-lci-runtime.rules"
