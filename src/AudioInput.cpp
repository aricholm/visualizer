#include "AudioInput.hpp"

AudioInput::AudioInput() {
    ma_device_config config = ma_device_config_init(ma_device_type_capture);
    config.capture.format = ma_format_f32;
    config.capture.channels = 1;
    config.dataCallback = data_callback;
    config.pUserData = this;
    ma_device_init(NULL, &config, &device);
}

AudioInput::~AudioInput() {
    ma_device_uninit(&device);
}

void AudioInput::start() {
    ma_device_start(&device);
}

void AudioInput::stop() {
    ma_device_stop(&device);
}

void AudioInput::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    AudioInput* self = static_cast<AudioInput*>(pDevice->pUserData);
    const float* input = static_cast<const float*>(pInput);
    float sum = 0.0f;
    for (ma_uint32 i = 0; i < frameCount; ++i) {
        sum += input[i] * input[i];
    }
    self->amplitude = std::sqrt(sum / frameCount);
}