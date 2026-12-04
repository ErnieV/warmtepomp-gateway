# Proeffirmware voor Matter over wifi

Deze tijdelijke proef beantwoordt één vraag. Kan hetzelfde ESP32-S3-kastje twee temperatuursensoren tegelijk zichtbaar en actueel houden in Homey Pro en Home Assistant? De firmware gebruikt testwaarden. De proefopstelling bestaat uit het kastje, USB-voeding en het lokale wifinetwerk.

## Bouwen

Gebruik Arduino CLI en Espressif Arduino-ESP32 `4.0.0`. Voer de commando’s uit vanuit de hoofdmap van de repository. De instellingen hieronder zijn voor de Waveshare ESP32-S3-RS485-CAN (U) met 16 MB flash en 8 MB OPI-PSRAM.

```sh
arduino-cli core install esp32:esp32@4.0.0 \
  --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli compile \
  --fqbn esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=matter_8MB,USBMode=hwcdc,CDCOnBoot=cdc \
  --export-binaries proeven/matter_wifi_proef
```

Gebruik voor het flashen een voor de proef beschikbaar bord. De USB-terminal op 115200 baud toont de eerste koppelcode en daarna per stap de actuele testwaarden. Gebruik de koppelcode lokaal tijdens de proef.

## Uitvoeren

1. Koppel het kastje met zijn eerste koppelcode via de Home Assistant Companion-app. Controleer of beide sensoren verschijnen en de waarden veranderen.
2. Ga in Home Assistant naar **Instellingen → Connectiviteit → Matter → Apparaten**. Open het proefapparaat en kies **Apparaat delen** (*Share device*). Voeg met de nieuwe deelcode of QR-code hetzelfde kastje toe als Matter-apparaat in Homey Pro. Open de beide apparaatpagina’s naast elkaar.
3. Noteer de namen en eenheden die elk platform werkelijk toont. De firmware gebruikt de standaard Matter-tags voor kanaal 1 en 2. Gebruik de waarden hieronder om de sensoren te herkennen.
4. Observeer één hele cyclus met beide platforms tegelijk gekoppeld. Noteer naast de uitkomst ook het bordtype, de firmwareversie en de Homey- en Home Assistant-versies. De proef slaagt als beide platforms elke wijziging bij de juiste sensor tonen.

| Stap | Kanaal 1 (aanvoer) | Kanaal 2 (retour) |
| --- | ---: | ---: |
| 1 | 31,5 °C | 25,0 °C |
| 2 | 36,0 °C | 25,0 °C |
| 3 | 36,0 °C | 29,5 °C |
| 4 | 31,5 °C | 29,5 °C |

Elke stap duurt 30 seconden. Daarna begint de cyclus opnieuw.

[Proefticket](https://github.com/ErnieV/warmtepomp-gateway/issues/13) · [Home Assistant Matter](https://www.home-assistant.io/integrations/matter/) · [Matter-apparaat toevoegen aan Homey](https://support.homey.app/hc/en-us/articles/9075551662108-Add-a-Matter-device-to-Homey) · [Waveshare-specificaties](https://docs.waveshare.com/ESP32-S3-RS485-CAN)
