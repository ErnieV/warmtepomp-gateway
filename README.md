# Warmtepompgateway

Een voorstel voor een kleine gateway naast de warmtepomp. Bewoners kunnen op hun telefoon zien wat de pomp doet. Wie Homey Pro of Home Assistant heeft, kan dezelfde gegevens lokaal gebruiken. Met toestemming van de bewoner kan ook de leverancier een selectie van de metingen ontvangen voor service en diagnose.

De eerste verkenning richt zich op de **TEC RS07V/LF en RS11V/LF**, waarvoor de installatiehandleiding een aansluiting voor een wifi-module op A1/B1 toont. We willen uitzoeken of een ESP32-S3 met RS‑485 die aansluiting rechtstreeks kan gebruiken. Het exacte protocol, de registerlijst en de ondersteunde regelaarversies voor de proefinstallatie staan nog open. Dit is een onafhankelijk projectvoorstel in de verkenningsfase.

## Wat we willen uitproberen

- **Lokaal inzicht.** Op het thuisnetwerk een webpagina met begrijpelijke meetwaarden en storingen, ook bij internetuitval.
- **Eenvoudige installatie.** De klant verbindt de gateway via de telefoon met 2,4 GHz-wifi. De QR-code of het lokale adres brengt de klant daarna naar de statuspagina.
- **Integraties naar keuze.** Homey Pro en Home Assistant kunnen elk de sensoren van dezelfde gateway gebruiken.
- **Servicelogging op verzoek.** De leverancier kan metingen ontvangen die helpen bij diagnose. De bewoner kiest of de gateway de gegevens deelt en kan dit uitzetten.
- **Een kleine eerste proef.** Lees één bekende temperatuur uit en vergelijk die met het display van de warmtepomp. De eerste versie gebruikt uitsluitend leesopdrachten.

## Startdocumenten

| Document | Onderwerp |
| --- | --- |
| [Productideeën en voorwaarden](docs/product-en-integraties.md) | Webpagina, wifi-installatie, Homey, Home Assistant en servicelogging |
| [Hardware en communicatieprotocol](docs/hardware-en-protocol.md) | DIN-railmodule, vragen aan de leverancier en opties om het protocol vast te stellen |
| [Ontwikkelvolgorde en acceptatie](docs/ontwikkeling.md) | Eerste proef, controles en criteria voor een klantpilot |
| [Bijdragen](CONTRIBUTING.md) | Een vraag, correctie, voorstel of meetresultaat toevoegen |

**Voor de leverancier:** informatie over A1/B1, de wifi-module en de registerlijst helpt ons het meest. Ook ervaringen met verschillende regelaarversies of suggesties voor diagnosewaarden zijn welkom. Zie de [vragen over hardware en protocol](docs/hardware-en-protocol.md#vragen-aan-de-leverancier).
