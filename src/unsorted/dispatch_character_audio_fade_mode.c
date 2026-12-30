#include "character_audio_resource_request.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"
#include <stdint.h>
extern const uint32_t *D_004082E8[];
extern void func_0021B0B0(uint32_t);
extern void func_0021A7F0();
extern char D_004219E8[];
void dispatch_character_audio_fade_mode(int32_t mode)
{
    if (mode >= 0)
        goto dispatch;
    {
        volatile uint8_t *const render_data = g_render_data_base;
        const int32_t pending_route = *((volatile int32_t *)(render_data + 0x684u));
        if (pending_route <= -1)
            goto done;
        {
            CharacterAudioResourceRequestRecord *const route =
                (void *)(render_data + 0x5c4u + pending_route * 0x20u);
            CharacterAudioFadeTaskContext *task;
            if (route->unknown_1c != 0) {
                task = (CharacterAudioFadeTaskContext *)route->unknown_1c;
            } else {
                task = (void *)register_tcb((uintptr_t)func_0021A7F0, 0u, 0x4080u, 0x20u, 0x00800002u,
                                            D_004219E8);
            }
            task->request_record_30 = route;
            task->route_gain_factor_34 = route->route_gain_factor_00;
            task->destination_gain_38 = 0.0f;
            task->elapsed_3c = 0.0f;
            task->duration_40 = 120.0f;
            route->unknown_1c = (uintptr_t)task;
            *((volatile int32_t *)(render_data + 0x684u)) = -1;
        }
    }
done:
    return;

dispatch:
    func_0021B0B0(D_004082E8[0][mode]);
}
