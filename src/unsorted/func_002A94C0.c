#include "m2c_prelude.h"

void func_001327B0(void *, s32, f32, f32);
M2C_UNK func_002A92E0();
void fill_default_view_projection_parameters(void *);
void initialize_view_transform_parameters(void *, s32);
extern f32 D_0040EB44[][7];
extern s8 D_004C6F10[];
extern s32 D_0055FED0[];
extern s32 D_0055FED4[];
extern s32 D_0055FED8[];
extern s32 D_0055FEDC[];
extern s32 D_0055FF08[];
extern M2C_UNK D_0055FF10[];
extern f32 D_0055FF98[];
extern s32 D_0055FF9C[];

void func_002A94C0(u8 *arg0, u8 *arg1)
{
    f32 temp_f22;
    f32 temp_f21;
    f32 temp_f20;
    s32 index;
    f32 *temp_v1;
    temp_v1 = *((f32 **)(arg1 + 0x2C));
    index = *D_004C6F10;
    temp_f22 = temp_v1[1];
    temp_f21 = temp_v1[0];
    temp_f20 = D_0040EB44[index][0];
    initialize_view_transform_parameters(D_0055FED0, index);
    *D_0055FED0 = 0;
    *D_0055FED4 = 0;
    *D_0055FED8 = 0;
    *D_0055FEDC = 0x3F800000;
    *D_0055FF08 |= 1;
    fill_default_view_projection_parameters(D_0055FF10);
    func_001327B0(D_0055FF10, 0, temp_f22, temp_f20);
    *D_0055FF9C = 0;
    *D_0055FF98 = temp_f21;
    *((M2C_UNK(**)(u8 *, u8 *))(arg0 + 0x10)) = func_002A92E0;
    func_002A92E0(arg0, arg1);
}
