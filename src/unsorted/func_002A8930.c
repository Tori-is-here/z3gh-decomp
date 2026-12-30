#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef struct TaskRecord TaskRecord;
typedef void (*TaskCallback)();
typedef struct FadeTask { u8 prefix[0x1C]; TaskCallback callback; } FadeTask;
extern void func_00289150(s32);
extern void func_00289280(s32, s32, s32, s32);
extern void func_002ED860(unsigned long, s32);
extern void *queue_file_read_by_id(u32 file_id, void *destination, int work_option);
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern void retire_tcb_record(TaskRecord *);
extern u8 *D_00428480;
extern void func_002A8780(void);
extern void func_002AF280(u8 *);
extern const char D_00426140[];

extern s32 D_004284AC;
extern u8 *D_004284A8; extern void func_002AF4F0(void); extern char D_00426130[];
void func_002A8930(FadeTask *task)
{
    u8 *state = D_00428480;
    u8 *temp_s0_2;
    s32 item;
    u16 temp_a0;
    if (*((s32 *)(state + 0xC)) == 1) {
        item = ((s32 *)(state + 0x100))[*((s32 *)(state + 0xFC))];
        if (item > 0) {
            func_00289280(0x9500, item, 1, 0x11403000);
            func_00289150(((s32 *)(state + 0x110))[*((s32 *)(state + 0xFC))]);
            ++(*((s32 *)(state + 0xFC)));
            task->callback = (func_002A8780 == 0) ? (0) : (func_002A8780);
        } else {
            if (*((tcb_record **)(state + 8)) != 0) {
                retire_tcb_record((TaskRecord *)(*((tcb_record **)(state + 8))));
                *((tcb_record **)(state + 8)) = 0;
            }
            temp_s0_2 = D_00428480;
            *((s32 *)(temp_s0_2 + 0x14)) = 0x40000002;
            temp_a0 = *((s32 *)(temp_s0_2 + 0x14));
            switch (temp_a0) {
            case 0:

            case 2:

            case 4:
                D_004284AC = 0;
                D_004284A8 = (u8 *)register_tcb((void (*)(tcb_record *))func_002AF4F0, 0, 0xA000, 0x4000, 0,
                                                  D_00426130);
                func_002ED860(0x3000, 0);

            case 1:

            case 5:
                *((void **)(temp_s0_2 + 0x6C)) = queue_file_read_by_id(0x107A4, 0, 0);
                *((void **)(temp_s0_2 + 0x70)) = queue_file_read_by_id(0x107A5, 0, 0);
                *((tcb_record **)(temp_s0_2 + 8)) =
                    register_tcb((void (*)(tcb_record *))func_002AF280, 0, 0xB000, 0x4000, 0, D_00426140);
                break;
            }

            *((s32 *)(temp_s0_2 + 0x98)) = 0;
        }
    }
}
