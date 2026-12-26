# conwlandui, see ../target.mk
LIB := libconwlandui.so.0.1.0
PKG := conn-dui-settings-wlan_0.119.1+0m8_armhf
UNITS_START := 0x2067c
UNITS_END := 0x52f14
MOC_START := 0x50cbc
NAMESPACE := ConnUi
SONAME := libconwlandui.so.0
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../coninetdui/src -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings
