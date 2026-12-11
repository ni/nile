SUMMARY = "NI Linux Embedded development image"

IMAGE_FEATURES += "splash ssh-server-openssh package-management allow-empty-password allow-root-login empty-root-password post-install-logging tools-sdk tools-debug"

IMAGE_INSTALL = "\
    packagegroup-core-boot \
    packagegroup-core-full-cmdline \
    packagegroup-nile-dev \
    packagegroup-nile-ptests-core \
    ${CORE_IMAGE_EXTRA_INSTALL} \
    "

inherit core-image
