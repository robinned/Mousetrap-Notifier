

#ifndef HW_DEFS_H
#define HW_DEFS_H

#define NUM_TRAPS 7
#define TRAP_PIN_0 9
#define TRAP_PIN_1 3
#define TRAP_PIN_2 2
#define TRAP_PIN_3 5
#define TRAP_PIN_4 6
#define TRAP_PIN_5 7
#define TRAP_PIN_6 8

#define LED_R_PIN A1
#define LED_Y_PIN A2
#define LED_G_PIN A3

#define BTN_PIN A0

#define SPI_CS_PIN 10
#define SD_CS_PIN 4
#define SEED_PIN A5 //used for pseudo-random seeding

extern const int trap_pins[];

#endif /* ifndef HW_DEFS_H */
