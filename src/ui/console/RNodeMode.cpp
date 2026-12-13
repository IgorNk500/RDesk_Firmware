/* console/RNodeMode.cpp
 * Console and backend loader for RNode mode
 *
 * RNODE MODE
 */
#include "RNodeMode.hpp"

#include <ui_specials.h>

#include "backend/rnode.hpp"
using namespace RNode;

// Reticulum Bridge namespace
namespace ReticulumBridge {

    RNodeMode::RNodeMode(const char* n_title) : BaseConsole(n_title), status(false) {}

    bool RNodeMode::begin() {
        this->println("========");
        this->println(log_info("Starting RNode..."));
        this->print('\n');

        // Prepare logger
        this->println(log_info("Preparing logger..."));
        set_console(this);

        this->println(log_info("Preparing complete; Running entry"));
        status = true;
        return begin();
    }

    bool RNodeMode::stop() {
        if (!status) return false;
        return end();
    }

    void RNodeMode::onOpen(SmoothUI&)  { this->begin(); }
    void RNodeMode::onClose(SmoothUI&) { this->stop();  }


    RNodeMode rnodeMode = {};

} // namespace ReticulumBridge