# datacounterdialog, see ../target.mk
LIB := libdatacounterdialog.so.1.0.0
PKG := libdatacounterdialog0_0.58.0-2+0m8_armhf
UNITS_START := 0xd93c
UNITS_END := 0x27744
MOC_START := 0x263a0
SHARED := ../common-cellular
SONAME := libdatacounterdialog.so.1
EXTRA := datacounters
AFTER_storageif := datacounters
