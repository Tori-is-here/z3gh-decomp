#include "sofdec_playback.h"
#include "mwsfd_runtime.h"
#include <string.h>

typedef struct SofdecPlayerVtable {
    void *entry[9];
} SofdecPlayerVtable;

typedef int (*SofdecPlayerStateQuery)(void *player);
typedef void (*SofdecPlayerSetPath)(void *player, const char *path);
typedef void (*SofdecPlayerAction)(void *player);

extern void FUN_old_00180EC0(void *player, void **decoded_frame);
extern void func_0012FA80(void *destination, void *source, int32_t qword_count);
extern void FUN_old_001817C8(void *player);
extern void FUN_old_00182ED0(void *player, int32_t horizontal, uint32_t vertical);
extern void func_001305F0(void);
extern int enqueue_dma_transfer(uint32_t queue_id, uint32_t channel,
                                uint32_t direction, uint32_t mode,
                                uint32_t tadr, uint32_t madr,
                                uint32_t qwc, uint32_t channel_register_0x80);
extern uint32_t FUN_old_0017F358(const SofdecPlayerCreateOptions *options);
extern void *FUN_old_00180290(const SofdecPlayerCreateOptions *options);
extern void *allocate_pool_block(uint32_t bytes, uint32_t flags,
                                const char *source_file, uint32_t line);
extern void release_pool_block(void *block);
extern char *mw_strcpy(char *destination, const char *source);

extern int32_t signed_word_from_bits(uint32_t bits);

/* 0x00142490 (2004 release): initialize the MWSFD runtime and the one-entry free list. */
void initialize_sofdec_playback_system(void);

/* 0x00143010: release active movie slots before the MWSFD runtime shutdown. */
void shutdown_sofdec_playback_system(void);

/* 0x001427D0 (2004 release): allocate and initialize one amSofdec playback slot. */
int32_t create_sofdec_playback_slot(const SofdecPlaybackCreateInput *input);

/* 0x00142AA0 (2004 release): select a movie path and frame-count policy for one slot. */
int32_t set_sofdec_playback_path(int32_t slot_index, const char *path,
                                 int32_t frame_count);

/* 0x00142B70 (2004 release): set packed player parameters and frame-count policy. */
int32_t set_sofdec_playback_frame_parameters(int32_t slot_index,
                                             int32_t packed_parameters,
                                             int32_t frame_count);

/* 0x00143040: destroy the primary player and restore its one-entry free list. */
void reset_sofdec_playback_slots(void);

/* 0x00143780: destroy one player slot, or delegate the all-slot sentinel. */
void destroy_sofdec_playback_slot(int32_t slot_index);

/* 0x00143BB0: query the player's state, preserving the no-player sentinel. */
int32_t query_sofdec_playback_state(int32_t slot_index)
{
    volatile SofdecPlaybackSlot *slot = &sofdec_playback_slots[slot_index];
    if (slot->player == 0) {
        return -1;
    }
    return ((SofdecPlayerStateQuery)(*((const SofdecPlayerVtable *volatile *)slot->player))->entry[8])(
        slot->player);
}

/* 0x00143AE0: stop one player; the -1 sentinel addresses the primary slot. */
void stop_sofdec_playback_slot(int32_t slot_index);

/* 0x00143C10: report whether the selected playback state is idle or ended. */
int32_t is_sofdec_playback_inactive_or_complete(int32_t slot_index);

/* 0x00142670 (2004 release): advance the primary amSofdec playback slot once per frame. */
void update_primary_sofdec_playback_slot(void);

extern uint32_t sofdec_packet_address(const volatile void *pointer);

extern uint32_t sofdec_texture_scale_exponent(int32_t extent);

/* 0x00142E80 (2004 release): build the GIF and DMA packets for one decoded Sofdec frame. */
int32_t build_sofdec_frame_transfer_packet(int32_t slot_index);
