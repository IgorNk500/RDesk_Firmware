/* console/RNodeMode.cpp
 * Console and backend loader for RNode mode
 *
 * RNODE MODE
 */
#include "RNodeMode.hpp"

#include "backend/rnode.hpp"
using namespace RNode;

// Reticulum Bridge namespace
namespace ReticulumBridge {

    RNodeMode::RNodeMode(const char* n_title) : BaseConsole(n_title), status(false) {}

    bool RNodeMode::begin() {

    }

    bool RNodeMode::stop() {

    }

    void RNodeMode::onClose(SmoothUI&) {
        this->stop();
    }

    RNodeMode rnodeMode = {};

} // namespace ReticulumBridge