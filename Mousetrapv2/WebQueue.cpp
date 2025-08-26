#include <Arduino.h>
#include "WebQueue.h"

#define Serial SerialUSB

/*
unorganized thoughts

every time a trap needs to send a discord message, it adds a ticket to the queue
The ticket has 2 parts, request and status
  request has all necessary to send a discord message
  status is state of ticket


*/