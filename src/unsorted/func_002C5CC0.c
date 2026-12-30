#include "m2c_prelude.h"
#include "motion_object.h"
#include "vu_matrix_state.h"
#include "vu_inline.h"

typedef struct ResourceDrawSetup {
    u8 reserved00[0x2C];
    u32 flags;
    u8 reserved30[6];
    s16 state;
    u8 reserved38[0x18];
    MotionQuaternion rotation;
    MotionVector4 translation;
    u8 *first;
    u8 *second;
    u8 reserved78[0x88];
    s16 mode;
} ResourceDrawSetup;

typedef struct ResourceDrawBank {
    u8 reserved00[0x1A0];
    u8 *header;
} ResourceDrawBank;

extern u8 *D_00427A54;
extern u8 *D_00427A58;
extern s32 D_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);

void func_002C5CC0(void)
{
    ResourceDrawSetup *draw = (ResourceDrawSetup *)D_00427A54;
    if (1 == ((ResourceDrawSetup *)D_00427A54)->mode) {
        ResourceDrawBank *bank = (ResourceDrawBank *)D_00427A58;
        if (!(draw->flags & 1u)) {
            switch (((ResourceDrawSetup *)D_00427A54)->state) {
            case 14:
                save_vu_matrix_and_load_optional(0);
                apply_quaternion_transform_to_vu_matrix(&draw->rotation, &draw->translation);
                D_00427EB8 = 0;
                set_resource_translation_context(bank->header, 0x03003000);
                if (draw->first) {
                    dispatch_descriptor_record_phase_callbacks(draw->first);
                }
                if (draw->second)
                    dispatch_descriptor_record_phase_callbacks(draw->second);
                vu_restore_transform();
                return;
            }
        }
    }
}
