#include "m2c_prelude.h"

s32 func_00144B50(u8 *);
s32 func_00144E30(s32, s32);
extern s32 D_00427FA8;
extern s8 *D_0055EC5C[];
extern void func_0029E4A0(void *);
typedef void (*TaskCallback)(void *);

void func_0029E7D0(void *arg0)
{
  s8 *audio_state;
  struct {
    s32 slot;
    s32 allocation_size;
    s32 argument;
    u8 reserved_reply[4];
  } packet;
  s8 *task_bytes;
  TaskCallback callback;
  if (D_00427FA8 == 0)
  {
    func_00144E30(0xA, 1);
    packet.slot = 1;
    audio_state = D_0055EC5C[0];
    task_bytes = (s8 *)arg0;
    packet.allocation_size = *((s32 *) (audio_state + 0x44));
    packet.argument = *((s32 *) (audio_state + 0x50));
    /* RPC operation 4 ignores input word 3 and writes the reply there. */
    func_00144B50((u8 *)&packet);
    callback = func_0029E4A0;
    *(TaskCallback *)(task_bytes + 0x1C) = callback == 0 ? 0 : callback;
  }
}
