// ======================================================================
// \title VxWorks/Os/selection/ConsoleSelection.hpp
// \brief selects the VxWorks implementation of Os::Console
//
// Installed as config/ConsoleSelection.hpp when the implementation is chosen (CHOOSES_IMPLEMENTATIONS).
// ======================================================================
#ifndef CONFIG_CONSOLESELECTION_HPP
#define CONFIG_CONSOLESELECTION_HPP

#include <VxWorks/Os/Console.hpp>

namespace Os {
namespace Selected {
using Console = VxWorks::Console::VxWorksConsole;
}  // namespace Selected
}  // namespace Os

#endif  // CONFIG_CONSOLESELECTION_HPP
