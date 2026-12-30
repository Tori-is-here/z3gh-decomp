#include "m2c_prelude.h"

void append_render_queue_record(u8 *);
extern s32 D_004282B0;
typedef struct QueueEntry { u8 *record; f32 key; } QueueEntry;
extern QueueEntry *D_004282B4;

extern void collect_render_queue_records();
void collect_render_queue_records(u8 *arg0)
{
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_s0_4;
    u8 *temp_s1;
    u8 *temp_s2;
    temp_a1 = *((u8 **)(arg0 + 0x30));
    if (temp_a1 != 0) {
        D_004282B4[D_004282B0].record = temp_a1;
        D_004282B4[D_004282B0].key = 100.0f * *((f32 *)(temp_a1 + 0x28));
        D_004282B0 += 1;
    }
    temp_s0 = *((u8 **)(arg0 + 0x28));
    if (temp_s0 != 0) {
        temp_a1_2 = *((u8 **)(temp_s0 + 0x30));
        if (temp_a1_2 != 0) {
            D_004282B4[D_004282B0].record = temp_a1_2;
            D_004282B4[D_004282B0].key = 100.0f * *((f32 *)(temp_a1_2 + 0x28));
            D_004282B0 += 1;
        }
        temp_s2 = *((u8 **)(temp_s0 + 0x28));
        if (temp_s2 != 0) {
            temp_a0 = *((s32 *)(temp_s2 + 0x30));
            if (((void *)temp_a0) != 0) {
                append_render_queue_record((u8 *)temp_a0);
            }
            temp_a0_2 = *((s32 *)(temp_s2 + 0x28));
            if (((void *)temp_a0_2) != 0) {
                collect_render_queue_records((u8 *)temp_a0_2);
            }
            temp_a0_3 = *((s32 *)(temp_s2 + 0x2C));
            if (temp_a0_3 != 0) {
                collect_render_queue_records((u8 *)temp_a0_3);
            }
        }
        temp_s0_2 = *((u8 **)(temp_s0 + 0x2C));
        if (temp_s0_2 != 0) {
            temp_a0_4 = *((s32 *)(temp_s0_2 + 0x30));
            if (((void *)temp_a0_4) != 0) {
                append_render_queue_record((u8 *)temp_a0_4);
            }
            temp_a0_5 = *((s32 *)(temp_s0_2 + 0x28));
            if (((void *)temp_a0_5) != 0) {
                collect_render_queue_records((u8 *)temp_a0_5);
            }
            temp_a0_6 = *((s32 *)(temp_s0_2 + 0x2C));
            if (temp_a0_6 != 0) {
                collect_render_queue_records((u8 *)temp_a0_6);
            }
        }
    }
    temp_s0_3 = *((u8 **)(arg0 + 0x2C));
    if (temp_s0_3 != 0) {
        temp_a1_3 = *((u8 **)(temp_s0_3 + 0x30));
        if (temp_a1_3 != 0) {
            D_004282B4[D_004282B0].record = temp_a1_3;
            D_004282B4[D_004282B0].key = 100.0f * *((f32 *)(temp_a1_3 + 0x28));
            D_004282B0 += 1;
        }
        temp_s1 = *((u8 **)(temp_s0_3 + 0x28));
        if (temp_s1 != 0) {
            temp_a0_7 = *((s32 *)(temp_s1 + 0x30));
            if (((void *)temp_a0_7) != 0) {
                append_render_queue_record((u8 *)temp_a0_7);
            }
            temp_a0_8 = *((s32 *)(temp_s1 + 0x28));
            if (((void *)temp_a0_8) != 0) {
                collect_render_queue_records((u8 *)temp_a0_8);
            }
            temp_a0_9 = *((s32 *)(temp_s1 + 0x2C));
            if (temp_a0_9 != 0) {
                collect_render_queue_records((u8 *)temp_a0_9);
            }
        }
        temp_s0_4 = *((u8 **)(temp_s0_3 + 0x2C));
        if (temp_s0_4 != 0) {
            temp_a0_10 = *((s32 *)(temp_s0_4 + 0x30));
            if (((u8 *)temp_a0_10) != 0) {
                append_render_queue_record((u8 *)temp_a0_10);
            }
            temp_a0_11 = *((s32 *)(temp_s0_4 + 0x28));
            if (((void *)temp_a0_11) != 0) {
                collect_render_queue_records((u8 *)temp_a0_11);
            }
            temp_a0_12 = *((s32 *)(temp_s0_4 + 0x2C));
            if (temp_a0_12 != 0) {
                collect_render_queue_records((u8 *)temp_a0_12);
            }
        }
    }
}
