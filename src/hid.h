/* USB input devices (HID): a report descriptor, the device's own description of what its reports contain, turned into the few fields
   Willows uses (keys, pointer movement, buttons, wheel). hid.c has no kernel dependencies, so that tools/dev/hidtest.c can test it
   on the host. */
#ifndef HID_H
#define HID_H
#ifdef HID_HOST
#include <stdint.h>
#include <string.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef int32_t i32; typedef int64_t i64; typedef uint64_t u64;
#else
#include "kernel.h"
#endif

enum { HF_KEYBITS=1, HF_KEYLIST, HF_X, HF_Y, HF_WHEEL, HF_BTN };      /* KEYBITS: one bit per key; KEYLIST: numbers of the keys held */
struct hid_field { u8 kind, id, size, abs; u16 count, usage; u32 bit; i32 lmin, lmax; };   /* bit: from the start of the report, after its ID byte */
#define HID_FIELDS 48
struct hid { int n, ids, keys, mouse, abs; u32 maxlen; struct hid_field f[HID_FIELDS]; };   /* ids: reports start with an ID byte; maxlen: bytes of the longest one */
struct hid_event {
  int id, has_keys, has_btn, has_move, abs;                            /* has_keys = -1: "too many keys held", the state is unknown */
  u8 keys[32];                                                         /* the keys this report says are held, a bit per usage (page 7) */
  i32 x, y, wheel; u32 btn;                                            /* x, y: movement, or with abs (bit 0: x, bit 1: y) a position from 0 to 65535 */
};
int hid_parse(const u8 *d, u32 n, struct hid *h);                      /* the number of fields Willows can use (0: none, or a broken descriptor) */
int hid_decode(const struct hid *h, const u8 *r, u32 n, struct hid_event *ev);   /* 1 if the report held anything of interest */
extern const u8 hid_boot_kbd[], hid_boot_mouse[]; extern const u32 hid_boot_kbd_len, hid_boot_mouse_len;   /* what the boot protocol's fixed reports look like */
#endif
