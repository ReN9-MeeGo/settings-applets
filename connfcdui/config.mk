# connfcdui, see ../target.mk
LIB := libconnfcdui.so.0.0.1
PKG := libconnfcdui0_0.59.4+0m7_armhf
UNITS_START := 0x1bb44
UNITS_END := 0x3b198
MOC_START := 0x37cd4
NAMESPACE := ConnUi
SONAME := libconnfcdui.so.0
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../conbtdui/src -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings
LDFLAGS := -Wl,--as-needed
