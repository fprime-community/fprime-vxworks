/**
 * @file TaskUpdater.c
 * @brief Implementation of the VxWorks task priority / CPU affinity updater.
 */

#include "TaskUpdater.h"

#include <cpuset.h>
#include <stdio.h>
#include <string.h>
#include <taskLib.h>
#include <vxWorks.h>

#define TASK_UPDATER_MIN_PRIORITY 0
#define TASK_UPDATER_MAX_PRIORITY 255

/*
 * Diagnostic output, compiled out unless TASK_UPDATER_VERBOSE is set in
 * TaskUpdaterCfg.h. Takes a single parenthesized printf argument list, so the
 * argument count varies without a variadic macro, which JPL C Rule 20 excludes:
 *
 *     TASK_UPDATER_PRINT(("task \"%s\" failed\n", name));
 *
 * Both forms expand to a complete statement and consume their argument exactly
 * once. The disabled form keeps the arguments inside sizeof, which is never
 * evaluated, so the compiler still type-checks them and no variable becomes
 * unused when output is off.
 */
#if TASK_UPDATER_VERBOSE
#define TASK_UPDATER_PRINT(args) ((void)printf args)
#else
#define TASK_UPDATER_PRINT(args) ((void)sizeof(printf args))
#endif

static int updateEntry(const TaskUpdaterEntry* entry) {
    int failed = 0;

    if (entry->name == NULL) {
        TASK_UPDATER_PRINT(("TaskUpdater: NULL task name\n"));
        return 1;
    }

    // taskNameToId takes a non-const char*, but does not modify it
    TASK_ID tid = taskNameToId((char*)entry->name);
    // taskNameToId returns TASK_ID_ERROR (-1), not TASK_ID_NULL (0), when the name is not
    // found. Passing that on to taskPrioritySet() reaches a TCB dereference in the System
    // Viewer instrumentation that happens before the task ID is verified. TASK_ID_NULL is
    // also rejected: it means "the calling task" to both setters, which would retune the
    // caller instead of reporting the lookup failure.
    if ((tid == TASK_ID_ERROR) || (tid == TASK_ID_NULL)) {
        TASK_UPDATER_PRINT(("TaskUpdater: task \"%s\" not found\n", entry->name));
        return 1;
    }

    if (entry->priority != TASK_UPDATER_NO_CHANGE) {
        if ((entry->priority < TASK_UPDATER_MIN_PRIORITY) || (entry->priority > TASK_UPDATER_MAX_PRIORITY)) {
            TASK_UPDATER_PRINT(("TaskUpdater: task \"%s\" priority %d out of range\n", entry->name, entry->priority));
            failed = 1;
        } else if (taskPrioritySet(tid, entry->priority) != OK) {
            TASK_UPDATER_PRINT(("TaskUpdater: task \"%s\" priority set to %d failed\n", entry->name, entry->priority));
            failed = 1;
        }
    }

    if (entry->cpu != TASK_UPDATER_NO_CHANGE) {
        if (entry->cpu < 0) {
            TASK_UPDATER_PRINT(("TaskUpdater: task \"%s\" invalid cpu %d\n", entry->name, entry->cpu));
            failed = 1;
        } else {
            cpuset_t affinity;
            CPUSET_ZERO(affinity);
            CPUSET_SET(affinity, entry->cpu);
            if (taskCpuAffinitySet(tid, affinity) != OK) {
                TASK_UPDATER_PRINT(
                    ("TaskUpdater: task \"%s\" cpu affinity set to %d failed\n", entry->name, entry->cpu));
                failed = 1;
            }
        }
    }

    return failed;
}

// Returns 1 and prints a message if any two entries share a task name. NULL names are
// skipped here; they are reported per-entry when the table is applied. The comparison is
// bounded at TASK_UPDATER_MAX_NAME_LEN characters, so two names that are identical up to
// that length are treated as duplicates and the table is rejected.
static int hasDuplicateNames(const TaskUpdaterEntry* table, int count) {
    for (int i = 0; i < count; i++) {
        if (table[i].name == NULL) {
            continue;
        }
        for (int j = i + 1; j < count; j++) {
            if ((table[j].name != NULL) && (strncmp(table[i].name, table[j].name, TASK_UPDATER_MAX_NAME_LEN) == 0)) {
                TASK_UPDATER_PRINT(
                    ("TaskUpdater: duplicate task name \"%s\" (entries %d and %d)\n", table[i].name, i, j));
                return 1;
            }
        }
    }
    return 0;
}

int TaskUpdater_apply(const TaskUpdaterEntry* table, int count) {
    if ((table == NULL) || (count < 1) || (count > TASK_UPDATER_MAX_ENTRIES)) {
        return -1;
    }

    // Validate the whole table before changing anything
    if (hasDuplicateNames(table, count) != 0) {
        return -1;
    }

    int failures = 0;
    for (int i = 0; i < count; i++) {
        failures += updateEntry(&table[i]);
    }
    return failures;
}
