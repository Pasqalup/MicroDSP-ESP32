#pragma once
#include <AudioTools.h>
#include <ESP_I2S.h>
#include "filters.h"

namespace audio_tools {

template<typename T = int16_t>
class DSPStream : public AudioStream
{
    public:
        DSPStream() = default;
        ~DSPStream() { end(); }
        I2SClass* i2s = nullptr;


        bool begin(uint32_t sampleRate, uint8_t bitsPerSample, I2SClass& i2sInstance) {
            sr = sampleRate;
            bps = bitsPerSample;
            i2s = &i2sInstance;
            return true;
        }
        void end() {
            if (i2s) {
                i2s->end();
                i2s = nullptr;
            }
        }
        virtual size_t write(const uint8_t* buffer, size_t size) {
            // convert the buffer to the appropriate type and process it
            T* data = (T*)buffer; // cast to T* for processing
            //separate channels and apply filters
            size_t samples_per_channel = size / (sizeof(T) * 2); // assuming stereo

            T* left = data; // left channel starts at the beginning of the buffer
            T* right = data + 1; // right channel starts at the second sample
            for (size_t i = 0; i < samples_per_channel; ++i) {
                // apply filters to left and right channels
                *left = processLeft(*left);
                *right = processRight(*right);

                // advance to the next pair of samples
                left+=2;
                right+=2;
            }

            // data has been processed in-place, now convert to uint8_t and write it to I2S
            return i2sWrite((const uint8_t*)buffer, size);
        }
        virtual int available() {
            if (!i2s) return 0;
            return i2s->available();
        }
        




    private:
        uint32_t sr;
        uint8_t bps;

        size_t i2sWrite(const uint8_t* buffer, size_t size) {
            if (!i2s) return 0;
            return i2s->write(buffer, size);
        }

        T processLeft(T sample) {
            // apply pregain
            sample = sample * pregain;
            // apply the biquad filters to the left channel sample
            for (int i = 0; i < sizeof(filtersL)/sizeof(filtersL[0]); ++i) {
                sample = processBiquad(filtersL[i], sample);
            }
            return sample;
        }
        T processRight(T sample) {
            // apply pregain
            sample = sample * pregain;
            // apply the biquad filters to the right channel sample
            for (int i = 0; i < sizeof(filtersR)/sizeof(filtersR[0]); ++i) {
                sample = processBiquad(filtersR[i], sample);
            }
            return sample;
        }

};




}