#include "m2c_prelude.h"
M2C_UNK func_00144CA0();
M2C_UNK func_00296880();
M2C_UNK func_00296AF0();
M2C_UNK func_00296DD0();
s32 func_00296FF0();
s32 func_002A1340();
M2C_UNK func_002C7E30();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK complete_character_resource_context();
M2C_UNK dispatch_registered_resource_format();
s32 evaluate_hyper_control_condition_record();
M2C_UNK populate_object_resource_match_indices();
M2C_UNK release_file_request();
M2C_UNK update_hyper_control_condition_result_cache();
extern s32 D_00427980;
extern u8 *D_0055EC10[];
extern u8 *D_0055EC38[];
extern u8 *D_0055EC3C[];
extern u8 *D_0055EC40[];
extern u8 *D_0055EC44[];
extern u8 *D_0055EC48[];
extern u8 *D_0055EC4C[];
extern u8 *D_0055EC50[];
extern u8 *D_0055EC54[];
extern u8 *D_0055EC58[];
extern s32 D_0055EC8C[];
extern s32 D_0055EC90[];
extern s32 D_0055EC94[];
extern s32 D_0055EC98[];
extern s32 D_0055EC9C[];
extern s32 D_0055ECA0[];
extern s32 D_0055ECC0[];
extern s32 D_0055ECC4[];
extern u8 **D_0055ECC8[];
extern s32 D_0055ECCC[];
extern s32 D_0055ECD0[];
extern f32 D_0055ECD4[];
extern s32 D_0055ECD8[];
extern s32 D_0055ECDC[];
extern s32 D_0055ECE8[];
extern s32 D_0055ECEC[];
extern void func_0029E7D0();
void func_0029E850(u8 *arg0)
{
    s32 i;
    s32 offset;
    u8 **p;
    s32 object;
    s32 index;
    s32 result;
    s32 packet[5];
    void (*callback)();
    if (func_00296FF0() != 0) {
        return;
    }
    if (func_002A1340() != 0) {
        return;
    }
    i = 0;
    p = D_0055EC10;
    do {
        p[10] = *((u8 **)(p[0] + 0x40));
        *((u8 **)(p[0] + 0x40)) = 0;
        release_file_request(p[0], 0);
        p[0] = 0;
        if (i <= 6)
            dispatch_registered_resource_format(*((s32 *)(p[10] + 0x50)));
        i++;
        p++;
    } while (i < 10);
    D_0055EC8C[0] = *((s32 *)(D_0055EC38[0] + 0x50));
    D_0055EC98[0] = *((s32 *)(D_0055EC3C[0] + 0x50));
    D_0055EC90[0] = *((s32 *)(D_0055EC40[0] + 0x50));
    D_0055EC9C[0] = *((s32 *)(D_0055EC44[0] + 0x50));
    D_0055EC94[0] = *((s32 *)(D_0055EC48[0] + 0x50));
    D_0055ECA0[0] = *((s32 *)(D_0055EC4C[0] + 0x50));
    D_0055ECC0[0] = *((s32 *)(D_0055EC50[0] + 0x50));
    complete_character_resource_context(D_0055ECC8[0]);
    func_002C7E30(D_0055ECC8[0]);
    D_00427980 = 0x3E19999A;
    object = *((s32 *)(D_0055ECC8[0][0] + 0x4C));
    D_0055ECCC[0] = object;
    populate_object_resource_match_indices(object, 0, D_0055ECC0[0]);
    D_0055ECD0[0] = 0x10000;
    D_0055ECD8[0] = 0;
    index = ((D_0055ECD0[0] >> 16) - 1) * 4;
    D_0055ECD4[0] = *((s32 *)((D_0055ECD0[0] & 0xffff) * 16 +
                              ((u32)(*((s32 *)(*((s32 *)(index + object + 0x46C)) + 0x14)))) + 8));
    D_0055ECDC[0] = 0;
    D_0055ECE8[0] = 0;
    func_00296DD0(D_0055ECC4[0] + 0x1080);
    func_00296AF0(D_0055ECC4[0] + 0x11A0);
    i = 0;
    offset = 0;
    do {
        func_00296880(D_0055ECC4[0] + offset + 0x80);
        result = evaluate_hyper_control_condition_record(D_0055ECC4[0] + offset + 0x80);
        update_hyper_control_condition_result_cache(*((s32 *)(D_0055ECC4[0] + offset + 0x80)), result);
        i++;
        offset += 0x40;
    } while (i < 0x40);
    D_0055ECEC[0] = -1;
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    packet[0] = 1;
    packet[1] = *((s32 *)(D_0055EC54[0] + 0x44));
    packet[2] = *((s32 *)(D_0055EC58[0] + 0x44));
    packet[3] = *((s32 *)(D_0055EC54[0] + 0x50));
    packet[4] = *((s32 *)(D_0055EC58[0] + 0x50));
    func_00144CA0(packet);
    callback = &func_0029E7D0;
    if (callback == 0) {
        callback = 0;
    } else {
        callback = &func_0029E7D0;
    }
    *((M2C_UNK **)(arg0 + 0x1C)) = callback;
}
