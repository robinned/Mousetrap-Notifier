#include <SSLClient_RTURBO.h>
#include <Arduino.h>
#include <EthernetLarge.h>
#include "trust_anchors.h"
#include "hw_defs.h"
#include "trap.h"
#include "WebQueue.h"
#include "logger.h"


#define Serial SerialUSB

//! MAC address. Must be chosen - the W5100 board does not come with one.
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };

static struct WQ_item *head = NULL;

static struct WQ_item *WQ_pop();

static EthernetClient base_client;
static SSLClient client(
  base_client,         //underlying client to use for SSLClient
  TAs,                 //Trust anchors
  (size_t)TAs_NUM,     //# of trust anchors
  SEED_PIN,            //seed for cryptography RNG (analog read of an NC pin)
  NUM_TRAPS,           //number of simultaneous sessions expected to have
  SSLClient::SSL_NONE  //debug output level. set to none so it won't conflict with logging system
);

int WQ_setup() {
  bool DHCP_success;
  bool shield_present;

  logger_log("Starting Ethernet with DHCP");
  DHCP_success = Ethernet.begin(mac);
  shield_present = !(Ethernet.hardwareStatus() == EthernetNoHardware);
  if (!shield_present) {
    logger_log("Ethernet Shield not detected.");
    return 2;
  }
  if (!DHCP_success) {
    logger_log("DHCP failed");
    return 1;
  }

  //below doesn't work because Ethernet.localIP() doesn't return a char*
  // logger_partial("DHCP assigned IP ");
  // logger_log(Ethernet.localIP());

  delay(2000);  //Ethernet shield needs some time to initialize
}

void WQ_add(struct WQ_item *item) {
  if (head == NULL) {
    head = item;
  } else {
    struct WQ_item *a;
    for (a = head; a->next == NULL; a = a->next)
      ;
    a->next = item;
  }
}

static struct WQ_item *WQ_pop() {
  if (head == NULL) {
    return NULL;
  }
  struct WQ_item *ret = head;
  head = head->next;
}

struct service_report WQ_servicer(void) {
  struct service_report report;

  //check if anything in queue

  memcpy(report.report_summary, "Web Queue serviced successfully", 32);
  report.service_success = true;
  report.time_to_next = 3000;  //TODO put a non-arbitrary time here
  return report;
}

/*
unorganized thoughts

every time a trap needs to send a discord message, it adds a ticket to the queue
The ticket has 2 parts, request and status
  request has all necessary to send a discord message
  status is state of ticket


*/