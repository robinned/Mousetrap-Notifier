#include "USB/USBAPI.h"
#include "delay.h"
#include <Arduino.h>
#include "trap.h"
#include "hw_defs.h"
#include "logger.h"
#include "WebQueue.h"
#include "SD_local.h"

#define Serial SerialUSB

struct trap_timer {
  bool active;        //if timer is active
  unsigned long end;  //when timer is done
};

//helper for trap_setup_all
static bool read_SD();

//state of trap - false means trap triggered, true means trap armed
static bool states[NUM_TRAPS];

//what circuit condition means armed
static enum trap_ckt_state armed_on;

static struct trap_timer timers[NUM_TRAPS];

//gets state of trap (armed is 1 / triggered is 0)
static bool trap_state(int i);

//trap web queue requests
static struct WQ_item trap_requests[NUM_TRAPS];

//wait time to confirm a trap catch
static unsigned long confirm_time;

int trap_setup_all(enum trap_ckt_state set_armed_on, unsigned long conf_time) {
  logger_log("Setting up traps...");
  armed_on = set_armed_on;
  confirm_time = conf_time;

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

  if(read_SD()) {
    return 0;
  }
  return 2;
}

static bool read_SD() {
  for (int i = 0; i < NUM_TRAPS; i++) {
    bool tmp = true;
    tmp = tmp && SDLOC_readUntil(trap_requests[i].whook_id, '\n', sizeof(trap_requests[i].whook_id) - 1, ID_FILE);
    tmp = tmp && SDLOC_readUntil(trap_requests[i].whook_tok, '\n', sizeof(trap_requests[i].whook_tok) - 1, TOKEN_FILE);
    tmp = tmp && SDLOC_readUntil(trap_requests[i].message, '\n', sizeof(trap_requests[i].message) - 1, MESSAGE_FILE);
    if (!tmp) {
      logger_log("One or more files is poorly formatted");
      return false;
    }
  }
  for (int i = 0; i < NUM_TRAPS; i++) {
    SerialUSB.print("Trap ");
    SerialUSB.println(i);
    SerialUSB.print("  ID: ");
    SerialUSB.println(trap_requests[i].whook_id);
    SerialUSB.print("  Token: ");
    SerialUSB.println(trap_requests[i].whook_tok);
    SerialUSB.print("  Message: ");
    SerialUSB.println(trap_requests[i].message);
  }
  return true;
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
      timers[i].end = millis() + confirm_time;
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
        WQ_add(&trap_requests[i]);
      } else {
        char tmp[2];
        logger_partial("false trigger on trap ");
        logger_log(itoa(i, tmp, 10));
      }
    }
  }

  //update states variable
  for (int i = 0; i < NUM_TRAPS; i++) {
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