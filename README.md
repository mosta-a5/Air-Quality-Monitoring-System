\# Air Quality Monitoring System (AQMS)



This Arduino-based project monitors air quality using the MQ135 sensor, along with temperature and humidity using the DHT11 sensor. It displays data on an OLED screen and uses LEDs and a buzzer to indicate air quality levels.



\## 🛠️ Components Used

\- Arduino Uno

\- MQ135 Gas Sensor

\- DHT11 Temperature \& Humidity Sensor

\- OLED Display (SSD1306)

\- Buzzer

\- Red, Yellow, Green LEDs

\- Resistors, Breadboard, Jumper Wires



\## 📊 Features

\- Real-time air quality monitoring

\- Temperature and humidity display

\- Visual alerts using LEDs

\- Audible alerts using buzzer

\- OLED display for user interface



\## 🚦 Air Quality Levels

\- \*\*Good\*\*: MQ135 < 480 → Green LED

\- \*\*Moderate\*\*: MQ135 < 700 → Yellow LED

\- \*\*Poor\*\*: MQ135 ≥ 700 → Red LED + Buzzer



\## 🔧 How to Use

1\. Connect all components as per the connections file.

2\. Upload the `AQMS.ino` sketch to your Arduino.

3\. Power the system and observe the OLED display and LED indicators.



\#Notes

-It's preferable to use an external 5V source

-Adjust the Humidity and Air Quality values to you Standard



