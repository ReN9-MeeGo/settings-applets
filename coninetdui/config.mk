# coninetdui, see ../target.mk
LIB := libconinetdui.so.0.0.1
PKG := libconinetdui0_0.150.1+0m7_armhf
UNITS_START := 0x4e08687c
UNITS_END := 0x4e0bd718
MOC_START := 0x4e0ba224
NAMESPACE := ConnUi
SONAME := libconinetdui.so.0
IMAGEBASE := 0x4e060000
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings -I$(I)/glib-2.0 -I$(SYSROOT)/usr/lib/glib-2.0/include -I$(I)/dbus-1.0 -I$(SYSROOT)/usr/lib/dbus-1.0/include
LDFLAGS := -Wl,--as-needed
