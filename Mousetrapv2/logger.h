#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>

//! Flag to log to serial
#define LOG_SER_F 0x01

/**
 * @brief Sets up logger
 * @param flags flags for where logger should output
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int logger_setup(uint8_t flags);

/**
 * @brief start logging
 * @param flags flags for where logger should output
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int logger_start();

/**
 * @brief stop logging
 * @param flags flags for where logger should output
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int logger_stop(uint8_t flags);

/**
 * @brief log a line
 * @param message message to print out. must point to a string
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int logger_log(char *message);

/**
 * @brief log but don't add a /n
 * @param message message to print out. must point to a string
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int logger_partial(char *message);

#endif /* ifndef LOGGER_H */
