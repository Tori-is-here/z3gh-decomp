#include "callback_record_registry.h"

#include <stdint.h>

typedef struct Rec {
  char pad0[0x10];
  int32_t word_10;
  char pad14[0x10];
  struct Rec *next;
  struct Rec *prev;
} Rec;

extern int32_t D_0042821C;
extern Rec *D_004D2230[];
extern Rec D_004D2630;
extern Rec D_004D26E0;

void unregister_callback_record_by_word_10(uint32_t word_10)
{
  Rec *r;
  int i;
  for (r = &D_004D2630; r != &D_004D26E0; r = r->next) {
    if (r->word_10 == (int32_t)word_10) {
      for (i = 0; i < 0x100; i++) {
        if (D_004D2230[i] == r) {
          r->prev->next = r->next;
          r->next->prev = r->prev;
          D_004D2230[i] = 0;
          D_0042821C--;
          break;
        }
      }
      return;
    }
  }
}
