#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(PortableRadio, LOG_LEVEL_DBG);

int main() {
  LOG_INF("Portable LoRa - v0.1.0");
  k_yield();
}
