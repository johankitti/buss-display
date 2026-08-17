#include "settings.h"
#include "config.h"
#include <Preferences.h>

Settings settings;

static Preferences prefs;

void settingsLoad() {
  prefs.begin("buss", true);
  settings.siteId = prefs.getUInt("siteId", DEFAULT_SITE_ID);
  String name = prefs.getString("name", DEFAULT_STATION_NAME);
  strlcpy(settings.stationName, name.c_str(), sizeof(settings.stationName));
  settings.direction = prefs.getUChar("dir", 0);
  settings.minMinutes = prefs.getUChar("minMin", DEFAULT_MIN_MINUTES);
  prefs.end();
}

void settingsSave() {
  prefs.begin("buss", false);
  prefs.putUInt("siteId", settings.siteId);
  prefs.putString("name", settings.stationName);
  prefs.putUChar("dir", settings.direction);
  prefs.putUChar("minMin", settings.minMinutes);
  prefs.end();
}
