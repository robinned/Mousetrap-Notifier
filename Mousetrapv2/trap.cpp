#include "delay.h"
#include <Arduino.h>
#include "trap.h"
#include "hw_defs.h"
#include "logger.h"

#define Serial SerialUSB

struct trap_timer {
  bool active;        //if timer is active
  unsigned long end;  //when timer is done
};

//state of trap - false means trap triggered, true means trap armed
static bool states[NUM_TRAPS];

//what circuit condition means armed
static enum trap_ckt_state armed_on;

static struct trap_timer timers[NUM_TRAPS];

//gets state of trap (armed is 1 / triggered is 0)
static bool trap_state(int i);

int trap_setup_all(enum trap_ckt_state set_armed_on) {
  logger_log("Setting up traps...");
  armed_on = set_armed_on;

  for (int i = 0; i < NUM_TRAPS; i++) {
    timers[i].active = false;
  }

  //check trap states
  for (int i = 0; i < NUM_TRAPS; i++) {
    char tmp[2];

    pinMode(trap_pins[i], INPUT_PULLUP);
    logger_partial("   Trap ");
    logger_partial(itoa(i, tmp, 10));
    logger_partial(" armed?: ");
    states[i] = trap_state(i);
    logger_log(itoa(states[i], tmp, 10));
  }
}

struct service_report trap_servicer(void) {
  struct service_report report;

  //check all traps for change
  for (int i = 0; i < NUM_TRAPS; i++) {
    bool current_state = trap_state(i);
    if (current_state == 0 && states[i] == 1) {
      //trap has gone from armed to triggered
      char tmp[2];
      logger_partial("Trigger edge detected on trap ");
      logger_log(itoa(i, tmp, 10));
      timers[i].active = true;
      timers[i].end = millis() + CONFIRM_TIME;
    }
  }

  //check all timers for if they are up
  for (int i = 0; i < NUM_TRAPS; i++) {
    if (timers[i].active && timers[i].end < millis()) {
      bool current_state;
      timers[i].active = false;
      current_state = trap_state(i);
      if (current_state == 0) {
        //mouse caught! send a message
        char tmp[2];
        logger_partial("Mouse catch detected on trap ");
        logger_log(itoa(i, tmp, 10));

        //TODO: add an event to the web queue

      } else {
        char tmp[2];
        logger_partial("false trigger on trap ");
        logger_log(itoa(i, tmp, 10));
      }
    }
  }

  //update states variable
  for(int i = 0; i < NUM_TRAPS; i++) {
    states[i] = trap_state(i);
  }

  memcpy(report.report_summary, "Traps serviced successfully", 28);
  report.service_success = true;
  report.time_to_next = 3000;
  return report;
}

bool trap_state(int i) {
  if (armed_on == TRAP_CKT_OPEN) {
    return (digitalRead(trap_pins[i]));
  } else {  //armed_on == TRAP_CKT_CLOSED
    return !(digitalRead(trap_pins[i]));
  }
}


/*
--unorganized thoughts--
trap state (armed vs disarmed) is separate from the trap circuit state (short vs open)
  so somewhere it must be defined if open means armed and closed means disarmed or the other way 'round
In general, a "caught" event should be generated when the trap goes from armed to disarmed and _stays_ that way for a period of time
  so when the trap goes from armed to disarmed
*/