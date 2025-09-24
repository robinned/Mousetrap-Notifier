#include <SPI.h>
#include <SD.h>
#define RED_PIN A1
#define YELLOW_PIN A2
#define GREEN_PIN A3
#define BTN_PIN A0
#define SD_CS_PIN 4
#define TAB "  "
#define NUM_TRAPS 7

enum filename {
  ID_FILE,
  TOKEN_FILE,
  MESSAGE_FILE
};

struct webhook {
  char id[21];
  char token[1000];
  char message[1001];
};

File id_file;
File token_file;
File message_file;

struct webhook webhooks[NUM_TRAPS];

void setup() {
  SerialUSB.begin(115200);
  while (!SerialUSB) {
    delay(100);
  }

  delay(5000);  //Some time to get to serial monitor before starting program

  SerialUSB.println("Calling SD.begin");
  if (SD.begin(SD_CS_PIN)) {
    SerialUSB.println(TAB "Success");
  }
  else {
    SerialUSB.println(TAB "Failure");
    panic();
  }

  SerialUSB.println("Checking if files exist");
  if (SD.exists("ids.txt")) {
    SerialUSB.println(TAB "Found ids.txt");
  } else {
    SerialUSB.println(TAB "Couldn't find ids.txt");
    panic();
  }
  if (SD.exists("tokens.txt")) {
    SerialUSB.println(TAB "Found tokens.txt");
  } else {
    SerialUSB.println(TAB "Couldn't find tokens.txt");
    panic();
  }
  if (SD.exists("messages.txt")) {
    SerialUSB.println(TAB "Found messages.txt");
  } else {
    SerialUSB.println(TAB "Couldn't find messages.txt");
    panic();
  }

  SerialUSB.println("Opening files");
  id_file = SD.open("ids.txt");
  token_file = SD.open("tokens.txt");
  message_file = SD.open("messages.txt");
  if (!id_file) {
    SerialUSB.println(TAB "Couldn't open ids.txt");
    panic();
  }
  if (!token_file) {
    SerialUSB.println(TAB "Couldn't open tokens.txt");
    panic();
  }
  if (!message_file) {
    SerialUSB.println(TAB "Couldn't open messages.txt");
    panic();
  }
  SerialUSB.println(TAB "Success");
}

void loop() {
  for (int i = 0; i < NUM_TRAPS; i++) {
    bool tmp;
    tmp = readUntil(
      webhooks[i].id,
      '\n',
      sizeof(webhooks[i].id) - 1,
      ID_FILE);
    if (tmp == false) {
      SerialUSB.println("ids.txt is poorly formatted");
      panic();
    }

    tmp = readUntil(
      webhooks[i].token,
      '\n',
      sizeof(webhooks[i].token) - 1,
      TOKEN_FILE);
    if (tmp == false) {
      SerialUSB.println("tokens.txt is poorly formatted");
      panic();
    }

    tmp = readUntil(
      webhooks[i].message,
      '\n',
      sizeof(webhooks[i].message) - 1,
      MESSAGE_FILE);
    if (tmp == false) {
      SerialUSB.println("messages.txt is poorly formatted");
      panic();
    }

    SerialUSB.print("Trap ");
    SerialUSB.println(i);
    SerialUSB.print("   ID: ");
    SerialUSB.println(webhooks[i].id);
    SerialUSB.print("   Token: ");
    SerialUSB.println(webhooks[i].token);
    SerialUSB.print("   Message: ");
    SerialUSB.println(webhooks[i].message);
  }

  while (1) {
    digitalWrite(GREEN_PIN, 1);
    delay(1000);
    digitalWrite(GREEN_PIN, 0);
    delay(1000);
  }
}

void panic() {
  digitalWrite(YELLOW_PIN, 0);
  digitalWrite(GREEN_PIN, 0);
  while (1) {
    digitalWrite(RED_PIN, 1);
    delay(1000);
    digitalWrite(RED_PIN, 0);
    delay(1000);
  }
}

//false if didn't reach end, true if reached end char
bool readUntil(char *buf, char end, uint16_t nmax, enum filename fname) {
  File *file;
  switch (fname) {
    case ID_FILE:
      file = &id_file;
      break;
    case TOKEN_FILE:
      file = &token_file;
      break;
    case MESSAGE_FILE:
      file = &message_file;
  }

  char cur;
  uint16_t nread = 0;
  for (cur = file->read(); cur != end; cur = file->read()) {
    if (cur == -1 || nread == nmax) {
      return false;
    }
    buf[nread++] = cur;
  }
  buf[nread] = '\0';  //terminate string
  return true;
}