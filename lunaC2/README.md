# Luna Control

**Luna Control** is a sophisticated smart home interface controller built on the **ESP32-S3** platform, leveraging **LVGL (Light and Versatile Graphics Library)** for a responsive, touch-enabled user experience. It integrates seamlessly with **Home Assistant** via the native API, offering real-time status updates and bidirectional control of smart devices.

![Project Banner](https://placeholder-image-url-if-user-has-one.com)

## 🚀 Key Features

*   **Interactive UI**: A rich graphical interface powered by LVGL 8.x, featuring smooth animations, tile navigation, and dynamic widgets.
*   **Dual Control Modes**: Navigate scenes and devices with a physical **Rotary Encoder** or capacitive touch controls.
*   **Real-time Synchronization**: Instant two-way communication with Home Assistant. Updates on the hub reflect immediately on the device, and vice versa.
*   **Modular Architecture**: Built with a package-based ESPHome structure for scalability and maintainability.
*   **Hardware Integration**: Supports backlight PWM dimming, tactile buttons, and rotary input processing.

## 🛠️ Technical Architecture

This project adopts a modular configuration strategy to separate concerns:

```
lunaC2/
├── config/                 # Main entry point and environment-specific configs
│   ├── luna-control.yaml   # Device definition
│   └── secrets.yaml        # Network credentials (git-ignored)
├── common/                 # Reusable functional packages
│   ├── api.yaml           # API definitions and service callbacks
│   ├── display.yaml       # LVGL rendering logic and UI scripts
│   ├── sensors.yaml       # Input processing (Encoder, Buttons)
│   └── wifi.yaml          # Connectivity and OTA handlers
└── docs/                   # Technical documentation
```

## 📦 Installation & Setup

1.  **Clone the Repository**:
    ```bash
    git clone https://github.com/yourusername/luna-control.git
    cd luna-control
    ```

2.  **Configure Secrets**:
    Copy the secrets template and add your WiFi credentials:
    ```bash
    cp config/secrets.yaml.example config/secrets.yaml
    # Edit config/secrets.yaml
    ```

3.  **Deploy**:
    Use the ESPHome CLI to compile and upload the firmware:
    ```bash
    esphome run config/luna-control.yaml
    ```

## 📖 Documentation

*   [Technical Architecture](docs/architecture.md)
*   [API Reference](docs/api_reference.md)

## 🤝 Contribution

Contributions are welcome! Please follow the `common/` package structure when adding new features.

---
*Created by Edson Tavares Pontes*
