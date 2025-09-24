/*
--unorganized thoughts--
tasks the microcontroller must do
 - DHCP maintenance
 - monitor the traps
 - handle the message queue

what it do sequentially
  on start:
    start logger
    get the data from the SD card
    connect to the interwebs
  in loop:
    service dhcp
    service traps
    sevice event queue

System notes
  main just cycles through maintaining tasks
    each task that the microcontroller must perform has a "service" function
    the service function is expected to be called periodically, 
*/

#include <SPI.h>
#include <SD.h>
#include <EthernetLarge.h>
#include <SSLClient_RTURBO.h>
#include "trust_anchors.h"
#include "logger.h"
#include "hw_defs.h"
#include "trap.h"
#include "Service.h"
#include "WebQueue.h"
#include "SD_local.h"

/**
 * @file Mousetrapv2.ino
 *
 * @mainpage Moustrap Monitor Main Page
 *
 * @section description Description
 *
 * @section libraries Libraries
 * - 
 * @section terminology Terminology
 * - Servicer function: a function that services a particular task the MCU must do. it's basically how the main loop yields control to different tasks
 * 
 * @section author Author
 * - Eva Robin 2025.
 */

#define Serial SerialUSB

#define LOOP_TIME 30000
#define min(a, b) ((a) < (b) ? (a) : (b))

static struct service_report do_servicer(struct service_report (*servicer)(void));
static void halt();

//! Trap pin numbers. indexed by trap
const int trap_pins[] = { 9, 3, 2, 5, 6, 7, 8 };

//! Soft time target for when the main loop should start again
unsigned long reservice_time;

/**
 * @brief: Arduino built-in setup function. Runs once
 */
void setup() {
  pinMode(LED_R_PIN, OUTPUT);
  pinMode(LED_Y_PIN, OUTPUT);
  pinMode(LED_G_PIN, OUTPUT);

  //indicate setup start
  digitalWrite(LED_R_PIN, 1);
  digitalWrite(LED_Y_PIN, 1);
  digitalWrite(LED_G_PIN, 1);

  logger_setup(LOG_SER_F);
  logger_start();
  delay(1000);
  if(SDLOC_setup() == 2) {
    halt();
  }

  

  if(trap_setup_all(TRAP_CKT_OPEN) == 2) {
    halt();
  }
  if(WQ_setup() == 2) {
    halt();
  }

  //indicate setup end
  digitalWrite(LED_R_PIN, 0);
  digitalWrite(LED_Y_PIN, 0);
  digitalWrite(LED_G_PIN, 0);
}

/**
 * @brief: Arduino built-in loop function. Repeats infinitely
 */
void loop() {
  digitalWrite(LED_G_PIN, HIGH);  //indicate loop start

  reservice_time = millis() + LOOP_TIME;
  // logger_log("Loop started");

  // logger_log("Calling trap servicer");
  do_servicer(trap_servicer);

  // logger_log("Calling Web Queue servicer");
  do_servicer(WQ_servicer);

  digitalWrite(LED_G_PIN, LOW);  //indicate loop end
  while (millis() < reservice_time) {
    delay(100);
  }
}

struct service_report do_servicer(struct service_report (*servicer)(void)) {
  unsigned long servicer_reservice_time;
  struct service_report report;
  report = servicer();
  servicer_reservice_time = millis() + report.time_to_next;
  reservice_time = min(servicer_reservice_time, reservice_time);
  // logger_partial("Servicer reported: ");
  // logger_log(report.report_summary);
}

static void halt() {
  digitalWrite(LED_G_PIN, 0);
  digitalWrite(LED_Y_PIN, 0);
  while (1) {
    digitalWrite(LED_R_PIN, 1);
    delay(1000);
    digitalWrite(LED_R_PIN, 0);
    delay(1000);
  }
}
