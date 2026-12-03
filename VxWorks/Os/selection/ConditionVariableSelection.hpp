// ======================================================================
// \title VxWorks/Os/selection/ConditionVariableSelection.hpp
// \brief selects the VxWorks implementation of Os::ConditionVariable
//
// Installed as config/ConditionVariableSelection.hpp when the implementation is chosen (CHOOSES_IMPLEMENTATIONS).
// ======================================================================
#ifndef CONFIG_CONDITIONVARIABLESELECTION_HPP
#define CONFIG_CONDITIONVARIABLESELECTION_HPP

#include <VxWorks/Os/ConditionVariable.hpp>
#include <VxWorks/Os/Mutex.hpp>
#include <config/MutexSelection.hpp>
#include <type_traits>

namespace Os {
namespace Selected {
using ConditionVariable = VxWorks::Mutex::VxWorksConditionVariable;
}  // namespace Selected
}  // namespace Os

// VxWorksConditionVariable::pend reads the handle of the mutex it is given as a VxWorksMutexHandle
static_assert(std::is_same<Os::Selected::Mutex, Os::VxWorks::Mutex::VxWorksMutex>::value,
              "Os_Mutex_VxWorks must supply both Os::Mutex and Os::ConditionVariable");

#endif  // CONFIG_CONDITIONVARIABLESELECTION_HPP
