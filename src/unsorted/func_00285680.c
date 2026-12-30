#include "m2c_prelude.h"

typedef struct Task { u8 unknown_00[0x38]; void *screen; } Task;
typedef struct Mode { void *requests[2]; void *blocks[2]; void *first; Task *second; void *third; } Mode;
extern Mode *D_004283B8;
extern void func_00283130(void);
extern void func_00294360(void);
extern void func_00283980(void *);
extern void retire_tcb_record(void *);
extern void release_pool_block(void *);
extern void release_file_request(void *, s32);
void func_00285680(void)
{
    Mode *mode = D_004283B8;
    if (mode->second) {
        void *screen = mode->second->screen;
        func_00283980(screen);
        release_pool_block(screen);
        retire_tcb_record(mode->second);
    }
    if (mode->first != 0)
        retire_tcb_record(mode->first);
    if (mode->third != 0)
        retire_tcb_record(mode->third);
    if (mode->blocks[0] != 0)
        release_pool_block(mode->blocks[0]);
    if (mode->blocks[1] != 0)
        release_pool_block(mode->blocks[1]);
    if (mode->requests[0] != 0)
        release_file_request(mode->requests[0], 0);
    if (mode->requests[1] != 0)
        release_file_request(mode->requests[1], 0);
    release_pool_block(mode);
    D_004283B8 = 0;
    func_00283130();
    func_00283130();
    func_00294360();
}
