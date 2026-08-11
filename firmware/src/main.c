#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/usb/usbd.h>

#define USB_CDC_ACM_NODE DT_ALIAS(usb)
#define USB_CDC_ACM_DEV DEVICE_DT_GET(USB_CDC_ACM_NODE)
static const struct device *usb = USB_CDC_ACM_DEV;

#if CONFIG_USB_SERIAL
#define USBD_VID 0x1234
#define USBD_PID 0x1234
#define USBD_MFR "PortableRadio"
#define USBD_PRO "PortableRadio"
USBD_DEVICE_DEFINE(usbd, USB_CDC_ACM_DEV, USBD_VID, USBD_PID);
USBD_DESC_LANG_DEFINE(usbd_lang);
USBD_DESC_STRING_DEFINE(usbd_mfr, USBD_MFR, USBD_DUT_STRING_MANUFACTURER);
USBD_DESC_STRING_DEFINE(usbd_pro, USBD_PRO, USBD_DUT_STRING_PRODUCT);
USBD_DESC_CONFIG_DEFINE(usbd_cnf_desc, "Default Configuration");
USBD_CONFIGURATION_DEFINE(usbd_cnf, 0, 250, &usbd_cnf_desc);
#endif

LOG_MODULE_REGISTER(PortableRadio, LOG_LEVEL_DBG);

int main() {
  LOG_INF("Portable LoRa - v0.1.0");

  int ret;

#if CONFIG_USB_SERIAL
  LOG_INF("Checking USB device...");
  if (!device_is_ready(usb)) {
    LOG_ERR("USB device is not ready");
    return 0;
  }
  LOG_INF("USB device ready!");

  LOG_INF("Adding USB descriptors...");
  ret = usbd_add_descriptor(&usbd, &usbd_lang);
  if (ret) {
    LOG_ERR("Failed to initialize language descriptor [%d]", ret);
    return 0;
  }
  ret = usbd_add_descriptor(&usbd, &usbd_mfr);
  if (ret) {
    LOG_ERR("Failed to initialize manufacturer descriptor [%d]", ret);
    return 0;
  }
  ret = usbd_add_descriptor(&usbd, &usbd_pro);
  if (ret) {
    LOG_ERR("Failed to initialize product descriptor [%d]", ret);
    return 0;
  }
  LOG_INF("USB descriptors added!");

  LOG_INF("Configuring USB speed and power...");
  ret = usbd_add_configuration(&usbd, USBD_SPEED_FS, &usbd_cnf);
  if (ret) {
    LOG_ERR("Failed to configure USB power/speed [%d]", ret);
    return 0;
  }
  LOG_INF("USB speed and power configured!");

  LOG_INF("Registering USB CDC ACM class...");
  ret = usbd_register_all_classes(&usbd, USBD_SPEED_FS, 1, NULL);
  if (ret) {
    LOG_ERR("failed to register CDC ACM class [%d]", ret);
    return 0;
  }
  LOG_INF("USB CDC ACM class registration complete!");

  LOG_INF("Initializing USB device...");
  ret = usbd_init(&usbd);
  if (ret) {
    LOG_ERR("USB device Initialization failed [%d]", ret);
    return 0;
  }
  LOG_INF("USB device Initialization done!");

  LOG_INF("Enabling USB device...");
  ret = usbd_enable(&usbd);
  if (ret) {
    LOG_ERR("Failed to enable USB device [%d]", ret);
    return 0;
  }
  LOG_INF("USB device enabled!");
#else
  LOG_INF("USB support is not enabled!");
#endif

  k_yield();
}
