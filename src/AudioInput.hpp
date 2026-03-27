#pragma once

#include <miniaudio.h>
#include <cmath>

class AudioInput {
public:
    AudioInput();
    ~AudioInput();
    void start();
    void stop();
    float getAmplitude() const { return amplitude; }

private:
    ma_device device;
    float amplitude = 0.0f;
    static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
};