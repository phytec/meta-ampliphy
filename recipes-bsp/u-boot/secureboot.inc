# Loaded from the u-boot bbappends only when secureboot is in
# DISTRO_FEATURES, so everything here applies unconditionally.
# FILESEXTRAPATHS is set by the including bbappend.

inherit u-boot-dts-pubkeynode
inherit uboot-extra-env

UBOOT_DISABLE_CONSOLE ?= "0"

SRC_URI:append = " \
    file://deselect-commands.cfg \
    file://default-env.cfg \
    file://bootcommand.cfg \
    ${@bb.utils.contains('UBOOT_SIGN_ENABLE','1','file://fitimage.cfg', '', d)} \
    ${@oe.utils.conditional('UBOOT_DISABLE_CONSOLE', '1', 'file://disable-console.cfg', '', d)} \
"

SRC_URI:append:mx8m-generic-bsp = " \
    file://hab.cfg \
"
SRC_URI:append:mx9-generic-bsp = " \
    file://ahab.cfg \
"

# binman (nxp-imx8mcst) signs flash.bin with cst using the HABv4 keys below.
DEPENDS:append:mx8m-mainline-bsp = " imx-cst-native"
do_compile:prepend:mx8m-mainline-bsp() {
    export SRK_TABLE="${BOOTLOADER_SIGN_SRKFUSE_PATH}"
    export CSF_KEY="${BOOTLOADER_SIGN_CSF_PATH}"
    export IMG_KEY="${BOOTLOADER_SIGN_IMG_PATH}"
}

# WORKAROUND: u-boot.dtb already has the FIT keys; concat_dtb would
# break flash.bin. Drop once securiphy signs the kernel FIT with
# FIT_KERNEL_SIGN_ENABLE instead of UBOOT_SIGN_ENABLE.
concat_dtb:mx8m-mainline-bsp() {
    :
}

# default-env.cfg enables ENV_WRITEABLE_LIST, which rejects any variable
# imported from the stored environment unless it is marked writeable in
# CFG_ENV_FLAGS_LIST_STATIC.
# Comma-separated <name>:<flags> entries, no spaces.
UBOOT_ENV_FLAGS_LIST_STATIC ?= "BOOT_ORDER:sw,BOOT_system0_LEFT:dw,BOOT_system1_LEFT:dw"

EXTRA_OEMAKE:append:k3 = ' KCFLAGS=-DCFG_ENV_FLAGS_LIST_STATIC=\\\"${UBOOT_ENV_FLAGS_LIST_STATIC}\\\"'
EXTRA_OEMAKE:append:mx8m-generic-bsp = ' KCFLAGS=-DCFG_ENV_FLAGS_LIST_STATIC=\\\"${UBOOT_ENV_FLAGS_LIST_STATIC}\\\"'

set_fitimage_key() {
    cp "${FITIMAGE_PUBKEY_SIGNATURE_PATH}" "${S}/arch/arm/dts/"
}

python do_patch:append () {
    if d.getVar("UBOOT_SIGN_ENABLE") == "1":
        bb.build.exec_func("set_fitimage_key", d)
}

do_uboot_assemble_fitimage:prepend () {
    if echo "${UBOOT_SIGN_KEYDIR}" | grep -q "pkcs11:"; then
        setup_pkcs11_env
    fi
}

python do_env:append() {
    env_add(d, "silent", "1")

    fit_overlay = d.getVar("FIT_OVERLAY")
    fit_conf_prefix = d.getVar("FIT_CONF_PREFIX") or "conf-"
    if fit_overlay:
        env_add(d, "fit_overlay_conf", '#'.join([fit_conf_prefix + e for e in fit_overlay.split()]))
}
