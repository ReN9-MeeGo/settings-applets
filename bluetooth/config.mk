# bluetooth, see ../target.mk
LIB := libbluetoothapplet.so
PKG := conn-dui-settings-bt_0.153.1+0m8_armhf
UNITS_START := 0x9d64
UNITS_END := 0xdcec
MOC_START := 0xd75c
NAMESPACE := ConnUi
XFLAGS := -fno-exceptions
XINC = -I$(CURDIR)/../conbtdui/src -I$(CURDIR)/../conndui/src -I$(I)/conndui -I$(I)/connsettings
LDFLAGS := -Wl,--as-needed
