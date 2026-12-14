# Loctek ESPHome

Tessera-Kachel für [LoctekMotion Desk für ESPHome v0.3.3](https://github.com/Orishas/esphome-loctekmotion-desk/releases/tag/v0.3.3). Sie zeigt die gemessene Tischhöhe mit Einheit an. Für Sitzen, Stehen, Stopp und die Speicherplätze 1 und 2 nutzt sie die Tasten des ESP32 in Home Assistant.

**Wichtig** – Beim getesteten CB38M2J konnte der Tisch trotz `LOC` am Bedienfeld über Home Assistant fahren. Den Fahrweg frei halten und den Tisch nur in Sichtweite bedienen. Bei einer gespeicherten Fahrt kann die Steuerbox auch nach einem Stopp-Befehl weiterfahren.

## Einrichtung

1. Entpacke die ZIP-Datei in das Verzeichnis `/config/tessera-plugins/` von Home Assistant. Die Datei `/config/tessera-plugins/loctek_esp/tessera-plugin.yaml` muss dort direkt im Plugin-Ordner liegen.
2. Öffne in Tessera **Plugins**. Wähle **Loctek ESPHome** mit der Kennzeichnung **Test** aus und füge es deinem Bildschirm hinzu. Der Bildschirm benötigt die Plugin-API 0.31. Das bisherige Plugin kann parallel installiert bleiben.
3. Lege im Layout eine neue Kachel **Loctek ESPHome** an. Für alle Tasten empfiehlt sich 2 × 2.
4. Wähle **Tischhöhe** als Hauptentität aus. Fülle die Optionen vom Gerät aus oder ordne sie einzeln zu. Prüfe jede Zuordnung, besonders **Stopp**, bevor du die Kachel benutzt.

| Feld | Entität des Schreibtischs | Funktion |
|---|---|---|
| Hauptentität | Tischhöhe (Sensor) | Aktueller Messwert mit Einheit |
| Stopp | Stopp (Taste) | Sendet den Stopp-Befehl |
| Sitzen und Stehen | Sitzen und Stehen (Tasten) | Ruft die im Tisch gespeicherten Positionen auf |
| Position 1 und 2 | Position 1 und Position 2 (Tasten) | Ruft weitere Speicherplätze auf |
| Bewegungsstatus | Bewegungsstatus (Sensor) | Hebt die Höhe und Stopp beim Anfahren, Warten und Fahren hervor |
| Zielhöhe | Zielhöhe (Zahl) | Liefert die Grenzen und nimmt die bestätigte Höhe entgegen |

## Zielhöhe einstellen

1. Ordne **Tischhöhe**, **Zielhöhe** und **Stopp** demselben Tisch zu. Wähle nach Möglichkeit auch **Bewegungsstatus**.
2. Tippe auf die Höhe oder den Balken. Das Fenster startet mit der gemessenen Höhe. Der Schieberegler wählt in Schritten von 0,1. Mit **−** und **+** änderst du die Auswahl um 0,5 cm, bei Zoll um 0,5 in.
3. **Abbrechen** verwirft die Auswahl. Erst **Anfahren** sendet die Zielhöhe einmal an Home Assistant. Die Meldung „Ziel gesendet“ bestätigt nur den Versand.
4. **Stopp** sendet einen eigenen Stopp-Befehl. **Schließen** und das Kreuz schließen nur das Fenster. Sie brechen eine bereits gestartete Fahrt nicht ab.

Bei fehlender Stopp-Taste, ungültigen Werten oder unterschiedlichen Einheiten bleibt die Freigabe gesperrt. Ändert sich der Messwert während der Auswahl, wird der Entwurf zurückgesetzt. Ohne zugeordnete Zielhöhe bleibt die Anzeige schreibgeschützt.

## Update von 0.1.0

Ersetze den bisherigen Ordner `loctek_esp` durch den gleichnamigen Ordner aus der ZIP-Datei. Prüfe die neue Berechtigung `number.set_value` und baue in Tessera die Bildschirmfirmware erneut. Die Firmware des Tisch-ESP32 bleibt auf v0.3.3.

## Bedienung

- Die Kachel 1 × 1 zeigt die Höhe und öffnet beim Antippen die Zielauswahl. Eine Kachel 2 × 1 zeigt höchstens eine Tastenreihe. Bei 1 × 2 und 2 × 2 passen je nach Display bis zu zwei Reihen.
- Nicht zugewiesene Tasten entfallen. Bei knapper Breite hat Stopp Vorrang. Sind die Tasten zu klein, wird die Reihe ausgeblendet.
- Ohne gültige Höhe sind Fahrbefehle deaktiviert. Eine erreichbare Stopp-Taste bleibt bei nicht verfügbarem Messwert bedienbar.
- Der Balken erscheint nur bei gültigen Grenzen und übereinstimmenden Einheiten. Eine Höhenänderung hebt die Anzeige auch ohne Statussensor zwei Sekunden lang hervor.
- Die lokale Testinstallation erhält keine automatischen Updates. Nach Änderungen im Plugin-Ordner den Bildschirm in Tessera neu bauen.

Die Kachel basiert auf [Orishas/tessera-loctek-desk](https://github.com/Orishas/tessera-loctek-desk) unter der MIT-Lizenz. Für diese Variante steht der Test auf einem echten Display noch aus.

Der Bildschirm benötigt die Berechtigung für Home-Assistant-Aktionen. Das Plugin fordert `button.press` und `number.set_value` an. Fehler beim Senden erscheinen im Fenster oder auf der betroffenen Kacheltaste.

Die Symbole für Sitzen und Stehen stammen aus Material Design Icons unter der [Apache-2.0-Lizenz](LICENSE-APACHE). Das enthaltene Werkzeug erzeugt daraus die Masken der beiden Symbole.
