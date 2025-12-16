include $(TOPDIR)/rules.mk

PKG_NAME:=Esp_serial
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

define Package/Esp_serial
	CATEGORY:=Base system
	TITLE:=Esp serial
	DEPENDS:=+libserialport +ubus +ubox +libblobmsg-json +cJSON
endef

define Package/Esp_serial/description
Program providing ubus interface to send commands to esp controller connected with USB
endef

define Package/Esp_serial/install
	$(INSTALL_DIR) $(1)/usr/bin $(1)/etc/init.d
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/esp_ubus $(1)/usr/bin
	$(INSTALL_BIN) ./files/esp.init $(1)/etc/init.d/esp
endef

$(eval $(call BuildPackage,Esp_serial))
