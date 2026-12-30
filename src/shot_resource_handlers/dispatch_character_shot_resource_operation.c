#include "shot_resource_handlers.h"

#include <string.h>

extern const ShotResourceVector4 g_shot_resource_variant_3_basis_old_0044F6E0;
extern const ShotResourceVector4 g_shot_resource_variant_4_basis_old_0044F6F0;

extern float normalize_vector3_in_place(float vector[4]);
extern void build_half_angle_quaternion(ShotResourceVector4 *result,
                                        const ShotResourceVector4 *left,
                                        const ShotResourceVector4 *right);
extern uint16_t func_002119D0(void);
extern void func_0020EB30(ShotResourceMessage *message);
extern void func_0020E5C0(ShotResourceMessage *message);
extern void FUN_old_00214F80(int operation, ShotResourceMessage *message);

void dispatch_character_shot_resource_operation(
    int operation, ShotResourceMessage *message)
{
    if (operation >= 0 && operation < 11) {
        g_shot_resource_operation_callbacks_00420FD0[operation](message);
    }
}

/* Match the EE's VU XYZ subtraction, including preservation of the left W lane. */
extern asm void shot_resource_subtract_xyz(float output[4],
                                           const float left[4],
                                           const float right[4]);


void prepare_shot_resource_message(ShotResourceMessage *message);


void dispatch_character_shot_resource_variant_3(
    const ShotResourceRequest *request);


void dispatch_character_shot_resource_variant_4(
    const ShotResourceRequest *request);
