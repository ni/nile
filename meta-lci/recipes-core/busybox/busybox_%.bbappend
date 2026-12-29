FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

# S39hostname.sh runs /bin/hostname.
SRC_URI:append:lci = " file://hostname.cfg"
