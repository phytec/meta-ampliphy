DISTRO_FEATURES += "preempt-rt"

# Features enabled by virtualization can have potential negative impact on RT latencies.
DISTRO_FEATURES:remove:am57xx = "virtualization"
DISTRO_FEATURES:remove:k3 = "virtualization"
