# Ontwikkelvolgorde en acceptatie

## 1. Eén waarde betrouwbaar uitlezen

- [ ] Noteer het type van de binnenunit en de regelaar- en firmwareversie van de proefinstallatie.
- [ ] Bevestig A1/B1, het protocol, de seriële instellingen, het toesteladres en één leesregister. Gebruik een van de [protocolroutes](hardware-en-protocol.md#routes-om-het-protocol-vast-te-stellen).
- [ ] Lees bij voorkeur de boilertemperatuur of aanvoertemperatuur rechtstreeks uit. Vergelijk meerdere metingen met het pGDX-display, zowel in rust als tijdens een normale opwarmcyclus.
- [ ] Controleer dat de gateway een onderbroken bus herkenbaar meldt en na herstel weer een actuele waarde toont. De eerste proef stuurt uitsluitend leesopdrachten.

## 2. Het kastje lokaal bruikbaar maken

- [ ] Installeer de gateway met een telefoon zonder Homey en zonder Home Assistant. Controleer installatie op Android en iOS, herstel na een verkeerd wachtwoord en opnieuw instellen bij een routerwissel.
- [ ] Laat de pagina actuele waarden, eenheden, meetouderdom en communicatiestatus tonen. Controleer dezelfde pagina met het internet afgesloten en het lokale netwerk beschikbaar.
- [ ] Controleer Homey Pro en Home Assistant afzonderlijk en tegelijk. Wisselen of stoppen van de ene client mag de andere uitlezing niet onderbreken. Controleer ook een langdurige opstelling zonder API-client.

## 3. Servicelogging en een kleine klantpilot

- [ ] Spreek met de leverancier een kleine set diagnosewaarden, een opslagtermijn en toegang voor servicemedewerkers af.
- [ ] Controleer dat delen standaard uitstaat, dat de bewoner het kan aan- en uitzetten en dat een verlopen of ingetrokken sleutel de lokale statuspagina niet raakt.
- [ ] Laat de leveranciers-API tijdelijk wegvallen en controleer dat lokale metingen blijven binnenkomen. Controleer terugvullen na herstel als dat voor de pilot is afgesproken.
- [ ] Leg vast voor welke modellen en firmware de proef geslaagd is. Bespreek behuizing, voeding, antenneplaatsing en installatie-instructies voordat het kastje op meerdere adressen wordt ingezet.

## Besluiten die nog openstaan

- Welke regelaarversies behoren tot de eerste ondersteunde groep?
- Volstaat de ingebouwde ESPHome-webpagina voor de proef en hoe moet de latere klantpagina eruitzien?
- Welke lokale toestemming en authenticatie zijn nodig voor de statuspagina en de integraties?
- Welke data zijn nuttig voor de servicedienst en hoeveel geschiedenis wil de bewoner delen?
- Welke afspraken zijn nodig over onderhoud, firmware-updates en bijdragen als het project uitgroeit tot een product?
