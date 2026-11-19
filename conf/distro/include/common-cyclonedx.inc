INHERIT += "cyclonedx-export"

CYCLONEDX_IMAGE_TYPE = "operating-system"
CYCLONEDX_IMAGE_VERSION = "${PV}"
CYCLONEDX_IMAGE_VENDOR = "phytec"
CYCLONEDX_IMAGE_ADD_CPE_AND_PURL = "1"
CYCLONEDX_ADD_LAYER_REFERENCES = "1"
CYCLONEDX_ADD_COMPONENT_SOURCE_REFERENCES = "1"

python () {
    recipes = (d.getVar('CYCLONEDX_EXTRA_RUNTIME_RECIPES') or '').split()
    deps = ' '.join('%s:do_populate_cyclonedx' % recipe for recipe in recipes)
    d.appendVarFlag('do_rootfs', 'depends', ' ' + deps)
}
