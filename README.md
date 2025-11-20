💊 Smart Pill Dispenser

An IoT-based medication management system built with **ESP32**, designed to dispense pills at scheduled times and ensure patient acknowledgment. This project is ideal for elderly care, chronic illness management, and remote health monitoring.


 🚀 Features
- **Scheduled Dispensing**: Uses RTC DS3231 for accurate timekeeping.
- **Multi-Slot Control**: 3 servo motors manage separate pill compartments.
- **Patient Alerts**: Buzzer notifies when it’s time to take medication.
- **Acknowledgment System**: Push button records patient confirmation.
- **Fast Test Mode**: Pills dispensed every 30 seconds for simulation/debugging.
- **Logging**: Tracks slot number, timestamp, and acknowledgment status.


🛠️ Hardware Components
- ESP32 microcontroller  
- RTC DS3231 module (I2C communication)  
- 3 × Servo motors (GPIO 18, 19, 23)  
- Buzzer (GPIO 25)  
- Push button (GPIO 26)  


 ⚙️ Software & Simulation
- **Platform**: Arduino IDE / Wokwi Simulator  
- **Libraries Used**:
  - `Wire.h` (I2C communication)
  - `RTClib.h` (RTC DS3231)
  - `Servo.h` (servo motor control)


 🕒 Scheduling Logic
- **Fast Test Mode**: Dispenses every 30 seconds (for demo/testing).  
- **Normal Mode**: Configurable pill times (e.g., 9:00, 14:00, 21:00).  


 📊 Workflow
1. RTC checks current time.  
2. At scheduled time, servo dispenses pill.  
3. Buzzer alerts patient (5 beeps).  
4. System waits 10 seconds for button press.  
5. Logs whether pill was acknowledged.  



🔮 Future Enhancements
- Firebase/Cloud logging for remote monitoring  
- OLED display for real-time status  
- Mobile app integration for notifications  


 🎥 Demo
👉 [View Simulation on Wokwi](https://wokwi.com/projects/446151097206447105)
