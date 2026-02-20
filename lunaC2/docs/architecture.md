# Technical Architecture

## Overview

Luna Control is architected as a distributed embedded system where the UI logic, hardware abstraction, and network communication are decoupled into specific **ESPHome Packages**. This approach minimizes spaghetti code and allows for independent testing of components.

## Component Breakdown

### 1. Core & Globals (`common/core.yaml`)
Manages the application state machine. Key global variables track:
- `control_mode`: Switches between Navigation (selecting items) and Control (adjusting values).
- `selected_index`: Tracks the currently highlighted UI tile.
- `brightness_val`: local state for the brightness bar.

### 2. Display Engine (`common/display.yaml`)
Handles all LVGL rendering.
- **Driver**: ST7789V via SPI.
- **UI Logic**: Uses C++ Lambdas within the YAML to manipulate LVGL objects (`lv_obj_t`, `lv_label_set_text`).
- **Rendering Loop**: Tying the ESPHome main loop to `lv_task_handler`.

### 3. Input Processing (`common/sensors.yaml`)
Translates physical interactions into state changes.
- **Rotary Encoder**: Modifies `selected_index` (Navigation Mode) or `brightness_val` (Control Mode).
- **Buttons**: Hardware debouncing and state publication.

### 4. API Layer (`common/api.yaml`)
Defines the contract between the physical device and Home Assistant.
- **Services**: Custom services allow HA to push text updates to specific UI labels (e.g., `update_slot_label`).
- **Events**: The device fires ESPHome events which trigger HA automations.

## Data Flow Diagram

```mermaid
graph TD
    User[User Input] -->|Encoder/Buttons| Sensors[sensors.yaml]
    Sensors -->|Update Globals| Core[core.yaml]
    
    HA[Home Assistant] -->|Service Calls| API[api.yaml]
    API -->|Direct UI Manipulation| Display[display.yaml]
    
    Core -->|State Change| Display
    Display -->|Feedback| User
```
