# nfc, see ../target.mk
LIB := libnfcapplet.so
PKG := conn-dui-settings-nfc_0.59.4+0m7_armhf
UNITS_START := 0x5014
UNITS_END := 0x5cfc
MOC_START := 0x5ad8
NAMESPACE := ConnUi
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../connfcdui/src -I$(CURDIR)/../conbtdui/src -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings
LDFLAGS := -Wl,--as-needed
