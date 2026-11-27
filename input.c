#include "input.h"

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <stdio.h>

#include "cpu.h"
#include "macros.h"

extern Display* display;  // for X window button events

static inline void input_poll(struct input_controller* ic) {
  // check if there are any button events pending
  XEvent event;
  KeySym ks;
  char buf;

  if (XPending(display)) {
    XNextEvent(display, &event);
    enum btn btn;
    switch (event.type) {
      case KeyPress:
      case KeyRelease:
        btn = BTN_START;  // default is start
        XLookupString(&event.xkey, &buf, 1, &ks, NULL);

        switch (ks) {
          case XK_Right:
            btn = BTN_RIGHT;
            break;
          case XK_Left:
            btn = BTN_LEFT;
            break;
          case XK_Up:
            btn = BTN_UP;
            break;
          case XK_Down:
            btn = BTN_DOWN;
            break;
          case XK_f:
            btn = BTN_A;
            break;
          case XK_d:
            btn = BTN_B;
            break;
          case XK_space:
            btn = BTN_SELECT;
            break;
        }

        switch (event.type) {
          case KeyPress:
            b_set_on(ic->btns_pressed, btn);
            interrupt(ic->interrupt_c, INT_PORT);
            break;
          case KeyRelease:
            b_set_off(ic->btns_pressed, btn);
            break;
        }
        break;
      default:
        break;
    }
  }
}

void init_input_controller(struct input_controller* ic,
                           struct interrupt_controller* int_c) {
  ic->interrupt_c = int_c;
}

void input_tick(struct input_controller* ic) {
  if (++ic->ticks_since_last_poll % 1024 == 0) {
    ic->ticks_since_last_poll = 0;
    input_poll(ic);
  }
}

void input_write_P1(struct input_controller* ic, u8 value) {
  value >>= 4;
  value &= 0x3;
  ic->status = value;
}

u8 input_read_P1(struct input_controller* ic) {
  switch (ic->status) {
    case 1:
      return (~ic->btns_pressed >> 4) & 0x0F;
    case 2:
      return (~ic->btns_pressed) & 0x0F;
    default:
      return 0x0F;
  }
}
