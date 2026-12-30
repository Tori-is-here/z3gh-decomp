#include "sif_rpc_handler_table.h"

extern uint32_t func_0010D0C0(void);
extern int disable_interrupts(void);
extern int enable_interrupts(void);

/* 0x001488E0: initialize SIF DMA, then install the 16-entry user RPC table. */
void configure_sif_rpc_user_handler_table(void)
{
    (void)func_0010D0C0();
    (void)disable_interrupts();
    (void)set_sif_rpc_user_handler_table(
        sif_rpc_user_handler_storage_00436890,
        16);
    (void)enable_interrupts();
}
