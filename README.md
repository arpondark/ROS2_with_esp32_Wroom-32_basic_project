# ESP32 + ROS2 + Web Control System

## Author:** MD SHAZAN MAHMUD ARPON
 ## Web Dashboard 
![Screenshot](.images/ss.png)
## Esp32 Wroom-32
![Image 1](.images/IMG20251118020938.jpg)
## Terminal outputs
![Image 2](.images/IMG20251118015915.jpg)
![Image 3](.images/IMG20251118015925.jpg)
![Image 4](.images/IMG20251118020945.jpg)


A complete IoT system that integrates ESP32 microcontroller with ROS2 (Robot Operating System 2) and a web-based control interface. This project enables wireless control of an LED and real-time monitoring of DHT11 temperature and humidity sensor data through a unified network architecture.

This project consists of three main components:

1. **ESP32 Firmware** - Arduino-based firmware running on ESP32 that:
   - Connects to WiFi network
   - Controls an LED via UDP commands
   - Reads DHT11 sensor data (temperature & humidity)
   - Sends sensor data via UDP to the server

2. **ROS2 Bridge Node** - A ROS2 package that:
   - Subscribes to ROS2 topics (`led_cmd`)
   - Bridges ROS2 messages to UDP commands for ESP32
   - Enables ROS2-based control of the ESP32 LED

3. **Web Control Interface** - FastAPI-based web server that:
   - Provides a web dashboard for LED control
   - Displays real-time DHT11 sensor readings
   - Uses WebSocket for bidirectional communication
   - Handles UDP communication with ESP32

## 🏗️ System Architecture

```
┌─────────────┐         UDP          ┌──────────────┐         WebSocket         ┌─────────────┐
│   ESP32     │ ◄──────────────────► │  Web Server  │ ◄──────────────────────► │   Browser   │
│  (WiFi)     │    Port 6000/6001    │   (FastAPI)  │                          │  (Dashboard)│
│             │                      └──────────────┘                          └─────────────┘
│  - LED Pin 2│                              │
│  - DHT11    │                              │ ROS2 Topic
│  - UDP Rx   │                              │ (led_cmd)
└─────────────┘                              ▼
                                      ┌──────────────┐
                                      │ ROS2 Bridge  │
                                      │   Node       │
                                      └──────────────┘
```

## 📁 Project Structure

```
ros2_ws/
├── esp_32_with_ros/              # ESP32 PlatformIO project
│   ├── src/
│   │   └── main.cpp              # ESP32 firmware
│   ├── lib/                      # Arduino libraries (DHT, Adafruit)
│   └── platformio.ini            # PlatformIO configuration
│
├── src/
│   └── udp_led_control/          # ROS2 package
│       ├── src/
│       │   └── led_udp_bridge.cpp # ROS2-UDP bridge node
│       ├── CMakeLists.txt
│       └── package.xml
│
└── web_control/                   # Web interface
    ├── main.py                   # FastAPI server
    └── static/
        └── index.html            # Web dashboard
```

## 🔧 Prerequisites

