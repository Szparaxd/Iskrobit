#ifndef ISKROBIT_P2_CONFIG_CODEX_H
#define ISKROBIT_P2_CONFIG_CODEX_H

#include "p2_logic.codex.h"

namespace config {

constexpr bool CoverIncreasesDelta = true;  // T-IR: true, O5: false.
constexpr bool UseCoverSwitch = false;  // D11 to GND with cover open.
constexpr bool PrintDiagnostics = true;
constexpr uint32_t IdleMs = 60000;

// Use measured thresholds for S1–S5. Equal entries disable that channel.
constexpr p2::Threshold Thresholds[p2::ChannelCount] = {
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
};

// Maximum accepted change between the two ambient readings, in ADC counts.
// Initial bench setting. Validate under the intended lighting before use.
constexpr uint16_t AmbientDriftLimit[p2::ChannelCount] = {12, 12, 12, 12, 12};

}  // namespace config

#endif
