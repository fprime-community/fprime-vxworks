#include <sysLib.h>
#include <taskLib.h>  // need it for VX_FP_TASK
#include <vxWorks.h>

#include <unistd.h>
#include <cerrno>
#include <climits>
#include <cstring>

#include "Fw/Types/Assert.hpp"
#include "Fw/Types/BasicTypes.hpp"

#include "VxWorks/Os/Task.hpp"

namespace Os {
namespace VxWorks {
namespace Task {

//!< This static function implements the
//!< FUNCPTR signature required by VxWorks7 and calls the routine
//!< with the provides arg. This wrapper function is expected to be
//!< passed in to taskCreate.
static int myRoutineWrapper(Os::TaskInterface::taskRoutine routine,  //!< Routine that should run in a thread
                            void* arg                                //!< Argument passed to the routine
) {
    routine(arg);
    return OK;
}

void VxWorksTask::onStart() {}

bool VxWorksTask::isCooperative() {
    return false;
}

Os::TaskInterface::Status VxWorksTask::start(const Arguments& arguments) {
    FW_ASSERT(arguments.m_routine != nullptr);

    // Get taskName into a non-const variable because that is what
    // VxWorks' taskCreate wants.
    char taskName[Os::TaskString::BUFFER_SIZE(Os::TaskString::STRING_SIZE)];
    auto minimumStringSize = FW_MIN(sizeof(taskName), arguments.m_name.getCapacity());
    memcpy(taskName, arguments.m_name.toChar(), minimumStringSize);

    if (arguments.m_stackSize == Os::TaskInterface::TASK_DEFAULT) {
        return Os::TaskInterface::Status::INVALID_STACK;
    }

    if (arguments.m_priority == Os::TaskInterface::TASK_PRIORITY_DEFAULT) {
        return Os::TaskInterface::Status::INVALID_PRIORITY;
    }

    this->m_handle.m_task_descriptor = taskCreate(
        taskName, static_cast<int>(arguments.m_priority), VX_FP_TASK, static_cast<size_t>(arguments.m_stackSize),
        reinterpret_cast<FUNCPTR>(myRoutineWrapper), reinterpret_cast<_Vx_usr_arg_t>(arguments.m_routine),
        reinterpret_cast<_Vx_usr_arg_t>(arguments.m_routine_argument), 0, 0, 0, 0, 0, 0, 0, 0);

    if (this->m_handle.m_task_descriptor == TASK_ID_NULL) {
        return Os::TaskInterface::Status::UNKNOWN_ERROR;
    }

#ifdef _WRS_CONFIG_SMP
    // when cpuAffinity is set to TASK_DEFAULT, the affinity will be assigned by the scheduler
    if (arguments.m_cpuAffinity != Os::TaskInterface::TASK_DEFAULT) {
        cpuset_t aff;

        CPUSET_ZERO(aff);
        CPUSET_SET(aff, arguments.m_cpuAffinity);

        if (taskCpuAffinitySet(this->m_handle.m_task_descriptor, aff) == ERROR) {
            /* Either CPUs are not enabled or we are in UP mode */
            (void)taskDelete(this->m_handle.m_task_descriptor);
            return Os::TaskInterface::Status::INVALID_AFFINITY;
        }
    }
#endif

    // Activate task
    if (taskActivate(this->m_handle.m_task_descriptor) == ERROR) {
        return Os::TaskInterface::Status::UNKNOWN_ERROR;
    }

    return Os::TaskInterface::Status::OP_OK;
}

Os::TaskInterface::Status VxWorksTask::join() {
    // There is no task join in taskLib.
    return Os::TaskInterface::Status::JOIN_ERROR;
    ;
}

TaskHandle* VxWorksTask::getHandle() {
    return &this->m_handle;
}

void VxWorksTask::suspend(Os::TaskInterface::SuspensionType /*suspensionType*/) {
    STATUS status = taskSuspend(this->m_handle.m_task_descriptor);
    FW_ASSERT(status == VXWORKS_OK, static_cast<FwAssertArgType>(status));
}

void VxWorksTask::resume() {
    STATUS status = taskResume(this->m_handle.m_task_descriptor);
    FW_ASSERT(status == OK, static_cast<FwAssertArgType>(status));
}

Os::TaskInterface::Status VxWorksTask::_delay(const Fw::TimeInterval& interval) {
    // Lookup the number of clock ticks for the specified number of usec.
    // Use the ticks to call the task delay function call.
    Os::TaskInterface::Status status = Os::TaskInterface::DELAY_ERROR;

    U64 usec = static_cast<U64>(interval.getSeconds()) * 1000000 + interval.getUSeconds();
    // Round up to whole ticks and add 1 since task delays rely on system clock tick interrupts.
    // Zero usec delay yields zero ticks
    U32 ticks = (usec == 0) ?
        0 :
        static_cast<U32>((usec * sysClkRateGet() + 999999) / 1000000) + 1;

    if (taskDelay(ticks) == OK) {
        status = Os::TaskInterface::OP_OK;
    }

    return status;
}

}  // end namespace Task
}  // end namespace VxWorks
}  // end namespace Os
