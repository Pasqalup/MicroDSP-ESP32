#include "AudioTools.h"
#include "AudioTools/Communication/USB/USBAudioStream.h"

#include <ESP_I2S.h>
#include <wav_header.h>

#include "dspStream.h"

#define I2S_DOUT 21
#define I2S_BCLK 37
#define I2S_LRC 36 

#define SAMPLE_RATE 48000
#define SAMPLE_BITS 32

 

AudioInfo info(
  SAMPLE_RATE, // sample rate
  2,           // number of channels
  SAMPLE_BITS  // bits per sample
);

I2SClass i2s;
i2s_data_bit_width_t bps = I2S_DATA_BIT_WIDTH_32BIT;
i2s_mode_t i2s_mode = I2S_MODE_STD;
i2s_slot_mode_t slot = I2S_SLOT_MODE_STEREO;
DSPStream<int32_t> dspStream;
USBAudioStream in;
StreamCopy copier(dspStream, in);
void setup() {
  
  Serial.begin(115200);
  // configure I2S
  i2s.setPins(I2S_BCLK, I2S_LRC, I2S_DOUT);
  while (!i2s.begin(i2s_mode, SAMPLE_RATE, bps, slot)) {
    Serial.println("Failed to initialize I2S!");
    while (1);
  }


  // configure USB audio
  if (!TinyUSBDevice.isInitialized()) {
    TinyUSBDevice.begin(0);
  }
  auto config = in.defaultConfig(RX_MODE);
  config.copyFrom(info);
  in.begin(config);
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
