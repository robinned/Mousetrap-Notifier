#include "delay.h"
#include <cstring>
#include "avr/pgmspace.h"
#include <SSLClient_RTURBO.h>
#include <Arduino.h>
#include <EthernetLarge.h>
#include "trust_anchors.h"
#include "hw_defs.h"
#include "trap.h"
#include "WebQueue.h"
#include "logger.h"


#define Serial SerialUSB

// MAC address. Must be chosen - the W5100 board does not come with one.
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };

static struct WQ_item *head = NULL;

static struct WQ_item *WQ_pop();

//helpers for WQ_servicer
static void handle_new(struct service_report *report);
static void handle_connected(struct service_report *report);

//mostly hard-coded POST request to execute webhook
static void sendMessage(const char msg[], const char id[], const char token[]);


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

  Ethernet.init(SPI_CS_PIN);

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
  item->state = NEW;
  item->next = NULL;
  if (head == NULL) {
    head = item;
  } else {
    struct WQ_item *a = head;
    for (a = head; a->next != NULL; a = a->next)
      ;
    a->next = item;
    delay(2000);
  }
}

static struct WQ_item *WQ_pop() {
  if (head == NULL) {
    return NULL;
  }
  struct WQ_item *ret = head;
  head = head->next;
  return ret;
}

struct service_report WQ_servicer(void) {
  struct service_report report;

  if (head == NULL) {  //if queue is empty
    strcpy(report.report_summary, "Nothing in Web Queue");
    report.service_success = true;
    report.time_to_next = 100000;  //nothing in the queue, so nothing that has a callback time requirement
  } else {
    switch (head->state) {
      case NEW:
        handle_new(&report);
        break;
      case CONNECTED:
        handle_connected(&report);
        break;
      case DONE:
        //if the program works right, this should never happen
        logger_log("item in DONE state found in web queue");
        while(1); //halt execution
    }
  }
  return report;
}

static void handle_new(struct service_report *report) {
  /* 
    client.connect may hang indefinitely under rare conditions.
    I do not have the will to modify the library so the function
    has a timeout, so instead the yellow LED indicates when
    client.connect is being called.
  */
  digitalWrite(LED_Y_PIN, HIGH);  //indicate SSL connecting start

  if (client.connect("discord.com", 443)) {
    sendMessage(head->message, head->whook_id, head->whook_tok);
    head->state = CONNECTED;  //advance state
    strcpy(report->report_summary, "Successfully established SSL connection and sent POST request");
    report->service_success = true;
    report->time_to_next = 5000;  //5s should be sufficient before checking if connection closed
  } else {
    strcpy(report->report_summary, "SSL connection could not be established");
    report->service_success = false;
    report->time_to_next = 1000;  //give it a sec and try again.
  }

  digitalWrite(LED_Y_PIN, LOW);  //indicate SSL connecting end
}
static void handle_connected(struct service_report *report) {
  if (client.connected()) {

    //flush read buffer
    while(client.available()) {
      client.read();
    }
    
    strcpy(report->report_summary, "SSL still connected");
    report->service_success = true;
    report->time_to_next = 1000;  //give it a second;
  } else {
    client.stop();
    head->state = DONE;
    WQ_pop();
    strcpy(report->report_summary, "SSL session terminated. Queue item done!");
    report->service_success = true;
    report->time_to_next = 0;
  }
}

static void sendMessage(const char msg[], const char id[], const char token[]) {
  client.print("POST /api/webhooks/");
  client.print(id);
  client.print("/");
  client.print(token);
  client.println("?wait=true HTTP/1.1");
  client.println("User-Agent: SSLClientOverEthernet");
  client.print("Host: ");
  client.println("discord.com");
  client.println("Connection: close");
  client.println("Content-Type: application/json");
  client.print("Content-Length: ");
  client.println(strlen(msg) + 15);
  client.println("");
  client.print("{\"content\": \"");
  client.print(msg);
  client.println("\"}");
  client.println();
  client.flush();  //Sends buffered message
}

/*
unorganized thoughts

every time a trap needs to send a discord message, it adds a ticket to the queue
The ticket has 2 parts, request and status
  request has all necessary to send a discord message
  status is state of ticket


*/