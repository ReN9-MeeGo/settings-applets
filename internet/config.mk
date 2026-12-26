# internet, see ../target.mk
LIB := libinternetapplet.so
PKG := conn-dui-settings-inet_0.150.1+0m7_armhf
UNITS_START := 0xd670
UNITS_END := 0x14a7c
MOC_START := 0x140c0
NAMESPACE := ConnUi
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../coninetdui/src -I$(CURDIR)/../datacounterdialog/src -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings -I$(I)/glib-2.0 -I$(I)/../lib/glib-2.0/include
LDFLAGS := -Wl,--as-needed
