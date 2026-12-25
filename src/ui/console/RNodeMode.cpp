/* console/RNodeMode.cpp
 * Console and backend loader for RNode mode
 *
 * RNODE MODE
 */
#include "RNodeMode.hpp"

#include <ui_specials.h>

#include "backend/rnode.hpp"
//using namespace RNode;

// Reticulum Bridge namespace
namespace ReticulumBridge {

    RNodeMode::RNodeMode(const char* n_title) : BaseConsole(n_title), status(false) {}

    bool RNodeMode::begin() {
        if (status) return false;
         
        this->println("========");
        this->println(log_info("Starting RNode..."));
        this->print('\n');

        // Prepare logger
        this->println(log_info("Preparing logger..."));
        RNode::set_console(this);

        this->println(log_info("Preparing complete; Running entry"));
        status = true;
        return RNode::begin();
    }

    bool RNodeMode::stop() {
        if (!status) return false;
        return RNode::end();
    }

    void RNodeMode::onOpen()  { this->begin(); }
    void RNodeMode::onClose() { this->stop();  }


    RNodeMode rnodeMode = {};

} // namespace ReticulumBridge
