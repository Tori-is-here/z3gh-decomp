#include "m2c_prelude.h"
typedef struct { s16 state,phase,subphase; u8 pad6[4]; s8 flags,side,setting,pending; u8 pad_e[0x1e]; s16 character; s16 pad2e; s8 pad30; s8 selection,style0,style1,style2,style3,style4,style5; s16 skills[7]; u8 pad44[0x22]; void *graph; } Menu;
typedef struct Task Task;
struct Task { u8 pad[0x1c]; void (*callback)(Task *); u8 pad20[0x10]; Menu *menu; };
typedef struct { f32 x,y,z,w; s16 character,costume,mode,extra,kind,setting,style5,enabled,unknown; u8 pad22[2]; s32 points,initial_points,selection,max_points; s16 count,skills[7]; u16 style1,style2,style3,style0,style4; u8 pad4e[2]; } Slot;
extern u8 D_00578830[];
extern s16 D_00422B30[];
extern u16 D_004121A0[], D_004121D0[],D_00412200[],D_00412230[],D_00412260[],D_00412290[],D_004122C0[];
extern u16 D_0058664E[],D_00586652[],D_005866B2[],D_00586706[],D_0058670A[],D_0058676A[];
extern f32 D_004960D0[];
extern u8 *D_00428574,*D_004282F8;
extern s32 D_00427EB8,D_004282FC,D_00428300;
extern void func_002BD7D0(u64,u8);
extern void func_00145200(s32,s32,f32);
extern void func_00145040(s32,s32,s32,s32*);
extern void func_00317C80(Menu*),func_00316F30(Menu*),func_00318160(Menu*),func_00318450(Menu*);
extern void func_003185F0(Task*);
extern void set_resource_translation_context(const void*,u32);
extern void collect_render_node_graph(void*,s32);
void func_003186C0(Task *task)
{
    u16 secondary = 0;
    u16 primary = 0;
    Menu *menu = task->menu;
    s8 flags = menu->flags;
    u8 sides = 0;
    if (flags & 1) {
        sides |= 1;
        primary |= D_0058664E[0];
        secondary |= D_00586652[0] | D_005866B2[0];
    }
    if (flags & 4) {
        sides |= 2;
        primary |= D_00586706[0];
        secondary |= D_0058670A[0] | D_0058676A[0];
    }
    if (primary & 1) {
        func_002BD7D0(0x0280004000040008ULL, sides);
        secondary = 0;
        primary = 0;
    }
    if (primary & 0x4000) {
        if (menu->pending != 0) {
            s8 side;
            Slot *slot;
            s16 count;
            s32 i;
            u8 *src;
            u8 *dst;
            Menu *q;
            u8 *resource;
            void (*callback)(Task *);
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 3, 0);
            side = menu->side;
            slot = (Slot *)(D_00578830 + side * 0x50 + 0x5e50);
            {
                f32 position;
                if (side)
                    position = 15.0f;
                else
                    position = -15.0f;
                slot->x = position;
            }
            slot->y = 0.0f;
            slot->z = 0.0f;
            slot->w = 1.0f;
            slot->character = D_00422B30[menu->character];
            slot->costume = menu->pad2e;
            slot->mode = 0;
            slot->extra = 0;
            slot->kind = 8;
            slot->setting = menu->setting;
            slot->style5 = D_004122C0[menu->style5];
            slot->enabled = 1;
            slot->unknown = 0;
            slot->points = D_004121A0[menu->selection] + 3000;
            slot->initial_points = D_004121A0[menu->selection] + 3000;
            slot->selection = -1;
            slot->max_points = 7000;
            count = 0;
            i = 0;
            src = (u8 *)menu;
            dst = (u8 *)slot;
            do {
                s16 skill = *((s16 *)(src + 0x38));
                *((s16 *)(dst + 0x36)) = skill;
                if (skill)
                    count++;
                i++;
                src += 2;
                dst += 2;
            } while (i < 7);
            slot->count = count;
            slot->style1 = D_00412200[menu->style1];
            slot->style2 = D_00412230[menu->style2];
            slot->style3 = D_00412260[menu->style3];
            slot->style0 = D_004121D0[menu->style0];
            slot->style4 = D_00412290[menu->style4];
            q = task->menu;
            q->state = 5;
            q->phase = 1;
            q->subphase = 3;
            resource = *((u8 **)(D_00428574 + 0xc));
            D_004282F8 = resource;
            D_00428300 = 0x4000;
            D_004282FC = 0;
            set_resource_translation_context(resource, 0x4000);
            D_00427EB8 = 0;
            if (q->graph) {
                collect_render_node_graph(q->graph, 1);
                q->graph = 0;
            }
            callback = func_003185F0;
            task->callback = (callback == 0) ? (0) : (callback);
        }
    } else if (secondary & 0xf0)
        func_00318160(menu);
    func_00317C80(menu);
    func_00316F30(menu);
    func_00318450(menu);
}
