# conndui, see ../target.mk
LIB := libconndui.so.0.0.1
PKG := libconndui0_0.129.2+0m7_armhf
UNITS_START := 0x4e1a1848
UNITS_END := 0x4e1c21e4
MOC_START := 0x4e1bfda4
NAMESPACE := ConnUi
SONAME := libconndui.so.0
IMAGEBASE := 0x4e188000
SDKHDRS = $(I)/conndui
XINC = -I$(I)/connsettings -I$(Q)/QtVersit -I$(I)/dbus-1.0 -I$(SYSROOT)/usr/lib/dbus-1.0/include -I$(I)/glib-2.0 \
       -I$(SYSROOT)/usr/lib/glib-2.0/include
XFLAGS := -fno-exceptions -fvisibility=hidden -fvisibility-inlines-hidden
XDEFS := -DCONNDUICOMMON_LIBRARY
EXPORT := CONNDUICOMMON_EXPORT
LDFLAGS := -Wl,--as-needed
