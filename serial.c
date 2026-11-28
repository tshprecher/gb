#include "serial.h"

#include <stdio.h>

#include "cpu.h"
#include "macros.h"

void init_serial_controller(struct serial_controller* sc,
                            struct interrupt_controller* ic) {
  sc->interrupt_c = ic;
}

void serial_tick(struct serial_controller* sc) {
  if (!(sc->regs[rSC] & 1)) return;  // slaves wait passively
  // for DMG the clock rate is always 8Khz, so 1 out of every 2^9 t-cycles
  if (sc->t_cycles_since_last_transfer++ < (1 << 9)) return;
  sc->t_cycles_since_last_transfer = 0;
  if (b_is_on(sc->regs[rSC], 7)) {
    sc->regs[rSB] <<= 1;
    // TODO: for now, assume the reads are all 0 bytes
    if (++sc->bits_shifted > 7) {
      sc->bits_shifted = 0;
      b_set_off(sc->regs[rSC], 7);
      interrupt(sc->interrupt_c, INT_SERIAL_IO);
    }
  }
}

inline u8 serial_read_reg(struct serial_controller* sc, enum serial_reg reg) {
  return sc->regs[reg];
}

void serial_write_reg(struct serial_controller* sc, enum serial_reg reg,
                      u8 value) {
  switch (reg) {
    case rSB:
      if (b_is_off(sc->regs[rSC], 7)) {
        sc->regs[rSB] = value;
      }
      break;
    case rSC:
      sc->t_cycles_since_last_transfer = 0;
      sc->bits_shifted = 0;
      sc->regs[rSC] = value;
      break;
  }
}
