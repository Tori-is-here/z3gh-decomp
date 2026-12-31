#include "m2c_prelude.h"

typedef struct Selection {
    s8 character;
    s8 character_copy;
    s8 costume;
    s8 unknown_03;
    s8 level;
    s8 stats[7];
    s32 stage;
    s32 unknown_10;
    void *unknown_14;
    s32 capsules[7];
} Selection;

typedef struct Settings {
    u8 unknown_0000[0x11E1];
    s8 character;
    s8 unknown_11E2;
    s8 costume;
    u8 unknown_11E4[3];
    s8 level;
    s8 stats[7];
    u8 unknown_11EF[0x11];
    s32 stage;
} Settings;

extern Settings *D_0055ECC4[];
extern s8 D_004C6F10[];
extern u8 D_004C71A0[];
extern void *D_00428540;
extern void call_sif_rpc_operation_0x21(s32);
extern void call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void func_002B0330(s32 *);
extern void func_002C7EB0(s32, s32, s32);
extern void func_002C56F0(Selection *, s32);
extern void func_002AFDB0(void);
extern void func_002F6DE0(void);
extern void func_00294F40(void *, s32, void (*)(void), s32);

void func_002F6E30(void)
{
    Settings *settings;
    Selection selection;
    s32 i;

    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    settings = D_0055ECC4[0];
    selection.character = D_004C6F10[0];
    selection.character_copy = settings->character;
    selection.costume = settings->costume;
    selection.unknown_03 = settings->unknown_11E2;
    selection.level = settings->level;
    for (i = 0; i < 7; i++)
        selection.stats[i] = settings->stats[i];
    selection.stage = settings->stage;
    selection.unknown_10 = 0;
    selection.unknown_14 = D_004C71A0;
    func_002B0330(selection.capsules);
    func_002C7EB0(selection.character_copy, selection.unknown_03, 2);
    func_002C56F0(&selection, 1);
    func_002AFDB0();
    func_00294F40(D_00428540, 10, func_002F6DE0, 0);
}
