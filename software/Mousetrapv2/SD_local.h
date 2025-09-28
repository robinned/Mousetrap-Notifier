//File is named SD_local.h as SD.h was taken
/* These are functions that expose SD card functionality to 
   other places in the program.
 */

#ifndef SDLOCAL_H
#define SDLOCAL_H

#include <Arduino.h>

//! Possible file names
enum filename {
  ID_FILE,
  TOKEN_FILE,
  MESSAGE_FILE,
  CONFIG_FILE
};

/**
  @brief Setup function for SD calls
**/
int SDLOC_setup();

/**
  @brief reads into buffer until end character
  @param buf buffer to read into
  @param end Character to stop reading at
  @param nmax maximum number of characters to read into buffer
  @param filename which file to read from
  @return True if read stopped at end char. False if read to file end or reached nmax bytes
  
  This function works like the SD library read, where subsequent calls will
  start reading where the previous call left off.
*/
bool SDLOC_readUntil(char *buf, char end, uint16_t nmax, enum filename fname);

#endif /* ifndef SDLOCAL_H */
