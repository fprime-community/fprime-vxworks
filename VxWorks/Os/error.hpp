// ======================================================================
// \title VxWorks/Os/error.hpp
// \brief header for VxWorks errno conversion
// ======================================================================
#ifndef OS_VXWORKS_ERRNO_HPP
#define OS_VXWORKS_ERRNO_HPP

#include <vxWorks.h>
#include "Os/Interfaces/ConditionVariableInterface.hpp"
#include "Os/Interfaces/MutexInterface.hpp"
#include "Os/Interfaces/TaskInterface.hpp"

namespace Os {
namespace VxWorks {

//! Convert an vxworks task representation of an error to the Os::Task::Status representation.
//! \param vxworks_status: errno representation of the error
//! \return: Os::Task::Status representation of the error
//!
Os::TaskInterface::Status vxworks_status_to_task_status(int vxworks_status);

//! Convert a VxWorks return status (int) for mutex operations to the Os::Mutex::Status representation.
//! \param vxworks_status: return status
//! \return: Os::Mutex::Status representation of the error
//!
Os::MutexInterface::Status vxworks_status_to_mutex_status(int vxworks_status);

//! Convert a VxWorks return status (int) for Conditional Variable operations to the Os::ConditionVariable::Status
//! representation.
//! \param vxworks_status: return status
//! \return: Os::ConditionVariable::Status representation of the error
//!
Os::ConditionVariableInterface::Status vxworks_status_to_conditional_status(int vxworks_status);

}  // namespace VxWorks
}  // namespace Os
#endif
