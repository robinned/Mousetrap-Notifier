#include <Arduino.h>
#include "trap.h"
#include "hw_defs.h"
#include "logger.h"

#define Serial SerialUSB


//state of trap - false means trap triggered, true means trap armed
static bool states[7];

//what circuit condition means armed
static enum trap_ckt_state armed_on;

static bool trap_state(int i);

int trap_setup_all(enum trap_ckt_state set_armed_on) {
  logger_log("Setting up traps...");
  armed_on = set_armed_on;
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
    if(current_state == 0 && states[i] == 1) {
      //trap has gone from armed to triggered
    }
  }
  return report;
}

bool trap_state(int i) {
  if (armed_on == TRAP_CKT_OPEN) {
    states[i] = (digitalRead(trap_pins[i]));
  } else {  //armed_on == TRAP_CKT_CLOSED
    states[i] = !(digitalRead(trap_pins[i]));
  }
}


/*
--unorganized thoughts--
trap state (armed vs disarmed) is separate from the trap circuit state (short vs open)
  so somewhere it must be defined if open means armed and closed means disarmed or the other way 'round
In general, a "caught" event should be generated when the trap goes from armed to disarmed and _stays_ that way for a period of time
  so when the trap goes from armed to disarmed
*/