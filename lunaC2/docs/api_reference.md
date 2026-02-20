# API Reference

Luna Control exposes a set of user-defined services to Home Assistant via the native API. These services allow for dynamic updates of the UI content without reflashing the firmware.

## Services

### `update_slot_label`
Updates the text content of the dynamic menu slots (Tile 0 and Tile 1 items).

**Parameters:**
- `slot_num` (int): Message slot index (0-5).
    - `0-2`: Items on Tile 0 (Menu Luna)
    - `3-5`: Items on Tile 1 (Sala)
- `new_name` (string): The text to display.

**Example (Home Assistant YAML):**
```yaml
service: esphome.luna_control_update_slot_label
data:
  slot_num: 1
  new_name: "Living Room Light"
```

### `update_status_text`
Updates the status line on the Control Page.

**Parameters:**
- `new_status` (string): Status message (e.g., "ON - 50%", "Connection Lost").

**Example:**
```yaml
service: esphome.luna_control_update_status_text
data:
  new_status: "Active: 80%"
```

### `sync_luna_values`
Synchronizes the local brightness state of the Luna Control with the actual state of the controlled entity.

**Parameters:**
- `brightness` (int): 0-100 percentage value.

**Example:**
```yaml
service: esphome.luna_control_sync_luna_values
data:
  brightness: 45
```

## Sensors (Read-Only)

| Sensor ID | Description | Decimals |
|-----------|-------------|----------|
| `luna_selected_index` | Currently selected menu item (0-5) | 0 |
| `luna_active_mode` | Sub-mode (0=Brightness, 1=Color, 2=White) | 0 |
| `luna_encoder_sensor` | Current Encoder Value (Virtual) | 0 |
