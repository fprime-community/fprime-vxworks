// ======================================================================
// \title VxWorks/Os/selection/TaskSelection.hpp
// \brief selects the VxWorks implementation of Os::Task
//
// Installed as config/TaskSelection.hpp when the implementation is chosen (CHOOSES_IMPLEMENTATIONS).
// ======================================================================
#ifndef CONFIG_TASKSELECTION_HPP
#define CONFIG_TASKSELECTION_HPP

#include <VxWorks/Os/Task.hpp>

namespace Os {
namespace Selected {
using Task = VxWorks::Task::VxWorksTask;
}  // namespace Selected
}  // namespace Os

#endif  // CONFIG_TASKSELECTION_HPP
