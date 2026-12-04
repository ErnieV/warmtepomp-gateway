#include <Arduino.h>
#include <Matter.h>
#include <MatterTags.h>
#include <esp_random.h>

#if !CONFIG_ENABLE_CHIPOBLE
#error Deze ESP32-S3-proef gebruikt Bluetooth LE voor de eerste Matter-koppeling.
#endif

MatterTemperatureSensor aanvoer;
MatterTemperatureSensor retour;

struct Meetpaar {
  double aanvoer;
  double retour;
};

// Wijzig slechts één sensor per overgang, ook bij het terugkeren naar stap 1.
constexpr Meetpaar stappen[] = {{31.5, 25.0}, {36.0, 25.0}, {36.0, 29.5}, {31.5, 29.5}};
constexpr uint32_t stapduurMs = 30000;
constexpr uint32_t koppelcodeIntervalMs = 10000;

void setup() {
  Serial.begin(115200);
  Matter.selectNetwork(MATTER_NETWORK_WIFI);
  Matter.setDeviceName("Warmtepomp Matter-proef");
  Matter.setProductName("Warmtepomp Matter-proef");

  const uint32_t proefcode = 12000000 + esp_random() % 8000000;
  if (!Matter.setSetupPasscode(proefcode) || !aanvoer.begin(stappen[0].aanvoer) || !retour.begin(stappen[0].retour)
      || !aanvoer.setTagList({MatterTags::Number::One}) || !retour.setTagList({MatterTags::Number::Two})) {
    Serial.println("Proef kon de Matter-temperatuursensoren niet initialiseren.");
    return;
  }
  Matter.begin();
}

void loop() {
  static uint32_t laatsteCode = 0;
  static uint32_t laatsteStap = 0;
  static bool gestart = false;
  static size_t stap = 0;

  if (Matter.isStackStarted()) {
    const uint32_t nu = millis();
    if (!Matter.isDeviceCommissioned()) {
      if (laatsteCode == 0 || nu - laatsteCode >= koppelcodeIntervalMs) {
        Serial.printf("Lokale Matter-koppelcode: %s\n", Matter.getManualPairingCode().c_str());
        laatsteCode = nu;
      }
    } else if (!gestart || nu - laatsteStap >= stapduurMs) {
      if (gestart) {
        stap = (stap + 1) % (sizeof(stappen) / sizeof(stappen[0]));
      }
      const bool aanvoerOk = aanvoer.setTemperature(stappen[stap].aanvoer);
      const bool retourOk = retour.setTemperature(stappen[stap].retour);
      Serial.printf("Stap %u | kanaal 1 (aanvoer) %.1f C | kanaal 2 (retour) %.1f C | update %s\n",
                    static_cast<unsigned>(stap + 1), aanvoer.getTemperature(), retour.getTemperature(),
                    aanvoerOk && retourOk ? "OK" : "FOUT");
      gestart = true;
      laatsteStap = nu;
    }
  }
  delay(100);
}