### For ESP32 Development:
- [PlatformIO](https://platformio.org/) (VS Code extension or CLI)
- ESP32 board (tested with Denky32)
- DHT11 sensor
- LED (connected to GPIO 2)
- WiFi network

### For ROS2:
- ROS2 (Humble/Iron/Jazzy) installed
- `rclcpp` and `std_msgs` packages
- CMake 3.8+

### For Web Interface:
- Python 3.8+
- FastAPI and dependencies

## 🚀 Setup Instructions

### 1. ESP32 Firmware Setup

1. **Install PlatformIO:**
   ```bash
   # If using VS Code, install the PlatformIO IDE extension
   # Or install via pip:
   pip install platformio
   ```

2. **Configure WiFi Settings:**
   Edit `esp_32_with_ros/src/main.cpp` and update:
   ```cpp
   const char* WIFI_SSID = "YOUR_WIFI_SSID";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   ```

3. **Configure Network Settings:**
   Update IP addresses in `main.cpp`:
   ```cpp
   IPAddress local_IP(192, 168, 1, 110);  // ESP32 static IP
   const char* ORANGE_PI_IP = "192.168.1.103";  // Server IP
   ```

4. **Upload Firmware:**
   ```bash
   cd esp_32_with_ros
   pio run --target upload
   ```

5. **Monitor Serial Output:**
   ```bash
   pio device monitor
   ```
   You should see WiFi connection status and UDP port information.

### 2. ROS2 Package Setup

1. **Build the ROS2 workspace:**
   ```bash
   cd ros2_ws
   colcon build --packages-select udp_led_control
   source install/setup.bash  # On Linux/Mac
   # On Windows: install\setup.bat
   ```

2. **Configure ESP32 IP (if different from default):**
   ```bash
   ros2 run udp_led_control led_udp_bridge --ros-args -p esp_ip:=192.168.1.110 -p esp_port:=6000
   ```

3. **Control LED via ROS2:**
   ```bash
   # Turn LED ON
   ros2 topic pub /led_cmd std_msgs/msg/Bool "data: true" --once
   
   # Turn LED OFF
   ros2 topic pub /led_cmd std_msgs/msg/Bool "data: false" --once
   ```

### 3. Web Interface Setup

1. **Install Python Dependencies:**
   ```bash
   cd web_control
   pip install fastapi uvicorn websockets
   ```

2. **Configure ESP32 IP:**
   Edit `web_control/main.py` and update:
   ```python
   ESP_IP = "192.168.1.110"  # Match ESP32 static IP
   ESP_LED_PORT = 6000
   DHT_LISTEN_PORT = 6001
   ```

3. **Start the Web Server:**
   ```bash
   cd web_control
   uvicorn main:app --host 0.0.0.0 --port 8000
   ```

4. **Access the Dashboard:**
   Open your browser and navigate to:
   ```
   http://localhost:8000
   ```
   Or if running on a remote machine:
   ```
   http://YOUR_SERVER_IP:8000
   ```

## 🎮 Usage

### Web Dashboard

- **LED Control:** Click "Turn ON" or "Turn OFF" buttons to control the ESP32 LED
- **Sensor Data:** Temperature and humidity readings update automatically every 2 seconds

### ROS2 Control
```bash
# Subscribe to see current LED state (if implemented)
ros2 topic echo /led_cmd

# Publish LED commands
ros2 topic pub /led_cmd std_msgs/msg/Bool "data: true" --once
```

### Direct UDP Testing
You can test UDP communication directly:
```bash
# Send LED ON command
echo "LED:1" | nc -u 192.168.1.110 6000

# Send LED OFF command
echo "LED:0" | nc -u 192.168.1.110 6000
```

## 🔌 Hardware Connections

### ESP32 Pinout:
- **GPIO 2** → LED (with appropriate resistor)
- **GPIO 4** → DHT11 Data pin
- **3.3V** → DHT11 VCC
- **GND** → DHT11 GND and LED cathode

### DHT11 Connection:
```
DHT11    ESP32
VCC   →  3.3V
Data  →  GPIO 4
GND   →  GND
```

**Note:** Add a 4.7kΩ pull-up resistor between DHT11 Data pin and VCC for reliable operation.

## ⚙️ Configuration

### Network Ports:
- **UDP LED Control:** Port 6000 (ESP32 receives, server sends)
- **UDP DHT Data:** Port 6001 (ESP32 sends, server receives)

### Default IP Addresses:
- **ESP32:** 192.168.1.110 (static)
- **Server/Orange Pi:** 192.168.1.103 (update in ESP32 code)

### Update Interval:
- DHT11 data is sent every 2000ms (2 seconds)

## 🐛 Troubleshooting

### ESP32 Not Connecting to WiFi
- Verify SSID and password in `main.cpp`
- Check WiFi signal strength
- Ensure router supports 2.4GHz (ESP32 doesn't support 5GHz)

### UDP Commands Not Working
- Verify ESP32 and server are on the same network
- Check firewall settings (UDP ports 6000, 6001)
- Confirm IP addresses match in all configuration files
- Use serial monitor to see UDP packet reception

### DHT11 Not Reading
- Check wiring connections
- Verify DHT11 is powered (3.3V or 5V)
- Add a 4.7kΩ pull-up resistor between Data and VCC
- Check serial output for "Failed to read DHT!" errors

### Web Interface Not Loading
- Ensure FastAPI server is running
- Check if port 8000 is available
- Verify static files directory exists
- Check browser console for WebSocket errors

### ROS2 Node Not Working
- Ensure ROS2 workspace is sourced
- Verify package is built: `colcon build`
- Check ESP32 IP parameter matches actual IP
- Monitor ROS2 logs: `ros2 run udp_led_control led_udp_bridge`

## 📝 Protocol Details

### UDP LED Command Format:
```
LED:1  → Turn LED ON
LED:0  → Turn LED OFF
```

### UDP DHT Data Format:
```
DHT:25.50,60.30  → Temperature: 25.50°C, Humidity: 60.30%
```

### WebSocket Message Format:
**To Server (LED Control):**
```json
{"type": "led", "value": true}
```

**From Server (DHT Data):**
```json
{"type": "dht", "temperature": 25.50, "humidity": 60.30}
```

## 📚 Dependencies

### ESP32 Libraries:
- `WiFi` (ESP32 built-in)
- `WiFiUdp` (ESP32 built-in)
- `DHT sensor library` (v1.4.6)
- `Adafruit Unified Sensor` (v1.1.15)

### ROS2 Dependencies:
- `rclcpp`
- `std_msgs`

### Python Dependencies:
- `fastapi`
- `uvicorn`
- `websockets`

## 📄 License

See individual component licenses:
- ESP32 code: Check library licenses in `esp_32_with_ros/lib/`
- ROS2 package: See `package.xml`
- Web interface: See respective Python package licenses

## 👤 Author

**MD SHAZAN MAHMUD ARPON**

Email: arponarpon007@gmail.com

## 🤝 Contributing

Feel free to submit issues, fork the repository, and create pull requests for any improvements.

## 📞 Support

For issues or questions, please open an issue on the repository or contact the author.

---

**Note:** Make sure all devices (ESP32, server, and client) are on the same local network for proper communication.

