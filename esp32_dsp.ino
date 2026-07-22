#include <ESP_I2S.h>
#include <wav_header.h>

#include <Adafruit_TinyUSB.h>
#define I2S_DOUT 21
#define I2S_BCLK 37
#define I2S_LRC 36 

#define SAMPLE_RATE 48000
#define SAMPLE_BITS 32

Adafruit_USBD_Audio usb_audio;

I2SClass i2s;
i2s_mode_t i2s_mode = I2S_MODE_STD;
i2s_data_bit_width_t bps = I2S_DATA_BIT_WIDTH_32BIT;
i2s_slot_mode_t slot = I2S_SLOT_MODE_STEREO;


void setup() {
  
  Serial.begin(115200);
  // configure I2S - void I2SClass::setPins(int8_t bclk, int8_t ws, int8_t dout, int8_t din, int8_t mclk) {
  i2s.setPins(I2S_BCLK, I2S_LRC, I2S_DOUT);

  while (!i2s.begin(i2s_mode, SAMPLE_RATE, bps, slot)) {
    Serial.println("Failed to initialize I2S!");
    while (1)
  }


  // configure USB audio
  if(!TinyUSBDevice.begin()) {
    while(1);
  }

  usb_audio.setWriteCallback(writeCB);

  usb_audio.begin(SAMPLE_RATE, 2, SAMPLE_BITS);
  if (TinyUSBDevice.mounted()) {
      TinyUSBDevice.detach();
      delay(10);
      TinyUSBDevice.attach();
    }



}

void loop() {
  #ifdef TINYUSB_NEED_POLLING_TASK
  TinyUSBDevice.task();
  #endif

}

size_t writeCB(const uint8_t* data, size_t len, Adafruit_USBD_Audio& ref) {
  // dsp goes here

  // write to I2S
  size_t n_written = i2s.write(data, len);

  // returns the amount written (and convert to bytes)
  return n_written * 2 *  sizeof(int32_t);
}

