// ======================================================================
// \title VxWorks/Os/error.cpp
// \brief implementation for VxWorks errno conversion
// ======================================================================
#include "VxWorks/Os/error.hpp"
#include <condVarLib.h>  // Needed for condition-var's errno

namespace Os {
namespace VxWorks {

TaskInterface::Status vxworks_status_to_task_status(int vxworks_status) {
    TaskInterface::Status status = TaskInterface::Status::UNKNOWN_ERROR;
    switch (vxworks_status) {
        case VXWORKS_OK:
            status = TaskInterface::Status::OP_OK;
            break;
        default:
            status = TaskInterface::Status::UNKNOWN_ERROR;
            break;
    }
    return status;
}

MutexInterface::Status vxworks_status_to_mutex_status(int vxworks_status) {
    MutexInterface::Status status = MutexInterface::Status::ERROR_OTHER;
    switch (vxworks_status) {
        case VXWORKS_OK:
            status = MutexInterface::Status::OP_OK;
            break;
        default:
            status = MutexInterface::Status::ERROR_OTHER;
            break;
    }
    return status;
}

ConditionVariableInterface::Status vxworks_status_to_conditional_status(int vxworks_status) {
    ConditionVariableInterface::Status status = ConditionVariableInterface::Status::ERROR_OTHER;
    switch (vxworks_status) {
        case VXWORKS_OK:
            status = ConditionVariableInterface::Status::OP_OK;
            break;
        case S_semLib_INVALID_OPERATION:
            status = ConditionVariableInterface::Status::ERROR_MUTEX_NOT_HELD;
            break;
        case S_condVarLib_INVALID_OPERATION:
            status = ConditionVariableInterface::Status::ERROR_DIFFERENT_MUTEX;
            break;
        default:
            status = ConditionVariableInterface::Status::ERROR_OTHER;
            break;
    }
    return status;
}

}  // namespace VxWorks
}  // namespace Os
