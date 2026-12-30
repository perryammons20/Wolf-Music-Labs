#pragma once

#include <cstdint>
#include <memory>

namespace wml {

class AudioEngine final {
public:
    AudioEngine();
    ~AudioEngine();

    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;

    bool start();
    void stop() noexcept;
    bool isRunning() const noexcept;

    void setTestToneEnabled(bool enabled) noexcept;
    void setMasterGain(float gain) noexcept;
    void setFrequency(float hz) noexcept;

    // Real-time callback entry point: no allocations, locks, file I/O,
    // logging, or UI calls are permitted here.
    void render(float* output, std::uint32_t frameCount,
                std::uint32_t channelCount) noexcept;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace wml
