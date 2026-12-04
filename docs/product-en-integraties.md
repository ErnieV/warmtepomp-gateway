# Productideeën en voorwaarden

Dit document beschrijft het beoogde gedrag. ESPHome is de eerste kandidaat voor de firmware. De proef bepaalt welke onderdelen daarmee haalbaar zijn en welke aanvullende ontwikkeling vragen.

## Lokale webpagina

De gateway biedt op het lokale netwerk een webpagina voor telefoon en desktop. De bewoner heeft daarvoor geen domoticahub of gebruikersaccount bij de leverancier nodig. De naam kan bijvoorbeeld `warmtepomp-1234.local` zijn. Toon ook het lokale IP-adres na de installatie als alternatief voor netwerken waar de apparaatnaam niet werkt.

- Toon de actuele bedrijfsstand, aanvoer- en retourtemperatuur, boilertemperatuur en eventuele storingscode, voor zover bevestigd voor het aangesloten model.
- Toon per status of de pomp bereikbaar is en hoe oud de laatste geldige uitlezing is. Bij communicatieverlies krijgt de klant een duidelijke melding.
- Lever alles wat nodig is om de pagina te openen mee met de firmware. Op hetzelfde lokale netwerk blijft de pagina dan werken bij uitval van internet.
- Begin met een statuspagina zonder bedienknoppen. Beoordeel instellingen wijzigen pas na verificatie van de registerdefinities en grenzen en na afspraken over wie mag schrijven.

ESPHome heeft een ingebouwde webserver voor een eerste proef. Voor een klantversie beoordelen we welke labels, eenheden en foutmeldingen op een mobiel scherm voldoende zijn. [ESPHome-webserver](https://esphome.io/components/web_server/)

## Wifi installeren en opnieuw instellen

1. De klant opent op zijn telefoon een tijdelijk, beveiligd wifi-netwerk van het kastje. Een QR-code op de behuizing kan de verbinding vereenvoudigen.
2. De installatiepagina laat de klant zijn 2,4 GHz-thuisnetwerk kiezen en het wachtwoord invoeren.
3. Na succesvolle verbinding verschijnt hoe de klant de lokale statuspagina kan terugvinden. Bij een verkeerd wachtwoord moet de klant opnieuw kunnen proberen.
4. Met een fysieke actie op de gateway kan de klant de wifi-instellingen opnieuw openen bij een routerwissel. Het installatiepunt is tijdelijk beschikbaar. De installatiestroom verdient een proef op Android en iOS.

Zoek een eenvoudige aanpak via het ESPHome-installatieportaal. Test een opzet waarbij de gateway na installatie ook zelfstandig doorwerkt als er geen Homey- of Home Assistant-client is. [ESPHome Captive Portal](https://esphome.io/components/captive_portal/) · [ESPHome Provisioning](https://esphome.io/components/provisioning/)

## Homey Pro en Home Assistant

Beide systemen krijgen dezelfde gevalideerde waarden, eenheden en beschikbaarheidsstatus uit één uitlezing door de gateway.

| Platform | Eerste koppeling om te proberen |
| --- | --- |
| Homey Pro | De lokale ESPHome-communityapp. Controleer of de gewenste sensoren bruikbaar zijn in Flows en Insights op de Homey-versies uit de pilot. |
| Home Assistant | De ingebouwde ESPHome-integratie via de lokale Native API. Controleer ontdekking, beschikbaarheid en sensor-eenheden. |
| Homey Pro en Home Assistant tegelijk | Test beide als gelijktijdige lokale lezers van dezelfde ESPHome-gateway. |

De geïntegreerde warmtepompregeling blijft op de warmtepomp zelf. Lokale statusweergave en optionele servicelogging werken ook wanneer beide platformen afwezig zijn. [ESPHome voor Homey](https://homey.app/en-gb/app/io.esphome/) · [ESPHome voor Home Assistant](https://www.home-assistant.io/integrations/esphome/) · [ESPHome Native API](https://esphome.io/components/api/)

## Optionele servicelogging

- De bewoner kiest of de gateway gegevens deelt. Uit- en weer inschakelen kan zonder de lokale pagina of koppelingen opnieuw in te stellen.
- De gateway stuurt via uitgaande HTTPS-verzoeken een afgesproken selectie meetwaarden naar een leveranciers-API. Gebruik een intrekbare sleutel per installatie. De API verzorgt opslag in SQL en toegang voor servicemedewerkers.
- Voorstel voor de eerste selectie is meettijd, installatie-ID, bedrijfsstand, aanvoer, retour, boilertemperatuur en storingsstatus, voor zover beschikbaar. Spreek bewaartermijn, toegang en meetfrequentie met de leverancier af.
- Uitval van internet of de leveranciers-API mag uitlezing, bediening op de warmtepomp zelf en de lokale pagina niet hinderen. Als terugvullen van meetgaten een eis wordt, voeg een begrensde lokale buffer met tijdstempels toe.
- Voor deze versie dient de cloudverbinding alleen voor het ontvangen van meetgegevens. Een afzonderlijke keuze is nodig voordat de leverancier op afstand iets zou mogen instellen.

[ESPHome HTTP Request](https://esphome.io/components/http_request/)
