#include "WString.h"
#include <SPI.h>
#include <SD.h>
#include <Arduino.h>
#include "SD_local.h"
#include "hw_defs.h"
#include "logger.h"

// struct webhook {
//   char id[21];
//   char token[1000];
//   char message[1001];
// };

File id_file;
File token_file;
File message_file;
File config_file;

int SDLOC_setup() {
  logger_log("Calling SD.begin");
  if (SD.begin(SD_CS_PIN)) {
    logger_log("  Success");
  } else {
    logger_log("  Failure");
    return 2;
  }

  logger_log("Checking for files");
  if (!SD.exists("ids.txt")
      || !SD.exists("tokens.txt")
      || !SD.exists("messages.txt")
      || !SD.exists("config.txt")) {
    logger_log("Some files are missing");
    return 2;
  }

  SerialUSB.println("Opening files");
  id_file = SD.open("ids.txt");
  token_file = SD.open("tokens.txt");
  message_file = SD.open("messages.txt");
  config_file = SD.open("config.txt");
  if (!id_file || !token_file || !message_file) {
    logger_log("  Couldn't open files");
    return 2;
  }
}

//false if didn't reach end, true if reached end char
bool SDLOC_readUntil(char *buf, char end, uint16_t nmax, enum filename fname) {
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
      break;
    case CONFIG_FILE:
      file = &config_file;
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