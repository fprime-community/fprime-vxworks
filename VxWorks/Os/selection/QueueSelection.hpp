// ======================================================================
// \title VxWorks/Os/selection/QueueSelection.hpp
// \brief selects the VxWorks implementation of Os::Queue
//
// Installed as config/QueueSelection.hpp when the implementation is chosen (CHOOSES_IMPLEMENTATIONS).
// ======================================================================
#ifndef CONFIG_QUEUESELECTION_HPP
#define CONFIG_QUEUESELECTION_HPP

#include <VxWorks/Os/Queue.hpp>

namespace Os {
namespace Selected {
using Queue = VxWorks::Queue::VxWorksQueue;
}  // namespace Selected
}  // namespace Os

#endif  // CONFIG_QUEUESELECTION_HPP
