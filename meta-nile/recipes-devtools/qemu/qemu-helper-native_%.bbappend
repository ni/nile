# qemu-helper-native shares its native sysroot across targets that can select
# different qemu-native providers; clear it before each staging pass.
do_prepare_recipe_sysroot[cleandirs] = "${RECIPE_SYSROOT_NATIVE}"
do_addto_recipe_sysroot[cleandirs] = "${RECIPE_SYSROOT_NATIVE}"
