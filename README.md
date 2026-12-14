# Loctek ESPHome

A Tessera tile for [LoctekMotion Desk for ESPHome v0.3.3](https://github.com/Orishas/esphome-loctekmotion-desk/releases/tag/v0.3.3).
It uses the measured height and dedicated buttons. Its separate plugin ID allows it to coexist with the original cover-based [Loctek desk](https://github.com/Orishas/tessera-loctek-desk).

## Set up

1. Install the folder as `/config/tessera-plugins/loctek_esp/` in Home Assistant. Use a Tessera screen with plugin API 0.31.
2. Add **Loctek ESPHome** to the screen and build it. Place a 2×2 tile in Layout.
3. Choose the **Desk height** sensor as the primary entity. Fill from the desk device or select each button individually. Verify the device and every assignment, especially **Stop**.
4. Assign **Target height** and **Stop** from the same desk for height editing. Assign **Motion status** for movement feedback.

## Set a height

Tap the reading on any tile size. Drag the slider in tenths or adjust by half a unit with − and +. Only **Move** sends the selected number. **Cancel** discards the draft. After sending, **Stop** requests a stop. Closing the window does not stop travel. A sent command does not confirm the desk reached its target.

The editor expects v0.3.3 limits, a 0.1 step and matching cm or in units. Changes in measured height reset the draft. Without the number entity the height remains read-only. For an update from 0.1.0 replace the plugin folder, review the new permission and rebuild the screen.

A missing height disables travel buttons. Stop remains available when its button is reachable.

Keep the desk in view and the travel path clear. On a CB38M2J the desk could move remotely while the handset showed LOC. A stored position may continue after Stop.

Based on Orishas/tessera-loctek-desk (MIT). This variant has not been tested on physical hardware.

## Layout and access

Use 2×2 for all five buttons. The first row is Sit, Stop and Stand. The second row holds Position 1 and Position 2 where space permits. A 2×1 tile can show one row. On a narrow display, Stop takes priority when the first row cannot fit. Only assigned keys appear. Even the 1×1 tile opens the editor when configured.

The screen must be allowed to perform Home Assistant actions. The plugin requests `button.press` and `number.set_value`. During travel the height and Stop use the accent color. The bar is hidden when the limits are missing, reversed or in a different unit. If an action cannot be sent the key shows an alert for two seconds.

## Development

Run `sh tests/run.sh` with a C++17 compiler. Use the [Tessera plugin tools](https://github.com/MaxGramser/tessera-plugins) to check the manifest and render the sample data in `preview.yaml`. For a local update, replace the plugin files and build the screen again.

The seat and human-handsup icons are from Material Design Icons under the [Apache 2.0 license](LICENSE-APACHE). The included generator converts the SVG paths to alpha masks.
