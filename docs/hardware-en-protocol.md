# Hardware en communicatieprotocol

## Hardwarekandidaat

De **Waveshare ESP32-S3-RS485-CAN** is een kandidaat voor een eerste proef. Het kastje past op DIN-rail, heeft geïsoleerde RS‑485 en biedt 2,4 GHz-wifi. Voeding via 5 V USB‑C is praktisch voor de eerste proef. Voor een vaste opstelling ondersteunt de module ook een aparte 7–36 V DC-voeding. De fabrikant schrijft voor om één van beide voedingsingangen tegelijk te gebruiken.

| Uitvoering | Plaatsing om te beproeven |
| --- | --- |
| `32154`, ingebouwde antenne | Open DIN-rail of kunststof kast met goed wifi-bereik |
| `34781`, externe antenneaansluiting | Metalen kast, met de antenne buiten de kast |

De gateway heeft geen eigen display nodig voor de proef. De telefoon toont de statuspagina. Een uitvoering met een lokaal scherm of een eigen 3D-geprinte behuizing blijft een productoptie. [Waveshare-specificaties](https://docs.waveshare.com/ESP32-S3-RS485-CAN) · [Waveshare FAQ](https://docs.waveshare.com/ESP32-S3-RS485-CAN/FAQ)

## Wat we weten en wat nog openstaat

De installatiehandleiding voor **TEC RS07V/LF en RS11V/LF** vermeldt op gedrukte pagina's 23 en 26 dat de wifi-module op **A1/B1** van de binnenunit hoort. De handleiding noemt **A2/B2** voor het pGDX-display en **A+/B−** voor de verbinding tussen binnen- en buitenunit. De bedrading en regelaarversie van de proefinstallatie moeten nog ter plaatse worden bevestigd. [TEC-aansluittabel](https://sallandservice.nl/wp-content/uploads/RS07-11VLFInstallatiehandleidingLeverancier.pdf#page=24) · [Montage van de wifi-module](https://sallandservice.nl/wp-content/uploads/RS07-11VLFInstallatiehandleidingLeverancier.pdf#page=27)

Een publiek praktijkproject heeft een **RS07VLF** via een Modbus RTU-naar-TCP-gateway uitgelezen. Voor die opstelling is 9600 baud, 8 databits, even pariteit en 2 stopbits gepubliceerd. Dat is een hypothese voor de proef. Het blijft te verifiëren welke variant en welk protocol onze wifi-module en regelaar gebruiken. Ook de betekenis, leesbaarheid en schaal van de registers vragen verificatie per model en firmware. [RS07VLF-praktijkproject](https://github.com/stroeks3/tec_heatpump_modbus#-wifi-module-setup-required)

## Vragen aan de leverancier

- Is A1/B1 op de RS07V/LF en RS11V/LF een elektrisch RS‑485-kanaal en spreekt de wifi-module daarop Modbus RTU? Geldt dit voor alle revisies?
- Welke pinout, seriële instellingen, toesteladressen en weerstanden gebruikt de aansluiting? Welk apparaat start de berichten?
- Is er een vrij te delen registerlijst met functietype, adressering, datatypes, schaal, eenheid, enumwaarden en foutcodes? Welke gegevens verschillen per regelaar- of firmwareversie?
- Kan de reguliere wifi-module worden losgekoppeld voor een uitleesproef? Wat is het ondersteunde gedrag van de regelaar als de module ontbreekt?
- Welke waarden en meetfrequentie maken storingsdiagnose voor de servicedienst het meest bruikbaar? Is er een ondersteunde testregelaar of een simulator?

Een publieke verwijzing of een los, geanonimiseerd voorbeeld is al bruikbaar. Documentatie onder vertrouwelijkheid blijft buiten deze repo.

## Routes om het protocol vast te stellen

1. **Leveranciersdocumentatie of een referentieopstelling.** Gebruik het schema en de registerlijst voor de exacte regelaar en firmware. Lees één gedocumenteerd register en vergelijk het met het pGDX-display.
2. **Passief meeluisteren naast de bestaande wifi-module.** Dit is een optie als documentatie ontbreekt of als we de beschreven instellingen willen controleren. Gebruik op een bevestigde RS‑485-bus een korte, parallelle aftakking bij A1/B1. De bestaande wifi-module blijft aangesloten. De extra ontvanger blijft elektrisch geïsoleerd en uitsluitend in ontvangstand, ook bij opstarten of reset. De aftakking voegt geen extra terminatieweerstand toe. Maak de installatie spanningsloos voordat de laagspanningsbedrading wordt aangepast en gebruik een aparte voeding voor de ontvanger. [Modbus Serial Line-specificatie](https://www.modbus.org/file/secure/modbusoverserial.pdf) · [Waveshare FAQ](https://docs.waveshare.com/ESP32-S3-RS485-CAN/FAQ)
3. **Rechtstreeks lezen met de wifi-module los.** Pas dit toe als de interface en ten minste één leesopdracht voldoende bevestigd zijn. Op een gewone Modbus RTU-bus is er één aanvrager. Zorg dat de ESP32 die rol alleen overneemt nadat de bestaande aanvrager is losgekoppeld. Herstel de oorspronkelijke aansluiting na de proef als die nog nodig is.

Bij passief meeluisteren zijn alleen de berichten zichtbaar die al op de bus verschijnen. Een serie frames met geldige Modbus-CRC bevestigt de framing. Vergelijk de opgevraagde adressen en waarden vervolgens met bekende bedrijfsstanden en displaywaarden. De eerste actieve proef hoeft slechts één bevestigd register te lezen. Registreer voor elk bevestigd gegeven de model- en firmwarevariant, functiecode, adresbasis, datatype, schaal, eenheid en herkomst. [Modbus Application Protocol](https://www.modbus.org/file/secure/modbusprotocolspecification.pdf)
