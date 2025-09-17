# ESP32 DHT11 MongoDB Project

This project demonstrates how to use an ESP32 microcontroller to read temperature and humidity data from a DHT11 sensor and send the data to a MongoDB server for storage.

## Project Structure

```
esp32-dht11-mongodb
├── main
│   ├── dht11_mongodb.c       # Main application logic
│   └── CMakeLists.txt        # Build configuration for the main application
├── components
│   └── dht
│       ├── dht.c             # DHT11 sensor interaction implementation
│       ├── dht.h             # Header file for DHT11 functions
│       └── CMakeLists.txt    # Build configuration for the DHT component
├── CMakeLists.txt            # Top-level build configuration
├── Makefile                   # Build commands and targets
└── README.md                  # Project documentation
```

## Requirements

- ESP32 development board
- DHT11 sensor
- MongoDB server (can be local or cloud-based)
- ESP-IDF framework

## Setup Instructions

1. **Clone the Repository**: Clone this project to your local machine.

2. **Install ESP-IDF**: Follow the official ESP-IDF installation guide to set up the development environment.

3. **Connect the DHT11 Sensor**: Connect the DHT11 sensor to GPIO4 of the ESP32.

4. **Configure WiFi Credentials**: Update the WiFi credentials in the `dht11_mongodb.c` file to connect to your network.

5. **Build the Project**: Navigate to the project directory and run the following command to build the project:
   ```
   idf.py build
   ```

6. **Flash the Firmware**: After building, flash the firmware to your ESP32:
   ```
   idf.py -p (PORT) flash
   ```

7. **Monitor Output**: Use the monitor to view the output from the ESP32:
   ```
   idf.py -p (PORT) monitor
   ```

## Usage

Once the ESP32 is connected to WiFi and the DHT11 sensor is operational, the device will read temperature and humidity data every 10 seconds and send it to the specified MongoDB server.

## License

This project is licensed under the MIT License. See the LICENSE file for more details.