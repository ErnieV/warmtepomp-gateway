# Toegang voor onderhoud

## GitHub

De publieke repository staat onder **ErnieV/warmtepomp-gateway** op GitHub. Lezen kan zonder aanmelding. Voor issues en pull requests is een GitHub-account nodig. Externe bijdragers kunnen een fork gebruiken. Rechtstreeks pushen naar deze repository vraagt schrijfrechten van een beheerder.

Gebruik GitHub CLI (`gh`) voor beheer en Git over HTTPS. Aanmelden kan met `gh auth login --hostname github.com --web`. Git kan de CLI-authenticatie gebruiken via `gh auth setup-git --hostname github.com`. Controleer toegang en zichtbaarheid met:

```bash
gh api repos/ErnieV/warmtepomp-gateway --jq '{repo: .full_name, zichtbaarheid: .visibility, issues: .has_issues}'
```

Voor een geautomatiseerde sessie kan `GH_TOKEN` uit een secret store worden geïnjecteerd. Gebruik alleen de benodigde repositoryrechten. Voor het pushen van inhoud is dat schrijfrecht op Contents, voor issuebeheer schrijfrecht op Issues. Een afzonderlijk token kan via GitHub-instellingen voor ontwikkelaars worden aangemaakt, vernieuwd of ingetrokken. Bewaar tokens in de systeemsleutelhanger of secret store en laat ze buiten Git.

Toegangsroute voor het laatst bevestigd op 4 december 2026. Er zijn voor dit project nog geen accounts of sleutels voor leverancierslogging uitgegeven.
