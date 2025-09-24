/**
 * @file Mousetrapv2.ino
 *
 * @mainpage Trap main page
 *
 * @section description Description
 *
 * @section libraries Libraries
 * - 
 * @section terminology Terminology
 * - armed: the trap is ready to catch a mouse
 * - disarmed: the trap has either caught a mouse or is empty. in other words, the trap is closed
 * @section author Author
 * - Eva Robin 2025.
 */

#ifndef TRAP_H
#define TRAP_H

#include <Arduino.h>
#include "Service.h"

//! possible states that the trap circuit itself could be in (open or shorted)
enum trap_ckt_state {
  TRAP_CKT_OPEN,
  TRAP_CKT_SHORT
};

/**
 * @brief does setup for all traps
 * @param set_armed_on what condition is the trap circuit when the trap is armed
 * @param conf_time How long a trap needs to be triggered in order to not be a false alarm
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int trap_setup_all(enum trap_ckt_state set_armed_on, unsigned long conf_time);

/**
 * @brief service function for traps
 * @return report of results of trap_servicer call
 */
struct service_report trap_servicer(void);

#endif /* ifndef TRAP_H */
