/**
 * @file TaskUpdaterCfg.h
 * @brief Configuration settings for the TaskUpdater utility.
 */

#ifndef TASK_UPDATER_CFG_H
#define TASK_UPDATER_CFG_H

/** Upper bound on the number of table entries accepted (bounds all loops). */
#define TASK_UPDATER_MAX_ENTRIES 256

/**
 * Upper bound on the number of task name characters compared when looking for
 * duplicate entries. Bounds the comparison so no unterminated string can be run
 * off the end. VxWorks publishes no task name length limit; 64 is taken from
 * MAX_ROUTINE_NAME_LEN in the kernel's private objLibP.h and comfortably exceeds
 * the longest name in use ("tHrfsCommit:/mmc0c:", 19 characters).
 */
#define TASK_UPDATER_MAX_NAME_LEN 64

/**
 * Set to 1 to print a diagnostic line for each rejected or failed entry. Disabled
 * by default: TaskUpdater_apply() reports failures through its return value, and
 * entries are expected to fail on an image that excludes the host-tool tasks, so
 * the messages are bench debugging aids rather than flight telemetry.
 */
#define TASK_UPDATER_VERBOSE 0

#endif  // TASK_UPDATER_CFG_H
