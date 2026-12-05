# Variante: analoger Hörer (Mikrofon + Lautsprecher), LED, ES8311 auf Lautsprecher

Stand 2026-12-04, zurückgestellt. Die Hauptdateien im Projektordner enthalten diese Erweiterung nicht.

## Dateien
- `doorman_extension_audio_handset.kicad_sch`: Schaltplan, vollständig (ERC ohne neue Meldungen).
- `doorman_extension_audio_handset.kicad_pcb`: PCB, nur teilweise. 19 Bauteile platziert, nichts davon geroutet.
  D3, R29, C29, R30 fehlen auf dem PCB, und die Netze an U4 Pin 4/6/7 sind noch die alten
  (in KiCad mit "PCB aus Schaltplan aktualisieren" nachziehen).

Zum Weiterarbeiten beide Dateien in den Projektordner kopieren und auf
`doorman_extension_audio.kicad_sch` / `.kicad_pcb` umbenennen (vorher den aktuellen Stand sichern).

## Inhalt
- J1: Stiftleiste 1x04, 1 MIC, 2 SPK, 3 GND, 4 GND (nicht bestückt).
- Mikrofon: R21 1K5, C23 10uF, R22 3K3, C24 1nF, C25 100nF, R23 100K.
- U4 TS5A23157 (+ C26): Hälfte 1 wählt Sendequelle (ES8311 oder Mikrofon), Hälfte 2 die Lautsprecherquelle.
- Hörerstufe: Q5 BC817-40, R25 330K, R26 1K5, R24 22R, C27 100nF, C28 10nF.
- Zusatzversorgung nur im Analogbetrieb: Q6 DTC114E, R27 33K, Q7 DTA114E, R28 4K7 (0805) parallel zu R11.
- ES8311 auf Lautsprecher: OUTN -> C29 1uF -> R30 1K -> U4 NC2.
- LED D3 rot 0603 mit R29 10K an +3.3V, leuchtet bei U3 P2 = Low.
- Expander U3: P0 AUD_EN, P1 ANA_EN, P2 LED.

| AUD_EN | ANA_EN | Auf den Bus sendet | Lautsprecher spielt |
|---|---|---|---|
| 0 | 0 | nichts | ES8311 |
| 1 | 0 | ES8311 | ES8311 |
| 1 | 1 | Hörer-Mikrofon | Bus-Audio |

## Offene Punkte
- Platz: linke Platinenseite zu gut 80 % mit Courtyards belegt. Kleineres Gehäuse für U4 oder
  Doppeltransistor für Q6/Q7 würde helfen.
- LCSC-Nummern der neuen Werte sind ungeprüft.
- C24, C25, C28 sind geschätzt (im USB-Interface "TBD").
- Ausgelegt für eine Hörerkapsel (ca. 150 Ohm), nicht für 8-Ohm-Lautsprecher.
- Sendepegel am Schalter geht einige zehn mV unter GND: am Prototyp auf Verzerrung prüfen.
