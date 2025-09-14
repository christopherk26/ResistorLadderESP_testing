## ESP32 Resistor-Ladder Keypad

This project shows how to connect **five push buttons** to a single ADC pin on an ESP32 using a simple **resistor ladder** (voltage divider). This is a test for a component for a larger project. Five 2.2 kΩ resistors create evenly spaced tap voltages between 0 V and 3.3 V. Each button links one tap (or 3.3 V for the top button) to a common line, which is tied to an ESP32 ADC input (GPIO 39) through a small series resistor. A 1 MΩ pull-down and 100 nF capacitor keep the line stable when no button is pressed. The Arduino sketch reads the ADC value, applies thresholds, and logs which button was pressed.

This setup is ideal when GPIO pins are limited: it lets you read multiple buttons on one analog channel. Just wire the ladder, add the pull-down and capacitor, upload the code, and open the Serial Monitor to see button numbers and raw voltages.

Here is a photo.

<img width="1084" height="697" alt="Screenshot 2025-09-14 at 2 57 21 AM" src="https://github.com/user-attachments/assets/bb2607bb-cbb1-439e-9258-f5b862bdd64f" />
