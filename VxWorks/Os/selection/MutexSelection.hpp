// ======================================================================
// \title VxWorks/Os/selection/MutexSelection.hpp
// \brief selects the VxWorks implementation of Os::Mutex
//
// Installed as config/MutexSelection.hpp when the implementation is chosen (CHOOSES_IMPLEMENTATIONS).
// ======================================================================
#ifndef CONFIG_MUTEXSELECTION_HPP
#define CONFIG_MUTEXSELECTION_HPP

#include <VxWorks/Os/Mutex.hpp>

namespace Os {
namespace Selected {
using Mutex = VxWorks::Mutex::VxWorksMutex;
}  // namespace Selected
}  // namespace Os

#endif  // CONFIG_MUTEXSELECTION_HPP
