#include "m2c_prelude.h"

/* First 0x16 bytes of the selection state allocated by 0030D480. */
typedef struct {
    u8 prefix[0xA];
    s8 controller_mask, side;
    u8 gap[4];
    s16 count, selection, top;
} MenuList;

extern u16 D_00586652[], D_005866B2[], D_0058670A[], D_0058676A[];
extern s16 D_0057881E[], D_00578822[];
extern f32 D_004960D0[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00317FD0(u8 *);
extern void func_003179E0(void *);

void func_00318160(MenuList *m)
{
    s16 previous = m->selection;
    s8 mask = m->controller_mask;
    u16 buttons = 0;
    if (mask & 1)
        buttons |= (u16)((*D_00586652) | (*D_005866B2));
    if (mask & 4)
        buttons |= (u16)((*D_0058670A) | (*D_0058676A));
    if (buttons & 0x10) {
        if (previous != 0) {
            --m->selection;
            if (m->selection == 0)
                m->top = 0;
            else if (m->selection < (m->top + 1))
                m->top = m->selection - 1;
        }
    } else if (buttons & 0x40) {
        if ((m->count - 1) > previous) {
            ++m->selection;
            if (m->selection >= (m->count - 1)) {
                m->top = m->count - 8;
                if (m->top < 0)
                    m->top = 0;
            } else if ((m->selection - m->top) > 6)
                m->top = m->selection - 6;
        }
    } else if (buttons & 0x80) {
        if (m->top < 9)
            m->top = 0;
        else
            m->top -= 8;
        m->selection = m->top;
    } else if (buttons & 0x20) {
        if (m->top <= (m->count - 17)) {
            m->top += 8;
            m->selection = m->top;
        } else if (m->top <= (m->count - 9)) {
            m->top = m->count - 8;
            m->selection = m->top;
        }
    }
    if (m->selection >= m->count)
        m->selection = m->count - 1;
    if (m->selection < 0)
        m->selection = 0;
    if (m->top > (m->count - 1))
        m->top = m->count - 1;
    if (m->top < 0)
        m->top = 0;
    D_0057881E[m->side] = m->top;
    D_00578822[m->side] = m->selection;
    if (previous == m->selection) {
        return;
    }
    func_00145200(0, 0, *D_004960D0);
    if (!((*D_004960D0) <= 0.0f))
        func_00145040(0, 0, 2, 0);
    func_00317FD0((u8 *)m);
    func_003179E0(m);
}
