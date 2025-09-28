#ifndef SERVICE_H
#define SERVICE_H

#include <Arduino.h>

//! Return of a servicer function
struct service_report {
  unsigned long time_to_next; //!< how long (in ms) until servicer should be called again. Soft timing requirement.
  bool service_success; //!< true if servicer experienced no errors
  char report_summary[100]; //!< string description of servicer results
};

#endif /* ifndef SERVICE_H */
