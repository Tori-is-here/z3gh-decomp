#include "m2c_prelude.h"
typedef struct Task Task;
typedef void (*Callback)(Task *);
typedef struct { u32 count; s32 pad04; void *animation; } Port;
typedef struct { u8 pad00[0x30]; Port values; } ActorPort;
typedef struct { u8 pad00[0x40]; ActorPort *port; u8 pad44[0x250]; u32 clock; } Scene;
struct Task { u8 pad[0x1C]; Callback callback; };
extern Scene *D_00428554;
extern void func_002898F0(void);
extern void func_0020B650(void *);
extern s32 func_002896B0(void);
extern void func_00306F90(Task *);
void func_003070B0(Task *task)
{
    Scene *scene=D_00428554;
    u32 next=scene->clock+1;
    Port *port=&scene->port->values;
    scene->clock=next;
    func_002898F0();
    func_0020B650(port->animation);
    if (func_002896B0()==4) {
        u32 n=port->count;
        Callback callback=func_00306F90;
        port->count=n+1;
        task->callback=func_00306F90==0 ? (Callback)0 : func_00306F90;
    }
}
