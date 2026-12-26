# conbtdui, see ../target.mk
LIB := libconbtdui.so.0.0.1
PKG := libconbtdui0_0.153.1+0m8_armhf
UNITS_START := 0x4dff6fd4
UNITS_END := 0x4e0406e0
MOC_START := 0x4e03ad14
NAMESPACE := ConnUi
SONAME := libconbtdui.so.0
IMAGEBASE := 0x4dfc8000
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings
XDEFS := '-DM_LIBRARY_NAME="libconbtdui"'
LDFLAGS := -Wl,--as-needed
