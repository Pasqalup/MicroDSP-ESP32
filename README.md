# MicroDSP-ESP32
This is the code repository for the MicroDSP project, based on the ESP32-S3 microcontroller.

# Requirements
- Arduino IDE 
- ESP32 board support package installed in Arduino IDE (Follow [Installing using Arduino IDE](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html))

# How to use
1. Clone this repository into your Arduino IDE projects folder (Usually Documents/Arduino).
2. Open the `esp32_dsp.ino` file in Arduino IDE.
3. Run `python filters_generator.py your-equalizerAPO-filters.txt` to generate the `filters.h` file. Only supports pregain and 10 bands of filters.
4. Upload the code to your ESP32-S3 board. (Guide coming soon)