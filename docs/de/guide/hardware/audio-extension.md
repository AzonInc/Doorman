---
description: Audio Erweiterungs Board für den Doorman S3
---

# Audio Erweiterungs Board

<div style="display: flex; flex-direction: row; flex-wrap: wrap; justify-content: space-between; gap: 20px;align-items: center;" markdown>
   <div style="min-width:260px;flex: 1 1 260px;" markdown>

Dieses Erweiterungsboard soll deinen Doorman S3 um vollständige Audio Unterstützung ergänzen, sodass du über den Bus der Gegensprechanlage sowohl mithören als auch sprechen kannst.

Das Board basiert auf dem Audio-Codec [ES8311](http://www.everest-semi.com/pdf/ES8311%20PB.pdf), der die Analog-Digital- und Digital-Analog-Wandlung übernimmt und für Zwei-Wege-Audio mit Echounterdrückung vorgesehen ist.

   </div>
   <div style="min-width: 185px;max-width:200px;flex: 1 1 185px;" markdown>
        <img style="" src="/audio-extension-alt.png">
   </div>
</div>

::: warning IN ENTWICKLUNG
Die Audio Erweiterung ist noch nicht fertig. Die Audioausgabe ist aktuell zu schwach, weil nur etwa die Hälfte des Signals auf dem Bus ankommt. Den Stand der einzelnen Revisionen findest du im [Changelog](/changelog/extension-audio) (Englisch).
:::

::: danger EINSCHRÄNKUNGEN
Der Anschluss für Erweiterungsboards wurde mit Revision `2.0.0` des Doorman Core Boards eingeführt und ist auf früheren Versionen leider nicht vorhanden. Um Erweiterungsboards anzuschließen, benötigst du ein Doorman Core Board der Revision `2.x.x`.
:::

## Hilf mit, die Audio Erweiterung fertigzustellen {#campaign}

Mehrere Board-Revisionen haben das Audio-Problem nicht gelöst. Analoges Audio auf einer Leitung, die gleichzeitig Strom und Daten überträgt, übersteigt mein eigenes Fachwissen. Deshalb möchte ich professionelle Analog- und Audio-Entwickler hinzuziehen. Eine GoFundMe-Kampagne soll das möglich machen.

<AudioCampaign />

**Wofür das Geld verwendet wird**
- Analog- und Audio-Spezialisten für die Fehleranalyse und eine überarbeitete Schaltung
- Prototypen, Bauteile und Bestückung
- Tests an echten Gegensprechanlagen und Messtechnik
- Gebühren und eine Reserve

**Was du vor einer Spende wissen solltest**
- Deine Spende ist ein freiwilliger Beitrag und keine Vorbestellung. Spendenquittungen können nicht ausgestellt werden.
- Es gibt keinen festen Termin und keine Garantie für den Erfolg oder die Kompatibilität mit jeder Anlage.
- Ich berichte regelmäßig über den Fortschritt, auch wenn etwas nicht klappt. Die Ergebnisse werden als Open Source veröffentlicht.
- Übriges Geld fließt in die weitere Entwicklung von Doorman.

**Du kannst gerade nichts spenden?** Auch das Teilen der Kampagne hilft. Wenn du Erfahrung mit Analogtechnik hast, melde dich gerne auf [Discord](https://discord.gg/t2d34dvmBf).

## Montage

Stecke das Erweiterungsboard einfach auf den 2×7-poligen Anschluss des Doorman Core Boards. Das folgende Video zeigt dir, wie es geht.

<video controls autoplay loop src="./video.mp4" />