

#ifndef HW_DEFS_H
#define HW_DEFS_H

#define NUM_TRAPS 7  //!< Maximum number of traps
#define TRAP_PIN_0 9 //!< pin that trap 0 is attached to
#define TRAP_PIN_1 3 //!< pin that trap 1 is attached to
#define TRAP_PIN_2 2 //!< pin that trap 2 is attached to
#define TRAP_PIN_3 5 //!< pin that trap 3 is attached to
#define TRAP_PIN_4 6 //!< pin that trap 4 is attached to
#define TRAP_PIN_5 7 //!< pin that trap 5 is attached to
#define TRAP_PIN_6 8 //!< pin that trap 6 is attached to

#define LED_R_PIN A1 //!< pin the the red LED is attached to
#define LED_Y_PIN A2 //!< pin the the yellow LED is attached to
#define LED_G_PIN A3 //!< pin the the green LED is attached to

#define BTN_PIN A0 //!< pin that the extra button is attached to

#define SPI_CS_PIN 10 //!< CS pin for ethernet IC
#define SD_CS_PIN 4   //!< CS pin for SD card
#define SEED_PIN A5   //!< disconnected pin used for seeding SSLClient PRNG

extern const int trap_pins[]; //!< trap pins indexed by trap number

#endif /* ifndef HW_DEFS_H */
