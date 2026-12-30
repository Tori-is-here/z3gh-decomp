#include "m2c_prelude.h"

void func_002A7430(s32);
s32 func_002A7DD0(void);
void func_002A7DE0(s32);
s32 func_002BC250(s32);
void func_002BC280(s32, void *);
void func_002BC840(void);
void retire_tcb_record(s32);
extern u8 *D_00428480;
extern s16 *D_0055ECC4[];

typedef struct { s32 n; s32 v[7]; } Buf;

void func_002AC930(void)
{
  Buf buf;
  u8 *s0 = D_00428480;
  s32 i;
  if (func_002BC250(0) >= 9)
  {
    func_002A7430(1);
    func_002A7DE0(func_002A7DD0() + 1);
    func_002BC280(0, &buf);
    func_002BC840();
    i = 0;
    if (i < buf.n) {
      s32 *p = &buf.n;
      s16 *q = D_0055ECC4[0];
      do {
        i++;
        q[0x8F8] = p[1];
        p++;
        q++;
      } while (i < buf.n);
    }
    if (i < 7) {
      s16 *q = D_0055ECC4[0] + i;
      do {
        i++;
        q[0x8F8] = -1;
        q++;
      } while (i < 7);
    }
    retire_tcb_record(*(s32 *)(s0 + 0x9C));
    *(s32 *)(s0 + 0x9C) = 0;
  }
}
