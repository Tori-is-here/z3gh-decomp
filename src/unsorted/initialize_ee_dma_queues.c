#include <stdint.h>
typedef struct EeDmaQueueState {
 uint16_t interrupt_registration_flags;
 uint16_t unknown_02;
 int16_t queued_count, read_index, write_index, submitted_count;
} EeDmaQueueState;
typedef struct EeDmaTransfer { uint32_t channel, chcr, tadr, madr, qwc, channel_register_0x80; } EeDmaTransfer;
extern volatile EeDmaQueueState D_00436080[2];
extern volatile int32_t D_00428130[2];
extern volatile int8_t D_00436040[16];
extern volatile int8_t D_00436050[16];
extern volatile int8_t D_00436060[16];
extern volatile int8_t D_00436070[16];
extern volatile int32_t D_00427F8C;
extern EeDmaTransfer * volatile D_00427F90[2];
extern void *calloc_001248A0(uint32_t, uint32_t);
extern void configure_ee_dma_queue(uint32_t, uint16_t);
extern void register_ee_dma_interrupt_handlers(void);
void initialize_ee_dma_queues(uint32_t ring_capacity, int32_t install_default_handlers)
{
  int32_t channel;
  for (channel = 0; channel < 2; ++channel)
  {
    D_00436080[channel].interrupt_registration_flags = 0;
    D_00428130[channel] = -1;
  }

  for (channel = 0; channel < 16; ++channel)
  {
    D_00436040[channel] = -1;
    D_00436050[channel] = -1;
    D_00436060[channel] = -1;
    D_00436070[channel] = -1;
  }

  D_00427F8C = ring_capacity;
  for (channel = 0; channel < 2; ++channel)
  {
    EeDmaTransfer *ring = calloc_001248A0(0x40, ring_capacity * sizeof(EeDmaTransfer));
    D_00427F90[channel] = ring;
  }

  if (install_default_handlers)
  {
    configure_ee_dma_queue(0, 6);
    configure_ee_dma_queue(1, 0x300);
    register_ee_dma_interrupt_handlers();
  }
}
