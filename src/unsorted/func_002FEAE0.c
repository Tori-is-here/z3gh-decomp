#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002FD360();
M2C_UNK func_002FD5E0();
s32 build_render_node_from_source(s32, float);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_0042854C;
extern void func_002FE930();

typedef struct {
  u8 pad[0x1C];
  void (*cb)();
} Task;

void func_002FEAE0(u8 *arg0)
{
    u8 *c;
    u8 *obj;
    s32 t;
    c = D_0042854C;
    obj = *((u8 **)(arg0 + 0x30));
    if (((void *)(*((s32 *)(c + 0x14)))) == 0) {
        if (*((s16 *)(*((u8 **)(c + 8)) + 4)) != 3) {
            return;
        }
        *((s32 *)(c + 0xC)) = *((s32 *)(*((u8 **)c) + 0x54));
        *((s32 *)(*((u8 **)c) + 0x54)) = 0;
        release_file_request(*((u8 **)c), 0);
        *((u8 **)c) = 0;
        *((s32 *)(c + 0x10)) = *((s32 *)(*((u8 **)(c + 4)) + 0x54));
        *((s32 *)(*((u8 **)(c + 4)) + 0x54)) = 0;
        release_file_request(*((u8 **)(c + 4)), 0);
        *((u8 **)(c + 4)) = 0;
        *((s32 *)(c + 0x14)) = *((s32 *)(*((u8 **)(c + 8)) + 0x54));
        *((s32 *)(*((u8 **)(c + 8)) + 0x54)) = 0;
        release_file_request(*((u8 **)(c + 8)), 0);
        *((u8 **)(c + 8)) = 0;
        relocate_resource_graph(*((s32 *)(c + 0xC)));
        dispatch_registered_resource_format(*((s32 *)(c + 0x10)));
        dispatch_registered_resource_format(*((s32 *)(c + 0x14)));
    }
    c = D_0042854C;
    t = *((s32 *)(c + 0x10));
    D_004282F8 = t;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(t, 0x5000);
    D_00427EB8 = 0;
    *((s32 *)obj) =
        build_render_node_from_source(*((s32 *)(*((u8 **)(*((u8 **)(c + 0xC)) + 0x14)) + 8)), 0.0f);
    obj[0x60] = 1;
    *((s32 *)(obj + 0x40)) = 0x41F00000;
    *((s16 *)(obj + 0x4C)) = 0x21;
    func_002FD5E0(obj);
    func_002FD360(obj);
end:;

    set_task_callback(arg0, func_002FE930);
}
