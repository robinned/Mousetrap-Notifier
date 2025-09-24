#ifndef SDLOCAL_H
#define SDLOCAL_H

#include <Arduino.h>

enum filename {
  ID_FILE,
  TOKEN_FILE,
  MESSAGE_FILE,
  CONFIG_FILE
};

int SDLOC_setup();

//false if didn't reach end, true if reached end char
bool SDLOC_readUntil(char *buf, char end, uint16_t nmax, enum filename fname);

#endif /* ifndef SDLOCAL_H */
