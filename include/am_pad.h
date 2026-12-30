#ifndef DBZ_AM_PAD_H
#define DBZ_AM_PAD_H

/* The controller service that follows amMc.c in the executable. */
#include "common.h"

#define PAD_COUNT 2
#define PAD_TYPE_DIGITAL 4
#define PAD_TYPE_DUALSHOCK 7
#define PAD_DIRECTIONS 0xF0
#define PAD_LOCKED 1

/* What the controller library writes. */
typedef struct {
    /* 0x00 */ u8 error;
    /* 0x01 */ u8 type;
    /* 0x02 */ u16 buttons; /* 0 = held */
    /* 0x04 */ u8 sticks[4];
    /* 0x08 */ u8 pressures[12];
    /* 0x14 */ u8 unused_14[12];
} PadReport;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 type;
    /* 0x08 */ s16 has_pressures;
    /* 0x0A */ s16 actuators;
    /* 0x0C */ u16 held;
    /* 0x0E */ u16 pressed;
    /* 0x10 */ u16 released;
    /* 0x12 */ u16 repeated;
    /* 0x14 */ s16 direction_repeat_timer;
    /* 0x16 */ s16 button_repeat_timer;
    /* 0x18 */ s8 sticks[4];
    /* 0x1C */ u8 pressures[12];
    /* 0x28 */ s32 held_frames[16]; /* counts up while held, down while not */
    /* 0x68 */ s8 digital_sticks[4];
    /* 0x6C */ u16 stick_held;
    /* 0x6E */ u16 stick_pressed;
    /* 0x70 */ u16 stick_released;
    /* 0x72 */ u16 stick_repeated;
    /* 0x74 */ s32 stick_held_frames[16];
    /* 0xB4 */ u32 flags;
} Pad;

typedef struct {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 opened;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 analog_locked;
    /* 0x14 */ s32 actuator_count;
    /* 0x18 */ u8 actuator_align[8];
    /* 0x20 */ u8 actuators[8]; /* small motor, large motor */
    /* 0x28 */ void *work;
} PadPort;

extern PadReport g_pad_reports[PAD_COUNT];   /* 0x00586600 */
extern Pad g_pads[PAD_COUNT];                /* 0x00586640 */
extern PadPort g_pad_ports[PAD_COUNT];       /* 0x005867C0 */
extern u8 g_pad_work[PAD_COUNT][0x400];      /* 0x00586840 */

/* controller library calls (libpad) */
s32 func_00116550(s32 mode);
s32 func_00116958(s32 port, s32 slot, void *work);
s32 func_00116CA8(s32 port, s32 slot, PadReport *report);
s32 func_00116D60(s32 port, s32 slot);
s32 func_00116F90(s32 port, s32 slot, s32 actuator, s32 term);
s32 func_001171D0(s32 port, s32 slot, s32 term, s32 index);
s32 func_00117308(s32 port, s32 slot, s32 mode, s32 lock);
s32 func_001173C0(s32 port, s32 slot, u8 *actuators);
s32 func_00117480(s32 port, s32 slot, u8 *align);
s32 func_001176C0(s32 port, s32 slot);
s32 func_00117720(s32 port, s32 slot);

s32 func_00320CC0(s32 index);
void func_00321270(s32 index);
s8 func_003217E0(s8 value, s32 dead_zone);
void clear_mtap_record_preserving_fields(Pad *pad);

void *memset(void *destination, int value, unsigned int size);
void *memcpy(void *destination, const void *source, unsigned int size);

#endif
