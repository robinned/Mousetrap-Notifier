

#ifndef WEBQUEUE_H
#define WEBQUEUE_H

#include <Arduino.h>

//! Web event queue item state        
enum WQ_item_state {
  NEW = 0,       //!< Queue item is new and has not been acted upon
  CONNECTED = 1, //!< Message sent, waiting for discord to close connection
  DONE = 3,      //!< Queue item has been completed
};

//! Web event queue item
struct WQ_item {
  char whook_id[21];     //!< Webhook id as encoded in webhook URL
  char whook_tok[2000];  //!< Webhook token as encoded in webhook URL (2000 byte size is arbitrary. should be sufficient)
  char message[2001];    //!< message to be sent
  enum WQ_item_state state;    //!< state of queue item
  struct WQ_item *next;
};

/**
 * @brief Setup function for the web event queue 
 * @return 0 for success, 1 for non-fatal fail, 2 for fatal fail
 */
int WQ_setup();

/**
 * @brief Add request to the queue
 */
void WQ_add(struct WQ_item *item);

/**
 * @brief service function for web queue
 * @return report of results of WQ_servicer call
 */
struct service_report WQ_servicer(void);


#endif /* ifndef WEBQUEUE_H */
