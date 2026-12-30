#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern s32 g_shared_state_mask_context;
extern s32 D_00571960[];
extern s32 D_0057195C[];
extern s32 D_00571958[];
extern s32 D_00571954[];
extern s32 g_active_atr_effect_slots[];

void func_002D2820(void) {
    memset_00125858(g_shared_state_mask_context, 0, 0x4D90);
    (*g_active_atr_effect_slots) = 0;
    (*D_00571954) = 0;
    (*D_00571958) = 0;
    (*D_0057195C) = 0;
    (*D_00571960) = 0;
}
