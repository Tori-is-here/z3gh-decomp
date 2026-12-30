#include "m2c_prelude.h"

u8 * func_001A71D0();
M2C_UNK func_0020C760();
M2C_UNK dispatch_registered_resource_format();
u8 * get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK release_file_request();
s32 strncmp_001287D8();
extern M2C_UNK D_00426608[];
extern u8 *D_00427D24;

void func_002C6B60(void)
{
    u8 *req;
    s32 i;
    u8 *list;
    u8 *hdr;
    u8 *ent;
    req = *((u8 **)(D_00427D24 + 0x2D8));
    if (req != 0) {
        *((u8 **)(D_00427D24 + 0x2D8)) = *((u8 **)(req + 0x40));
        *((u8 **)(D_00427D24 + 0x2DC)) = *((u8 **)(*((u8 **)(req + 0x40)) + 0x50));
        dispatch_registered_resource_format(*((u8 **)(D_00427D24 + 0x2DC)));
        *((u8 **)(req + 0x40)) = 0;
        release_file_request(req, 0);
        list = *((u8 **)(D_00427D24 + 0x2DC));
        for (i = 0; i < *((s32 *)(list + 0x10)); i++) {
            hdr = func_001A71D0(list, i);
            ent = get_resource_header_entry(list, i);
            if (*((s32 *)(hdr + 8)) >= 0) {
                dispatch_registered_resource_format(ent);
            } else if (strncmp_001287D8(ent, D_00426608, 4) == 0) {
                func_0020C760(ent);
            }
            *((u8 **)(D_00427D24 + i * 4 + 0x1D8)) = ent;
            if (*((s32 *)(hdr + 8)) == 1) {
                *((s32 *)(D_00427D24 + i * 4 + 0x258)) =
                    initialize_resource_descriptor(*((s32 *)(D_00427D24 + i * 4 + 0x1D8)), 0);
            }
        }
    }
}
