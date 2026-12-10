<script setup>
// Selected intercom system, shared with the switch in the sidebar. TC:BUS is the default.
import { system, selectSystem } from '../../.vitepress/theme/system'
</script>

# Erste Schritte

Ist das dein erster Besuch hier? Keine Sorge, wir haben alles für dich vorbereitet! 😊

Unten findest du eine Schritt-für-Schritt-Anleitung, die dich beim ersten Einrichten deines **Doorman** begleitet. Folge einfach den Schritten — alles ist genau in der Reihenfolge, wie du es brauchst.

**Vielen Dank, dass du Doorman verwendest und dieses Projekt unterstützt! ❤️**

## Haftungsausschluss

Durch die Nutzung oder Installation von Doorman übernimmst du die volle Verantwortung für alle Änderungen an deiner Gegensprechanlage.
Das Verhalten des Systems kann je nach individueller Installation und Umgebung variieren.

Wenn du dir bei der Einrichtung oder Verkabelung unsicher bist, konsultiere bitte eine **qualifizierte Elektrofachkraft**.
Eine unsachgemäße Installation kann zu **Fehlfunktionen oder Schäden an deiner Türsprechanlage** führen.

:::tip HINWEIS
Dies ist **kein offizielles oder zertifiziertes Produkt**. Es basiert auf Reverse Engineering und wird **ohne Garantie auf Kompatibilität, Sicherheit oder Funktionalität** bereitgestellt.
:::

## Benötigte Werkzeuge und Materialien
Einige Werkzeuge und Materialien sind nicht in jedem Haushalt vorhanden. Um Doorman reibungslos einzurichten, stelle sicher, dass Du Folgendes hast:
- Einen kleinen Schlitz-Schraubendreher (~2 mm)
- 2-3 Verbindungs-Kabel (jeweils 15-30cm)
- Strom 🦖

