#ifndef SERIAL_H
#define SERIAL_H

#include "types.h"

enum serial_reg { rSB = 0, rSC };

struct serial_controller {
  u8 regs[2];
  u16 t_cycles_since_last_transfer;

  u8 bits_shifted;
  struct interrupt_controller* interrupt_c;
};

void serial_tick(struct serial_controller*);
void init_serial_controller(struct serial_controller*,
                            struct interrupt_controller*);

u8 serial_read_reg(struct serial_controller*, enum serial_reg);
void serial_write_reg(struct serial_controller*, enum serial_reg, u8);

#endif
