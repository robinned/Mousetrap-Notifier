#include <Arduino.h>
#include "logger.h"

#define Serial SerialUSB

bool isSetup = false;
bool isStarted = false;
uint8_t active_flags = 0;

int logger_setup(uint8_t flags) {
  if(!flags) {
    return 1;
  }
  active_flags = flags;
  //currently no flags require a setup stage
  isSetup = true;
  return 0;
}

int logger_start() {
  if(!isSetup) {
    return 1;
  }
  if(active_flags & LOG_SER_F) {
    Serial.begin(115200);
  }
  isStarted = true;
  return 0;
}

int logger_stop(uint8_t flags) {
  if(!isStarted) {
    return 0;
  }

  if(flags & LOG_SER_F){
    Serial.end();
  }
  active_flags &= ~flags;
  isStarted = false;
  return 0;
}

int logger_log(char *message) {
  if(!isStarted) {
    return 1;
  }
  if(active_flags & LOG_SER_F) {
    Serial.println(message);
  }
  return 0;
}

int logger_partial(char *message) {
  if(!isStarted) {
    return 1;
  }
  if(active_flags & LOG_SER_F) {
    Serial.print(message);
  }
  return 0;
}