Hast du alles? Super! Dann [RTFM](https://de.wikipedia.org/wiki/RTFM)!!

## Wähle dein System
Doorman unterstützt mehrere Sprechanlagen-Systeme, jedes mit eigener Firmware. Verkabelung und Einrichtung unterscheiden sich, wähle deshalb hier dein System aus, der Rest dieser Seite passt sich an.

Wenn du nichts auswählst, zeigt die Anleitung **TC:BUS**, das System der Sprechanlagen von TCS und Koch und die Firmware aller vorgeflashten Geräte.

<div class="fw_wizard guide_system_select">
<div class="firmware_option_row">
    <label class="firmware_option">
        <input type="radio" class="reset_default" name="guide_system" value="tc-bus" :checked="system === 'tc-bus'" @change="selectSystem('tc-bus')">
        <span class="checkmark"><div class="fw_overline">TCS / Koch</div><div class="title">TC:BUS</div><div class="details">TCS und Koch sowie umgelabelte Modelle von Niko, Scantron und ältere von Jung.</div></span>
    </label>
    <label class="firmware_option">
        <input type="radio" class="reset_default" name="guide_system" value="scs-bus" :checked="system === 'scs-bus'" @change="selectSystem('scs-bus')">
        <span class="checkmark"><span class="fw_experimental_corner" title="Experimentell"><icon-ph-flask-bold /></span><div class="fw_overline">BTicino / Legrand</div><div class="title">SCS:BUS</div><div class="details">2-Draht-Anlagen von BTicino und Legrand.</div></span>
    </label>
    <label class="firmware_option">
        <input type="radio" class="reset_default" name="guide_system" value="siedle-in-home-bus" :checked="system === 'siedle-in-home-bus'" @change="selectSystem('siedle-in-home-bus')">
        <span class="checkmark"><span class="fw_experimental_corner" title="Experimentell"><icon-ph-flask-bold /></span><div class="fw_overline">Siedle</div><div class="title">IN-HOME-BUS</div><div class="details">Siedle-Anlagen mit In-Home-Bus.</div></span>
    </label>
    <label class="firmware_option">
        <input type="radio" class="reset_default" name="guide_system" value="siedle-1n" :checked="system === 'siedle-1n'" @change="selectSystem('siedle-1n')">
        <span class="checkmark"><span class="fw_experimental_corner" title="Experimentell"><icon-ph-flask-bold /></span><div class="fw_overline">Siedle</div><div class="title">1+n</div><div class="details">1+n-Technik, z.B. HTS 711 oder HTS 811.</div></span>
    </label>
    <label class="firmware_option">
        <input type="radio" class="reset_default" name="guide_system" value="siedle-6n" :checked="system === 'siedle-6n'" @change="selectSystem('siedle-6n')">
        <span class="checkmark"><span class="fw_experimental_corner" title="Experimentell"><icon-ph-flask-bold /></span><div class="fw_overline">Siedle</div><div class="title">6+n</div><div class="details">Ältere 6+n-Technik, z.B. HT 511 oder HT 611.</div></span>
    </label>
</div>
</div>

## Firmware flashen
Wenn du ein **vorgeflashtes Doorman-Board** gekauft hast, kannst du diesen Schritt einfach überspringen — du bist startklar! 🎉

Falls du aber dein **eigenes Board gebaut** hast oder die **Firmware aktualisieren** möchtest, ist jetzt der richtige Zeitpunkt zum Flashen.
Sonst sitzt du da und wunderst dich, warum nichts passiert. 😄

<div class="custom-layout"><a class="btn" target="_blank" href="./firmware/installation">Firmware installieren oder updaten</a></div>

::: tip
Vorgeflashte Geräte haben die **TC:BUS** Firmware. Für ein anderes System wählst du es im Schritt **System** des Installers.
:::

## Kabel anschließen
<div v-if="system === 'tc-bus'">

Öffne als Erstes das Gehäuse deiner Innenstation. Bei den meisten Modellen findest du Schraubklemmen mit der Beschriftung `a`, `b`, `E` und `P`.

Der Doorman wird — wie jedes andere Gerät — **parallel zum Bus** angeschlossen.

::: danger VORSICHT IST BESSER ALS NACHSICHT
**Schließe NIEMALS irgendeine Stromquelle an die BUS-Terminals\* an.  
Dazu zählt auch die `P`-Leitung.** Und nein Patrick, Mayonaise ist kein Instrument.

Sobald Doorman versucht, Daten auf dem Bus zu senden, **kann das richtig üble und vielleicht irreversible Schäden verursachen.**

Bitte **überprüfe alle Verbindungen stets sorgfältig und mehrmals**, bevor du etwas anschließt.

*Die Benennung kann je nach Revision variieren: A+B, TCS:BUS oder TC:BUS.
:::

### Stromversorgungsoptionen:
::: details 3-Draht-Modus über die Innenstation <Badge type="tip" text="Empfohlen" />
> [!DANGER] WICHTIG
> **Bitte entferne die Jumper-Kappe auf `BUS PWR`, bevor du fortfährst!**
>
> Die Stromversorgung der Türsprechanlage muss **mindestens 60 mA** liefern können – das ist in der Regel der Fall.
> Da die verfügbare Leistung jedoch begrenzt ist, kann das **direkte Anschließen zusätzlicher Geräte wie des Doorman S3 an den Bus zu Instabilitäten im System führen**.

Schließe die `b`-Leitung (Ground) an den mit `B` gekennzeichneten Bus-Anschluss deines Doorman an und die `a`-Leitung (24 V Bus) an den mit `A` gekennzeichneten Anschluss. In älteren Revisionen entsprach dies dem `TCS:BUS` bzw. `TC:BUS` (über zwei Anschlüsse geführt).

Verbinde anschließend die `P`-Leitung (+24V) mit dem `P`-Terminal an deinem Doorman.

Beispiel:
![3-wire](./images/3wire.png){width=300px}
:::

::: details 2-Draht-Modus über die Innenstation <Badge type="danger" text="Hardware Revision 1.5 und neuer" />
> [!INFO] INFO
> Die Nutzung der `a`-Bus-Leitung als Stromquelle bei älteren Hardware Revisionen als `1.5` führt zu einem lauten Piepton. Dieses Problem tritt wahrscheinlich aufgrund der Hochfrequenz-Schaltstromversorgung auf.
>
> Ab Hardware Revision `1.5` erzeugt diese Methode nur noch ein leises, aber dennoch wahrnehmbares Rauschen im Lautsprecher.

> [!DANGER] WICHTIG
> Die Stromversorgung der Türsprechanlage muss **mindestens 60 mA** liefern können – das ist in der Regel der Fall.
> Da die verfügbare Leistung jedoch begrenzt ist, kann das **direkte Anschließen zusätzlicher Geräte wie des Doorman S3 an den Bus zu Instabilitäten im System führen**.

Schließe die `b`-Leitung (Ground) an den mit `B` gekennzeichneten Bus-Anschluss deines Doorman an und die `a`-Leitung (24 V Bus) an den mit `A` gekennzeichneten Anschluss. In älteren Revisionen entsprach dies dem `TCS:BUS` bzw. `TC:BUS` (über zwei Anschlüsse geführt).

Setze anschließend die Jumper-Kappe auf `BUS PWR`, um die Stromversorgung zu aktivieren.

Beispiel:
![2-wire via intercom jumper](./images/2wire_intercom.png){width=300px}
:::

::: details 2-Draht-Modus über externe Stromversorgung
> [!DANGER] WICHTIG
> Bitte entferne die Jumper-Kappe auf `BUS PWR`, bevor du fortfährst!

> [!WARNING] BEKANNTES PROBLEM
> Du könntest Probleme beim Empfangen von Telegrammen bekommen. Wenn das passiert, brauchst du ein isoliertes Netzteil, um Störungen durch Erdrauschen zu vermeiden.  
> Das Problem entsteht, weil die Stromversorgung von Doorman nicht galvanisch getrennt ist – dadurch können zwei unterschiedliche Masseverbindungen (Grounds) miteinander gekoppelt werden.

Schließe die `b`-Leitung (Ground) an den mit `B` gekennzeichneten Bus-Anschluss deines Doorman an und die `a`-Leitung (24 V Bus) an den mit `A` gekennzeichneten Anschluss. In älteren Revisionen entsprach dies dem `TCS:BUS` bzw. `TC:BUS` (über zwei Anschlüsse geführt).

Verbinde die externe Stromversorgung mit deinem Doorman über die Schraubklemmen `P` (+5V bis +30V) und `G` (Ground).

Beispiel:
![2-wire external via screw terminal](./images/2wire_power_screwterminal.png){width=300px}
:::

::: details 2-Draht-Modus über externe USB-C-Stromversorgung
> [!DANGER] WICHTIG
> Bitte entferne die Jumper-Kappe auf `BUS PWR`, bevor du fortfährst!

> [!WARNING] BEKANNTES PROBLEM
> Du könntest Probleme beim Empfangen von Telegrammen bekommen. Wenn das passiert, brauchst du einen USB-Isolator (zum Beispiel [diesen hier](https://amzn.eu/d/fYaZGTp)), um Störungen durch Erdrauschen zu vermeiden.  
> Das Problem entsteht, weil die Stromversorgung von Doorman nicht galvanisch getrennt ist – dadurch können zwei unterschiedliche Masseverbindungen (Grounds) miteinander gekoppelt werden.

Schließe die `b`-Leitung (Ground) an den mit `B` gekennzeichneten Bus-Anschluss deines Doorman an und die `a`-Leitung (24 V Bus) an den mit `A` gekennzeichneten Anschluss. In älteren Revisionen entsprach dies dem `TCS:BUS` bzw. `TC:BUS` (über zwei Anschlüsse geführt).

Verbinde anschließend die externe Stromversorgung über den USB-C-Anschluss.

Beispiel:
![2-wire external via usb](./images/2wire_power_usb_c.png){width=300px}
:::

</div>

<div v-if="system === 'scs-bus'">

Öffne zuerst das Gehäuse deiner Innenstation. 2-Draht-Stationen von BTicino und Legrand haben zwei Schraubklemmen mit der Beschriftung `BUS`.

Doorman wird **parallel** an den Bus angeschlossen, wie jedes andere Gerät. Verbinde die beiden `BUS`-Adern mit den Bus-Klemmen `A` und `B` deines Doorman. Die Polung spielt keine Rolle.

::: danger VORSICHT
**Schließe NIEMALS eine STROMQUELLE an die BUS-Klemmen des Doorman an.**

**Prüfe jede Verbindung doppelt**, bevor du etwas einsteckst.
:::

### Stromversorgung
Entferne die Jumper-Kappe auf `BUS PWR` und versorge deinen Doorman über den USB-C-Anschluss oder über die Schraubklemmen `P` (+5V bis +30V) und `G` (Ground). Die Versorgung aus dem SCS-Bus ist nicht getestet.

::: warning EXPERIMENTELL
Die SCS:BUS Firmware ist noch nicht auf echter Hardware verifiziert und benötigt Core Board Revision 2.3.0 oder neuer.
:::

</div>

<div v-if="system === 'siedle-in-home-bus'">

Öffne zuerst das Gehäuse deiner Innenstation. Stationen am Siedle In-Home-Bus haben zwei Bus-Klemmen mit der Beschriftung `Ta` und `Tb`.

Doorman wird **parallel** an den Bus angeschlossen, wie jedes andere Gerät. Verbinde `Ta` und `Tb` mit den Bus-Klemmen `A` und `B` deines Doorman. Die Polung spielt keine Rolle.

::: danger VORSICHT
**Schließe NIEMALS eine STROMQUELLE an die BUS-Klemmen des Doorman an.**

**Prüfe jede Verbindung doppelt**, bevor du etwas einsteckst.
:::

### Stromversorgung
Entferne die Jumper-Kappe auf `BUS PWR` und versorge deinen Doorman über den USB-C-Anschluss oder über die Schraubklemmen `P` (+5V bis +30V) und `G` (Ground). Die Versorgung aus dem In-Home-Bus ist nicht getestet.

::: warning EXPERIMENTELL
Die SIEDLE:IN-HOME-BUS Firmware ist noch nicht an allen Anlagen verifiziert und benötigt Core Board Revision 2.2.x oder neuer.
:::

</div>

<div v-if="system === 'siedle-1n'">

Öffne zuerst das Gehäuse deines Haustelefons. Siedle 1+n-Telefone haben die Klemmen `1`, `7`, `ERT` und für den Türöffner `c` und `Tö`.

1+n ist kein Bus. Doorman liest die Spannung der Rufader und öffnet die Tür mit seinem Relais:

| Haustelefon | Doorman | Funktion |
| :----- | :----- | :----- |
| `7` + `1` | `A` + `B` | **Türruf**, die Polung spielt keine Rolle |
| `ERT` | `ET` | **Etagenruf** der Wohnungsklingel, optional |
| `c` + `Tö` | Relais | **Türöffner**, das Relais schließt diesen Kontakt |

::: danger VORSICHT
**Schließe NIEMALS eine STROMQUELLE an die BUS-Klemmen des Doorman an.**

**Prüfe jede Verbindung doppelt**, bevor du etwas einsteckst.
:::

### Stromversorgung
Entferne die Jumper-Kappe auf `BUS PWR` und versorge deinen Doorman über den USB-C-Anschluss oder über die Schraubklemmen `P` (+5V bis +30V) und `G` (Ground).

::: warning EXPERIMENTELL
Die SIEDLE:1+n Firmware ist noch nicht auf echter Hardware verifiziert und benötigt Core Board Revision 2.3.0 oder neuer. Die Spannungen stehen bei der [SIEDLE:1+n Komponente](../reference/esphome-component-siedle-1n).
:::

</div>

<div v-if="system === 'siedle-6n'">

Öffne zuerst das Gehäuse deines Haustelefons. Siedle 6+n-Telefone haben neben den Sprech-Klemmen die Klemmen `7`, `10`, `6.1` und `c`.

6+n ist kein Bus. Doorman liest die Spannung der Rufader und öffnet die Tür mit seinem Relais:

| Haustelefon | Doorman | Funktion |
| :----- | :----- | :----- |
| `7` + `c` | `A` + `B` | **Türruf**, die Polung spielt keine Rolle |
| `10` | `ET` | **Etagenruf** der Wohnungsklingel, optional |
| `6.1` + `c` | Relais | **Türöffner**, das Relais schließt diesen Kontakt |

::: danger VORSICHT
**Schließe NIEMALS eine STROMQUELLE an die BUS-Klemmen des Doorman an.**

**Prüfe jede Verbindung doppelt**, bevor du etwas einsteckst.
:::

### Stromversorgung
Entferne die Jumper-Kappe auf `BUS PWR` und versorge deinen Doorman über den USB-C-Anschluss oder über die Schraubklemmen `P` (+5V bis +30V) und `G` (Ground).

::: warning ETAGENRUF
Der Etagenruf bei 6+n ist 12 V Wechselspannung. Der `ET`-Eingang des Doorman hat keine Diode, die negative Halbwelle erreicht den Eingang deshalb über seinen 100-kΩ-Widerstand, was außerhalb der Grenzwerte des Mikrocontrollers liegt. Setze eine Diode (zum Beispiel eine 1N4148 oder eine Schottky-Diode wie die PMEG6010CEJ) in die Ader von Klemme `10` zu `ET`, mit der Kathode (der markierten Seite) zum Doorman.
:::

::: warning EXPERIMENTELL
Die SIEDLE:6+n Firmware ist noch nicht auf echter Hardware verifiziert und benötigt Core Board Revision 2.3.0 oder neuer. Die Spannungen stehen bei der [SIEDLE:1+n Komponente](../reference/esphome-component-siedle-1n#siedle-6-n).
:::

</div>

## Mit WLAN verbinden
Wenn du deinen **Doorman S3** zum ersten Mal einschaltest, beginnt die LED **schnell gelb/orange zu blinken** — das bedeutet, er ist bereit für die WLAN-Einrichtung!

Du kannst ihn auf eine von drei Arten mit dem WLAN verbinden:  
**Access Point** oder **Improv Serial (USB)**.

### Access Point
<div style="display: flex; flex-direction: row; flex-wrap: wrap; justify-content: space-between; gap: 20px;align-items: center;" markdown>
   <div style="min-width:260px;flex: 1 1 260px;" markdown>

   1. **Verbinde dich mit dem WLAN-Netzwerk** namens `Doorman S3 Setup`.
      Verwende das Passwort: `Op3n-Sesame!`

   2. Sobald die Verbindung steht, sollte sich die **Einrichtungsseite automatisch öffnen**.
      ::: tip
      Eventuell erscheint auch ein Pop-up oder eine Benachrichtigung, um dich beim Netzwerk anzumelden.
      :::

      Falls nichts passiert, öffne einfach deinen Browser und gehe zu **http://192.168.4.1** oder klicke auf den Button unten:

      <div class="custom-layout">
         <a class="btn" target="_blank" href="http://192.168.4.1">Verbinde Doorman mit dem WLAN</a>
      </div>

   3. Gib die **WLAN-Zugangsdaten** für das Netzwerk ein, mit dem dein Doorman verbunden werden soll.

   4. Sobald die Meldung **„Wi-Fi connected successfully“** erscheint, kannst du das Fenster schließen.

   5. Dein **Doorman** ist jetzt verbunden und kann in **Home Assistant** über die **ESPHome-Integration** hinzugefügt werden.

   </div>
   <div style="min-width: 185px;max-width:200px;flex: 1 1 185px;" markdown>
      <img style="" src="./images/ap.png">
   </div>
</div>

### Improv Serial <Badge type="tip" text="USB Verbindung" />
Wenn dein Doorman nicht automatisch angezeigt wird oder du ihn zum ersten Mal einrichtest, ist diese Methode eine super Alternative.

Schließe deinen Doorman einfach per USB-Kabel an deinen Computer an und klicke dann auf den Button unten, um die WLAN-Verbindung einzurichten:

<improv-wifi-serial-launch-button>
   <button slot="activate">
         <div class="custom-layout">
            <a class="btn">Verbinde Doorman mit dem WLAN</a>
         </div>
   </button>
   <div slot="unsupported">
         <div class="danger custom-block">
            <p class="custom-block-title">OH NEIN!</p>
            <p>Diese Funktion wird von deinem Browser nicht unterstützt :( Bitte verwende einen Chromium-basierten Browser.</p>
         </div>
   </div>
   <div slot="not-allowed">
         <div class="danger custom-block">
            <p class="custom-block-title">OH NEIN!</p>
            <p>Das funktioniert mit HTTP nicht :(</p>
         </div>
   </div>
</improv-wifi-serial-launch-button>

## Zu Home Assistant hinzufügen <Badge type="tip" text="Home Assistant Integration" />

:::warning BEVOR DU WEITERMACHST
Dies ist die Standard-Variante für alle vorgeflashten Doorman-Geräte.
Diesen Schritt kannst du überspringen, wenn du nicht die Firmware mit `Home Assistant` Smart Home Integration geflasht hast.
:::

<!--@include: ./firmware/instructions/home-assistant.md-->

## MQTT Broker einrichten <Badge type="tip" text="MQTT Integration" />

:::warning BEVOR DU WEITERMACHST
Diesen Schritt kannst du überspringen, wenn du nicht die Firmware mit `MQTT` Smart Home Integration geflasht hast.
:::

<!--@include: ./firmware/instructions/mqtt.md-->

## HomeKit Pairing <Badge type="tip" text="HomeKit Integration" />

:::warning BEVOR DU WEITERMACHST
Diesen Schritt kannst du überspringen, wenn du nicht die Firmware mit `HomeKit` Smart Home Integration geflasht hast.
:::

<!--@include: ./firmware/instructions/homekit.md-->

## Interaktive Einrichtung
<div v-if="system === 'tc-bus'">

::: tip
Wenn du deinen Doorman zum ersten Mal mit Home Assistant verbindest,\
befindet er sich bereits im `Setup Mode` für die interaktive Einrichtung.

Du musst den Modus nicht manuell aktivieren; er wird bei jedem Neustart automatisch gestartet, solange der Einrichtungsprozess nicht abgeschlossen wurde.
:::

::: warning BEVOR DU WEITERMACHST
Deine Innenstation **muss angeschlossen sein**, damit die Einrichtung abgeschlossen werden kann.
:::

### 1. Zugriff auf die Einstellungen
Öffne die Einstellungen entweder über die Weboberfläche deines Doormans oder besuche die [ESPHome Integrationsseite](https://my.home-assistant.io/redirect/integration/?domain=esphome) und wähle das Doorman S3-Gerät aus.

### 2. Aktiviere den Setup-Modus
Geh zum Bereich `Konfiguration` (Home Assistant) bzw. `Setup` (Doorman-Weboberfläche) und schalte den `Setup Mode` ein, um mit der interaktiven Einrichtung zu beginnen.

::: tip
Geh' auf die Doorman-Weboberfläche und navigiere zum Abschnitt `Setup`, um den aktuellen Einrichtungsstatus zu sehen.

Folge den dort angezeigten Anweisungen, um die Einrichtung abzuschließen.
:::

![setup-ui](/en/guide/images/setup.png)

### 3. Außenstation wird gesucht
Sobald der Setup-Modus aktiviert ist, pulsiert die RGB-Status-LED **langsam** grün-türkis und das System sucht automatisch nach Außenstationen.  

🕒 Dieser Vorgang kann **bis zu 30 Sekunden** dauern.

::: danger SUCHE FEHLGESCHLAGEN
Wenn keine Außenstationen gefunden wurden, leuchtet die LED 3 Sekunden lang dauerhaft rot und der Einrichtungsmodus wird automatisch beendet.

Stelle sicher, dass alles korrekt verkabelt, eine Außenstation angeschlossen und eingeschaltet ist, und aktiviere `Setup Mode` erneut.
:::

### 4. Klingel betätigen
Nachdem die Außenstationen gefunden wurden, pulsiert die LED **schnell** grün-türkis, während das System auf das betätigen des Klingeltasters wartet.

Drücke den Klingeltaster an deiner Wohnungs- oder Eingangstür. Das System speichert die Seriennummer deiner Innenstation und versucht anschließend sofort, das Modell zu erkennen.

### 5. Innenstation wird identifiziert
Nach betätigen des Klingeltasters pulsiert die LED wieder **langsam** grün-türkis, während das Modell der Innenstation erkannt wird.

::: warning IDENTIFIKATION FEHLGESCHLAGEN
Wenn das Modell nicht erkannt werden konnte, leuchtet die LED 3 Sekunden lang dauerhaft rot und der Einrichtungsmodus wird automatisch beendet.

Du kannst das Modell anschließend **manuell auswählen**.  
Die Einrichtung gilt in diesem Fall trotzdem als abgeschlossen.
:::

### 6. Speicher wird ausgelesen
Sobald das Modell der Innenstation erkannt wurde, pulsiert die LED **langsam** grün-türkis während das System versucht, den Speicher auszulesen.  

🕒 Dieser Vorgang kann **bis zu 30 Sekunden** dauern.

::: warning SPEICHER AUSLESEN FEHLGESCHLAGEN
Wenn das Auslesen des Speichers fehlschlägt, leuchtet die LED 3 Sekunden lang dauerhaft rot und der Einrichtungsmodus wird automatisch beendet.

Dies ist unkritisch — die Einrichtung gilt trotzdem als abgeschlossen. Du kannst `Setup Mode` bei Bedarf erneut aktivieren, um es nochmals zu versuchen.
:::

### 7. Setup abgeschlossen
Die LED leuchtet 3 Sekunden lang dauerhaft grün-türkis, erlischt dann und der Setup-Modus wird automatisch deaktiviert.

:::info BITTE BEACHTE
Die Eingangstür-Entitäten werden erst angezeigt, wenn die Adresse konfiguriert ist. Die Einstellungen der Innenstation erfordern zunächst eine Modellauswahl. Falls Entitäten nach der Konfiguration noch fehlen, starte Doorman neu oder lade die ESPHome-Integration in Home Assistant neu.
:::

</div>

<div v-if="system === 'scs-bus'">

::: tip
Der `Setup Mode` startet bei jedem Neustart automatisch, solange die Adressen nicht gesetzt sind.
:::

::: warning BEVOR DU FORTFÄHRST
Die Innenstation **muss angeschlossen sein**, um die Einrichtung abzuschließen.
:::

### 1. Zugriff auf die Einstellungen
Öffne die Einstellungen über die Weboberfläche deines Doorman oder über die [ESPHome Integrationsseite](https://my.home-assistant.io/redirect/integration/?domain=esphome) und wähle das Doorman S3 Gerät.

### 2. Aktiviere den Setup-Modus
Gehe zum Bereich `Konfiguration` (Home Assistant) oder `Setup` (Doorman Weboberfläche) und aktiviere den `Setup Mode`. Dabei werden die gespeicherten Adressen gelöscht.

### 3. Klingel betätigen
Drücke deine Klingel am Hauseingang. Der Türruf setzt die `Entrance Station Address`.

### 4. Innenstation antwortet
Die gerufene Innenstation beantwortet den Türruf. Das setzt die `Indoor Station Address` und schließt die Einrichtung ab.

::: warning KEINE ANTWORT
Antwortet innerhalb von 10 Sekunden keine Innenstation, endet der Setup-Modus. Trage die `Indoor Station Address` dann von Hand ein.
:::

Ein zweiter Eingang gehört nicht zum Setup-Modus, trage die `Second Entrance Station Address` von Hand ein.

</div>

<div v-if="system === 'siedle-in-home-bus'">

::: tip
Der `Setup Mode` startet bei jedem Neustart automatisch, solange die Adressen nicht gesetzt sind.
:::

::: warning BEVOR DU FORTFÄHRST
Die Innenstation **muss angeschlossen sein**, um die Einrichtung abzuschließen.
:::

### 1. Zugriff auf die Einstellungen
Öffne die Einstellungen über die Weboberfläche deines Doorman oder über die [ESPHome Integrationsseite](https://my.home-assistant.io/redirect/integration/?domain=esphome) und wähle das Doorman S3 Gerät.

### 2. Aktiviere den Setup-Modus
Gehe zum Bereich `Konfiguration` (Home Assistant) oder `Setup` (Doorman Weboberfläche) und aktiviere den `Setup Mode`. Dabei werden die gespeicherten Adressen gelöscht.

### 3. Klingel betätigen
Drücke deine Klingel am Hauseingang. Der Türruf wird von der Türstation an deine Innenstation gesendet, er setzt deshalb sowohl die `Entrance Station Address` als auch die `Indoor Station Address` und schließt die Einrichtung ab.

Ein zweiter Eingang gehört nicht zum Setup-Modus, trage die `Second Entrance Station Address` von Hand ein.

</div>

<div v-if="system === 'siedle-1n' || system === 'siedle-6n'">

Dieses System kennt keine Adressen, deshalb gibt es keinen Setup-Modus. Prüfe stattdessen die Installation:

### 1. Klingel betätigen
Drücke deine Klingel am Hauseingang. Die Entität `Entrance Doorbell` ist an, solange die Taste gedrückt ist.

Passiert nichts, beobachte den Sensor `Bus Voltage` in Ruhe und bei gedrückter Taste. Die Firmware erwartet weniger als <span v-if="system === 'siedle-6n'">3 V</span><span v-else>19,5 V</span> in Ruhe und mehr als <span v-if="system === 'siedle-6n'">8 V</span><span v-else>21,5 V</span> beim Türruf.

### 2. Tür öffnen
Entsperre das Schloss `Entrance Door`. Das Relais schließt den Türöffner-Kontakt für die `Door Release Duration`, standardmäßig 3 Sekunden.

<div v-if="system === 'siedle-1n'">

### 3. Etagenruf
Wenn du `ERT` angeschlossen hast, drücke die Klingel an deiner Wohnungstür. Die Entität `Apartment Doorbell` geht an.

</div>

</div>

## Nächste Schritte
Du möchtest deinen Doorman konfigurieren? Öffne dafür die Weboberfläche von Doorman oder das [Geräte-Dashboard](https://my.home-assistant.io/redirect/integration/?domain=esphome) in Home Assistant.

::: tip
Die Weboberfläche von Doorman ist manchmal unter [doorman-s3.local](http://doorman-s3.local) erreichbar, oder du benutzt einfach die IP-Adresse.
:::

Falls du dir unsicher bist, was jede Entität macht, welche Funktionen sie steuert oder wie du sie einrichtest, findest du in der [Entitätsreferenz](../reference/entities) eine ausführliche Anleitung zu allen verfügbaren Entitäten und deren Konfigurationsmöglichkeiten.

Wenn du ein Power-User bist, solltest du unbedingt den Bereich [Anpassung](../guide/firmware/customization) anschauen. Passe Doorman genau an deine Bedürfnisse an und ändere, was immer du willst.

## Hast du noch Probleme?
Falls du Probleme hast, deinen Doorman in Home Assistant einzurichten, helfen wir dir gerne weiter.
Tritt unserem [Discord](https://discord.gg/t2d34dvmBf) bei, um Unterstützung zu bekommen und dich mit anderen Nutzern auszutauschen.