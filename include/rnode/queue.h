// rnode/queue.h
// Queue struct for RNode backend
#pragma once
#include <cstdint>
#include <cstddef>

#include <rnode/commands.h>
#include <config.h>

namespace RNode {

    // RNodeCommand with payload
    struct Command {
        RNodeCommand command;                       // Command type
        uint8_t payload[CONFIG_RNODE_DATA_MAX_LEN]; // Payload (params) data
        size_t payload_len;                         // Payload (params) length
    };
    

} // namespace RNode
