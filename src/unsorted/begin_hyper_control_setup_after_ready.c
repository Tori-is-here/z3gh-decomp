#include "scene_hyper_control_transition.h"
#include "scene_hyper_control_readiness.h"
#include "tcb_scheduler.h"
#include <stdint.h>

typedef struct SetupBlock {
    uint32_t words[4];
} SetupBlock;
extern SetupBlock D_old_00453DC0;
extern uint32_t D_0055EC60[];
extern uint32_t D_0055EC8C[];
extern uint32_t D_0055EC98[];
extern uint32_t D_0055ECA4[];
extern void func_00298030(void);
extern uint32_t func_00230260(uint32_t);
extern void run_scene_hyper_control_controller(tcb_record *);
extern void func_002952A0(void *, void *, void *, void *, const void *,
                         uint32_t, uint32_t, uint32_t);

void begin_hyper_control_setup_after_ready(tcb_record *task)
{
    func_00298030();
    if (func_00230260(D_0055ECA4[0]) == 0xffu) {
        {
            int16_t setup[8] = {7, 4, -32766, -1, 255, 0, 0, 0};
            func_002952A0(D_0055EC60, D_0055EC8C, D_0055EC98, D_0055ECA4, setup, 0x9200u, 0x20000u, 0x300000u);
            *((uint32_t *)(((uint8_t *)task) + 0x1c)) = (run_scene_hyper_control_controller == 0)
                                                            ? (0)
                                                            : ((uint32_t)run_scene_hyper_control_controller);
        }
    }
}
