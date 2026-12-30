#include "m2c_prelude.h"

typedef struct tcb_record TcbRecord;
typedef void (*TcbCallback)(TcbRecord *);

s32 calloc_001248A0(s32 alignment, s32 size);
char *strncpy_00128990(char *destination, const char *source, u32 count);
extern const char D_00416BE0[], D_00416BF0[];
extern s32 D_00427FD0, D_00427FD4, D_00427FD8, D_00427FDC, D_00427FE0;
extern u8 *D_00427FE4;
extern u8 **D_00427FE8;
extern s32 D_00427FEC, D_00427FF0, D_00427FF4, D_00427FF8, D_00427FFC;
extern char D_00436430[], D_00436470[];
extern s32 D_00436440[], D_00436444[], D_00436448[], D_00436454[], D_0043645C[];
extern TcbCallback D_0043644C[], D_00436450[], D_0043648C[], D_00436490[];
extern TcbRecord *D_00436458[], *D_00436494[];
extern s32 D_00436480[], D_00436484[], D_00436488[], D_00436498[], D_0043649C[];

void initialize_tcb_list(s32 capacity, s32 stack_size)
{
  u8 *record;
  s32 i;
  s32 allocated_count;
  s32 configured_size;

  D_00427FD0 = 0;
  D_00427FD4 = 0;
  D_00427FD8 = 0;
  D_00427FEC = 0;
  D_00427FF0 = 0;
  D_00427FF4 = 0;
  D_00427FF8 = 0;
  D_00427FFC = 0;
  D_00427FDC = (s32)(((u32)stack_size + 0x3FU) & ~0x3FU);
  D_00427FE0 = (u32)capacity;
  allocated_count = D_00427FE0;
  configured_size = D_00427FDC;
  D_00427FE4 = (u8 *)calloc_001248A0(0x40, allocated_count * (configured_size + 0x50));
  D_00427FE8 = (u8 **)calloc_001248A0(0x40, D_00427FE0 * 4);

  strncpy_00128990(D_00436430, D_00416BE0, 0x10);
  *D_00436448 = 0;
  *D_00436454 = 0;
  *D_00436458 = (TcbRecord *)D_00436470;
  *D_00436440 = 0;
  *D_00436444 = 1;
  *D_0043645C = 0x0D020A0C;
  { TcbCallback none = (TcbCallback)(void *)0; *D_0043644C = none; }
  { TcbCallback none = (TcbCallback)(void *)0; *D_00436450 = none; }

  strncpy_00128990(D_00436470, D_00416BF0, 0x10);
  *D_00436488 = -1;
  *D_00436494 = (TcbRecord *)D_00436430;
  *D_00436498 = 0;
  *D_00436480 = 0;
  *D_00436484 = 1;
  *D_0043649C = 0x0D020A0C;
  { TcbCallback none = (TcbCallback)(void *)0; *D_0043648C = none; }
  { TcbCallback none = (TcbCallback)(void *)0; *D_00436490 = none; }

  record = D_00427FE4;
  i = 0;
  while (i < D_00427FE0) {
    u32 *guard;
    D_00427FE8[i] = record;
    { u8 *payload = record + 0x40; guard = (u32 *)(payload + D_00427FDC); }
    *(u32 *)(record + 0x2C) = 0x0D020A0C;
    *guard = 0x0D020A0C;
    { u8 *next = record + 0x50; record = next + D_00427FDC; }
    ++i;
  }
}
