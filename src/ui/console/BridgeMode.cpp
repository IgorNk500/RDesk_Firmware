/* console/BridgeMode.cpp
 * Console and backend loader for Bridge mode
 *
 * BRIDGE MODE
 */
#include "BridgeMode.hpp"

#include "backend/rnode.hpp"
using namespace RNode;

// Reticulum Bridge namespace
namespace ReticulumBridge {

    BridgeMode::BridgeMode(const char* n_title) : BaseConsole(n_title), status(false) {}

    bool BridgeMode::begin() {

    }

    bool BridgeMode::stop() {

    }

    void BridgeMode::onOpen(SmoothUI&)  { this->begin(); }
    void BridgeMode::onClose(SmoothUI&) { this->stop();  }

    BridgeMode bridgeMode = {};
    
} // namespace ReticulumBridge