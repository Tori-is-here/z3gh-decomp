#include "m2c_prelude.h"
#include <stddef.h>
#include "task_callback.h"

void func_001F2510(u8 *roster);
s32 func_00271500(void);
void func_00271520(s32 category, s32 selection);
void func_0027BA20(s32 side, s32 mode);
void func_002ED840(s32 type, s32 mode, s32 address);
s32 request_audio_resource_on_route(s32 route, u32 resource, s32 options);
void set_audio_route_gain(s32 route, f32 gain);
void set_audio_route_state(int route, char state);
extern s32 D_0040C180[];
extern u8 *D_004283AC;
extern f32 D_004960D4[];
typedef struct { struct { s8 first; s8 second; } pair[4]; } RosterBytePairs4;
typedef struct { struct { s8 first; s8 second; } pair[8]; } RosterPair10;
typedef struct { struct { s8 first; s8 second; } pair[8]; } RosterPair20;
typedef struct { struct { s8 first; s8 second; } pair[10]; } RosterPair68;
typedef struct { struct { s8 first; s8 second; } pair[6]; } RosterPairCCC;
typedef struct { struct { s16 first; s16 second; } pair[411]; } RosterPairAA;
typedef struct { struct { s32 first; s32 second; } pair[57]; } RosterPair6D8;
typedef struct { struct { s16 first; s16 second; } pair[267]; } RosterPair8A0;
typedef struct { struct { s32 first; s32 second; } pair[16]; } RosterPairCD8;
typedef struct { struct { s8 first; s8 second; } pair[304]; } RosterPairD41D;
typedef struct { s128 value[0xC6B]; } RosterVectorRegion;
typedef struct { f32 x; f32 y; f32 z; } RosterFloatTriplet;
typedef struct { u8 x; u8 y; u8 z; } RosterByteTriplet;
typedef struct { u8 x; u8 y; u8 z; } RosterFlagTriplet;
typedef struct SelectionRoster {
    RosterBytePairs4 entry0;
    s32 field08;
    s32 field0C;
    RosterPair10 field10;
    RosterPair20 field20;
    s128 field30;
    s128 field40;
    s32 field50;
    RosterFloatTriplet field54;
    s16 field60;
    s16 field62;
    s16 field64;
    s16 field66;
    RosterPair68 field68;
    s16 field7C;
    s16 field7E;
    s16 field80;
    s16 field82;
    s8 field84;
    s8 field85;
    u8 field86;
    u8 field87;
    u8 field88;
    s8 field89;
    s8 field8A;
    s8 field8B;
    s8 field8C;
    RosterByteTriplet field8D;
    s64 field90;
    s32 field98;
    s32 field9C;
    s8 fieldA0;
    RosterFlagTriplet fieldA1;
    u16 fieldA4;
    s8 fieldA6; s8 fieldA7; s8 fieldA8; s8 fieldA9; RosterPairAA fieldAA;
    RosterPair6D8 field718;
    RosterPair8A0 field8E0;
    RosterPairCCC fieldD0C;
    RosterPairCD8 fieldD18;
    RosterVectorRegion fieldDA0;
    s64 fieldD450;
    s32 fieldD458;
    s8 fieldD45C;
    RosterPairD41D fieldD45D;
} SelectionRoster;

/* Two 16-byte-aligned retail roster records. The destination owner has the
 * same two records at +0x280, after its fixed header. */
extern SelectionRoster D_00543C90[2];
extern void func_0027CFB0(u8 *task);
extern void func_0027E1C0(u8 *task);

extern void func_0027BA20();
void func_0027D170(u8 *arg0)
{
    s32 var_s2;
    s32 temp_s0_2;
    s32 var_s1;
    SelectionRoster *var_s0;
    u8 *temp_s0;
    if (M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        var_s2 = 0;
        var_s1 = 0;
        var_s0 = D_00543C90;
        do {
            SelectionRoster *dst = (SelectionRoster *)(D_004283AC + var_s1 + 0x280);
            dst->entry0 = var_s0->entry0;
            dst->field08 = var_s0->field08;
            dst->field0C = var_s0->field0C;
            dst->field10 = var_s0->field10;
            dst->field20 = var_s0->field20;
            dst->field30 = var_s0->field30;
            dst->field40 = var_s0->field40;
            dst->field50 = var_s0->field50;
            dst->field54 = var_s0->field54;
            dst->field60 = var_s0->field60;
            dst->field62 = var_s0->field62;
            dst->field64 = var_s0->field64;
            dst->field66 = var_s0->field66;
            dst->field68 = var_s0->field68;
            dst->field7C = var_s0->field7C;
            dst->field7E = var_s0->field7E;
            dst->field80 = var_s0->field80;
            dst->field82 = var_s0->field82;
            dst->field84 = var_s0->field84;
            dst->field85 = var_s0->field85;
            dst->field86 = var_s0->field86;
            dst->field87 = var_s0->field87;
            dst->field88 = var_s0->field88;
            dst->field89 = var_s0->field89;
            dst->field8A = var_s0->field8A;
            dst->field8B = var_s0->field8B;
            dst->field8C = var_s0->field8C;
            dst->field8D = var_s0->field8D;
            dst->field90 = var_s0->field90;
            dst->field98 = var_s0->field98;
            dst->field9C = var_s0->field9C;
            dst->fieldA0 = var_s0->fieldA0;
            dst->fieldA1 = var_s0->fieldA1;
            dst->fieldA4 = var_s0->fieldA4;
            dst->fieldA6 = var_s0->fieldA6;
            dst->fieldA7 = var_s0->fieldA7;
            dst->fieldA8 = var_s0->fieldA8;
            dst->fieldA9 = var_s0->fieldA9;
            dst->fieldAA = var_s0->fieldAA;
            dst->field718 = var_s0->field718;
            dst->field8E0 = var_s0->field8E0;
            dst->fieldD0C = var_s0->fieldD0C;
            dst->fieldD18 = var_s0->fieldD18;
            dst->fieldDA0 = var_s0->fieldDA0;
            dst->fieldD450 = var_s0->fieldD450;
            dst->fieldD458 = var_s0->fieldD458;
            dst->fieldD45C = var_s0->fieldD45C;
            dst->fieldD45D = var_s0->fieldD45D;
            func_0027BA20(var_s2, 0);
            func_001F2510(D_004283AC + var_s1 + 0x280);
            var_s1 += sizeof(SelectionRoster);
            ++var_s0;
            var_s2 += 1;
        } while (var_s2 < 2);
        func_002ED840(5, 0, (s32)(D_004283AC + 0x280));
        set_task_callback(arg0, func_0027CFB0);
        set_audio_route_state(1, 1);
    } else {
        M2C_FIELD(D_004283AC, s32 *, 0x54) = 0;
        temp_s0 = D_004283AC + 0xC8;
        {
            s32 motion = (func_00271500() & 0xFF) + 4;
            M2C_FIELD(temp_s0, s32 *, 0x10) = motion;
        }
        func_00271520(2, M2C_FIELD(temp_s0, s32 *, 0x10));
        temp_s0_2 = D_0040C180[func_00271500() & 0xFF];
        set_audio_route_gain(1, *D_004960D4);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, temp_s0_2 | 0x20000u, 0);
        set_task_callback(arg0, func_0027E1C0);
    }
}
