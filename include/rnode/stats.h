// rnode/stats.h
// Stats cache struct
#pragma once
#include <cstdint>

namespace RNode {

    struct Stats {
        uint32_t rxCount      = 0;
        uint32_t txCount      = 0;
        int16_t  lastRssi     = 0;
        float    lastSnr      = 0.0f;
        float    airtime      = 0.0f; // secs
        bool     radioEnabled = false;
    };

} // namespace RNode
