SUMMARY = "NI Linux Embedded development image"

IMAGE_FEATURES += "splash ssh-server-openssh package-management debug-tweaks tools-sdk tools-debug"

IMAGE_INSTALL = "\
    packagegroup-core-boot \
    packagegroup-core-full-cmdline \
    packagegroup-nile-ptests-core \
    ${CORE_IMAGE_EXTRA_INSTALL} \
    python3 \
    valgrind \
    devmem2 \
    tcpdump \
    "

# A/B update tooling for IBA boards using conf/machine/include/iba.inc. kula
# gets these below until it moves to the same layout.
IMAGE_INSTALL:append:iba = " libubootenv-bin"
IMAGE_INSTALL:append:iba = " rauc"

IMAGE_INSTALL:append:kula = " host-arm-net-mod"
IMAGE_INSTALL:append:kula = " libubootenv-bin"
IMAGE_INSTALL:append:kula = " rauc"
IMAGE_INSTALL:append:kula = " host-arm-dma-mod"
IMAGE_INSTALL:append:kula = " host-arm-dma-user"

inherit core-image
