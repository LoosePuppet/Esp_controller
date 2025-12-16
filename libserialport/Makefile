include $(TOPDIR)/rules.mk

PKG_NAME:=libserialport
PKG_RELEASE:=1
PKG_VERSION:=0.9.2
PKG_SOURCE_PROTO:=git
PKG_SOURCE_URL:=git://sigrok.org/libserialport
PKG_SOURCE_VERSION:=21b3dfe5f68c205be4086469335fd2fc2ce11ed2
PKG_FIZUP:=autoreconf


include $(INCLUDE_DIR)/package.mk

define Package/libserialport
  SECITON:=libs
  CATEGORY:=Libraries
  TITLE:=SerialPort
  URL:=https://sigrok.org/wiki/Libserialport
endef

define Package/libserialport/description
Library to allow easy access to serial ports
endef

define Build/Configure
	@cd $(PKG_BUILD_DIR); $(SH) ./autogen.sh
	$(call Build/Configure/Default)
endef

define Build/Compile
	$(call Build/Compile/Default)
	$(call Build/Compile/Default, DESTDIR="$(PKG_INSTALL_DIR)" install)
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/lib $(1)/usr/include
	$(CP) $(PKG_INSTALL_DIR)/usr/include/*.h $(1)/usr/include
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/*.so* $(1)/usr/lib
endef

define Package/libserialport/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/*.so* $(1)/usr/lib
endef

$(eval $(call BuildPackage,libserialport))
