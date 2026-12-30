#pragma once

#include <cstdint>

namespace wml {

// Internal DSP plug-in contract. Host owns processor lifetime and calls
// prepare/process/reset. External formats (VST3, AU, CLAP) require separate
// adapters and SDK/licensing/platform work; this interface is not itself a
// claim of compatibility with those formats.
class PluginProcessor {
public:
    virtual ~PluginProcessor() = default;
    virtual const char* pluginId() const noexcept = 0;
    virtual const char* displayName() const noexcept = 0;
    virtual void prepare(double sampleRate, std::uint32_t maxBlockSize,
                         std::uint32_t channels) = 0;
    virtual void process(float* const* channels, std::uint32_t channelCount,
                         std::uint32_t frames) noexcept = 0;
    virtual void reset() noexcept = 0;
};

} // namespace wml
