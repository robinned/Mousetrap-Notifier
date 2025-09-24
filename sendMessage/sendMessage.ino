#include <EthernetLarge.h>
#include <SSLClient_RTURBO.h>
#include "trust_anchors.h"

#define RTAB "\n   "

char webhook_id[1000] = "1365785394712547350";
char webhook_token[1000] = "ao13wRX4ivIZ-i8QmVO1bTSp14Xb_KhooZzV2-4opmFn-rUyqvjZU2ituw-62iM3RfIh";
char message[1000] = "Hello Discord World";

//MAC address. Program defined - the W5100 board does not come with one.
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };

EthernetClient base_client;
SSLClient client(
  base_client,
  TAs,                   //trust anchors
  (size_t)TAs_NUM,       //number of trust anchors
  A5,                    //pin for random seeding
  1,                     //# of cached sessions
  SSLClient::SSL_NONE);  //debug level


void setup() {
  SerialUSB.begin(115200);
  while (!Serial)
    ;
  delay(2000);

  //general debug messages
  SerialUSB.print("Webhook id:" RTAB);
  SerialUSB.println(webhook_id);
  SerialUSB.print("Webhook token:" RTAB);
  SerialUSB.println(webhook_token);

  Ethernet.init(10);  //pin 10 is CS

  if (Ethernet.begin(mac) == 0) {
    SerialUSB.println("couldn't start ethernet.");
    halt();
  }
  SerialUSB.print("IP:" RTAB);
  SerialUSB.println(Ethernet.localIP());

  // give the Ethernet shield a second to initialize:
  delay(2000);
}

void loop() {
  if (!initSession()) {
    SerialUSB.println("Couldn't init session");
    halt();
  } else {
    SerialUSB.println("Session initiated");
  }
  SerialUSB.print("Message" RTAB);
  SerialUSB.println(message);
  SerialUSB.print("ID" RTAB);
  SerialUSB.println(webhook_id);
  SerialUSB.print("token" RTAB);
  SerialUSB.println(webhook_token);
  sendMessage(message, webhook_id, webhook_token);
  while (tryCloseConnection()) {
    delay(100);  //to prevent spamming the call.
  }
  SerialUSB.println("done!\n");
  halt();
}

void halt() {
  SerialUSB.print("halted");
  while (1)
    ;
}

//true if it worked
bool initSession() {
  SerialUSB.println("Initiating SSL session");
  return client.connect("discord.com", 443);  //443 is HTTPS port //Possible infinite hang point!
}

void sendMessage(const char msg[], const char id[], const char token[]) {
  //hard coded http POST.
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
  client.flush(); //Sends buffered message
}
//false when connection is closed, true when connection is still open
bool tryCloseConnection() {
  //waitForResponse();
  if (client.connected()) {
    return true;
  } else {
    client.stop();
    return false;
  }
}

//unutilized function, but the code might be useful later.
// void waitForResponse() {
//   int len = client.available();
//   if(len > 0) {
//     byte buf[80]; //80 is arbitrary
//     len = len > 80 ? 80 : len;
//     client.read(buf,len);
//     SerialUSB.write(buf, len);
//   }
// }