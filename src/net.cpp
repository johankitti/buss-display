#include "net.h"
#include "config.h"

#include <WiFi.h>
#include <WiFiManager.h>
#include <esp_wifi.h>

// Are Wi-Fi credentials stored in NVS? (esp_wifi is up once WiFi.mode() ran.)
static bool hasSavedCreds() {
  wifi_config_t conf;
  if (esp_wifi_get_config(WIFI_IF_STA, &conf) != ESP_OK) return false;
  return conf.sta.ssid[0] != 0;
}

// Patiently try the SAVED network for up to timeoutMs. The driver keeps
// retrying in the background, so a router that comes up partway through the
// window still gets picked up.
static bool connectSaved(uint32_t timeoutMs) {
  netShowStatus("wifi...", nullptr);
  Serial.printf("[net] connecting to saved network (up to %lus)\n",
                (unsigned long)(timeoutMs / 1000));
  WiFi.begin();  // no args -> use credentials stored in NVS
  uint32_t start = millis();
  while (millis() - start < timeoutMs) {
    if (WiFi.status() == WL_CONNECTED) return true;
    delay(250);
  }
  return WiFi.status() == WL_CONNECTED;
}

// Open the setup portal (with a timeout) so a new/changed network can be
// provisioned from a phone. Returns true if we ended up connected.
static bool runPortal() {
  WiFiManager wm;
  wm.setConfigPortalTimeout(NET_PORTAL_TIMEOUT_SEC);
  wm.setAPCallback([](WiFiManager *) {
    static String ip;
    ip = WiFi.softAPIP().toString();
    netShowStatus("join " AP_SETUP_SSID, ip.c_str());
    Serial.printf("[net] setup AP '%s' open at http://%s\n", AP_SETUP_SSID,
                  ip.c_str());
  });
  bool ok = wm.startConfigPortal(AP_SETUP_SSID);
  return ok && WiFi.status() == WL_CONNECTED;
}

bool netStart() {
  WiFi.persistent(true);
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);

  // Cycle until connected: retry the saved network patiently, then offer the
  // portal (with a timeout), then retry the saved network again.
  for (;;) {
    if (hasSavedCreds() && connectSaved(NET_CONNECT_TIMEOUT_MS)) break;
    Serial.println("[net] not connected — opening setup portal");
    if (runPortal()) break;
    Serial.println("[net] portal timed out — retrying saved network");
  }
  Serial.printf("[net] IP %s\n", WiFi.localIP().toString().c_str());
  return true;
}
