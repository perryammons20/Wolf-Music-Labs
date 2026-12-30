#include "AudioEngine.h"
#include "miniaudio.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <memory>

namespace wml {
namespace {
constexpr double kTwoPi = 6.28318530717958647692;
}

struct AudioEngine::Impl {
    ma_device device{};
    bool deviceInitialised = false;
    std::atomic<bool> running{false};
    std::atomic<bool> testToneEnabled{false};
    std::atomic<float> masterGain{0.20f};
    std::atomic<float> frequencyHz{440.0f};
    double sampleRate = 48000.0;
    double phase = 0.0;
    AudioEngine* owner = nullptr;

    static void audioCallback(ma_device* device, void* output,
                              const void* /*input*/, ma_uint32 frameCount) {
        auto* state = static_cast<Impl*>(device->pUserData);
        if (state != nullptr && state->owner != nullptr) {
            state->owner->render(static_cast<float*>(output), frameCount,
                                 device->playback.channels);
        }
    }
};

AudioEngine::AudioEngine() : impl_(std::make_unique<Impl>()) {
    impl_->owner = this;
}

AudioEngine::~AudioEngine() {
    stop();
}

bool AudioEngine::start() {
    if (impl_->running.load()) {
        return true;
    }

    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;
    config.playback.channels = 2;
    config.sampleRate = 48000;
    config.dataCallback = Impl::audioCallback;
    config.pUserData = impl_.get();

    if (ma_device_init(nullptr, &config, &impl_->device) != MA_SUCCESS) {
        return false;
    }
    impl_->deviceInitialised = true;
    impl_->sampleRate = static_cast<double>(impl_->device.sampleRate);

    if (ma_device_start(&impl_->device) != MA_SUCCESS) {
        ma_device_uninit(&impl_->device);
        impl_->deviceInitialised = false;
        return false;
    }

    impl_->running.store(true);
    return true;
}

void AudioEngine::stop() noexcept {
    if (impl_ && impl_->deviceInitialised) {
        ma_device_stop(&impl_->device);
        ma_device_uninit(&impl_->device);
        impl_->deviceInitialised = false;
    }
    if (impl_) {
        impl_->running.store(false);
    }
}

bool AudioEngine::isRunning() const noexcept {
    return impl_->running.load();
}

void AudioEngine::setTestToneEnabled(bool enabled) noexcept {
    impl_->testToneEnabled.store(enabled);
}

void AudioEngine::setMasterGain(float gain) noexcept {
    impl_->masterGain.store(std::clamp(gain, 0.0f, 1.0f));
}

void AudioEngine::setFrequency(float hz) noexcept {
    impl_->frequencyHz.store(std::clamp(hz, 20.0f, 20000.0f));
}

void AudioEngine::render(float* output, std::uint32_t frameCount,
                         std::uint32_t channelCount) noexcept {
    if (output == nullptr || channelCount == 0) {
        return;
    }

    const bool toneOn = impl_->testToneEnabled.load();
    const float gain = impl_->masterGain.load();
    const double increment =
        kTwoPi * static_cast<double>(impl_->frequencyHz.load()) / impl_->sampleRate;

    for (std::uint32_t frame = 0; frame < frameCount; ++frame) {
        const float sample = toneOn
            ? static_cast<float>(std::sin(impl_->phase)) * gain
            : 0.0f;

        impl_->phase += increment;
        if (impl_->phase >= kTwoPi) {
            impl_->phase -= kTwoPi;
        }

        for (std::uint32_t channel = 0; channel < channelCount; ++channel) {
            output[static_cast<std::size_t>(frame) * channelCount + channel] = sample;
        }
    }
}

} // namespace wml
