#ifndef SLUS_209_98_GS_DISPLAY_MODE_H
#define SLUS_209_98_GS_DISPLAY_MODE_H

#include <stdint.h>

/*
 * In/out record passed to the GS output setup path (0x001489F0 (2004 release)).
 * Offsets are supported by its target loads/stores; most fields remain
 * deliberately unnamed until their callers or initializer are understood.
 */
typedef struct GsDisplayOutputConfiguration {
    int8_t standard_code;              /* +0x00 */
    int8_t option_01;                  /* +0x01 */
    uint8_t copied_bytes_02_to_05[4];  /* +0x02..+0x05 */
    int16_t halfword_06;               /* +0x06 */
    int16_t halfword_08;               /* +0x08 */
    int16_t halfword_0a;               /* +0x0A */
    int16_t halfword_0c;               /* +0x0C */
    int16_t allocation_record_count;    /* +0x0E */
    uint32_t auxiliary_word_10;        /* +0x10 */
    int16_t auxiliary_halfword_14;     /* +0x14 */
    int16_t auxiliary_halfword_16;     /* +0x16 */
    uint32_t auxiliary_word_18;        /* +0x18 */
    uint32_t auxiliary_word_1c;        /* +0x1C */
    int8_t auxiliary_byte_20;          /* +0x20 */
    int8_t auxiliary_byte_21;          /* +0x21 */
    uint8_t derived_flag_22;           /* +0x22, written by setup */
    uint8_t derived_flag_23;           /* +0x23, written by setup */
    uint8_t pixel_storage_format;      /* +0x24, GS PSM-like selector */
    uint8_t reserved_25;               /* +0x25 */
    int16_t configured_width;           /* +0x26, written by setup */
    int16_t configured_height;          /* +0x28, written by setup */
} GsDisplayOutputConfiguration;

/* Base template copied by the scene/video display-mode switch at 0x002E0050 (2004 release). */
extern const GsDisplayOutputConfiguration
    gs_display_configuration_template_old_00456B40;

/*
 * The fixed GS setup area contains two five-qword register records followed
 * by two 0x170-byte GIF packets. These extents come from the buffer selector
 * and the packet DMA call sites; individual packet qwords remain partly open.
 */
typedef struct GsDisplayEnvironmentRecord {
    uint64_t register_qword[5];
} GsDisplayEnvironmentRecord;

typedef struct GsDisplayGifPacket {
    uint64_t qword[46];
} GsDisplayGifPacket;

typedef struct GsDisplayBufferStorage {
    GsDisplayEnvironmentRecord environment[2]; /* +0x00, +0x28 */
    GsDisplayGifPacket packet[2];               /* +0x50, +0x1C0 */
} GsDisplayBufferStorage;

/*
 * Shared EE globals for display setup. The linker/build address map will bind
 * these symbols to the recorded target addresses; source uses names instead
 * of embedding process addresses in every access. The field meanings remain
 * hypotheses where noted in progress/gs-display-mode.md.
 */
extern volatile uint32_t gs_display_mode_flags;             /* 0x0042805C */
extern volatile int8_t gs_display_update_enabled;           /* 0x00428128 */
extern volatile int8_t gs_display_double_height;            /* 0x00428078 */
extern volatile int8_t gs_display_custom_dimensions;         /* 0x00428084 */
extern volatile uint8_t gs_display_output_option;            /* 0x00427970 */

extern volatile uint32_t gs_display_csr_field;              /* 0x0042802C */
extern volatile int16_t gs_display_csr_field_halfword;      /* alias: 0x0042802C */
extern volatile uint32_t gs_display_field_toggle;           /* 0x00428030 */
extern volatile float gs_display_startup_float_old_004703D0;     /* 0x00428050 */
extern volatile uint32_t gs_display_startup_word_old_004703D4;  /* 0x00428054 */
extern volatile int8_t gs_display_state_byte_old_004703E0;       /* 0x004703E0 (2004 release) */
extern volatile int32_t gs_display_frame_interval_old_004703B4; /* 0x004703B4 (2004 release) */
extern volatile int32_t gs_display_frame_countdown_old_004703B8; /* 0x004703B8 (2004 release) */
extern volatile uint32_t gs_display_wakeup_mode_old_004703C8;    /* 0x00428048 */
extern volatile int32_t gs_display_thread_id_old_004703CC;       /* 0x0042804C */
extern volatile uint32_t gs_display_field_ready_mask_old_004703D8; /* 0x004703D8 (2004 release) */
extern volatile int8_t gs_display_frame_active_old_004703E4;     /* 0x004703E4 (2004 release) */
extern volatile int8_t gs_display_update_pending_old_004703E8;   /* 0x00428068 */
extern volatile int8_t gs_display_update_deferred_old_004703EC; /* 0x0042806C */
extern volatile int32_t gs_display_frame_counter_old_004703F0;  /* 0x00428070 */
extern volatile float gs_display_frame_time_scale_old_004703BC; /* 0x0042803C */
extern volatile float gs_display_frame_time_old_004703C0;       /* 0x00428040 */
extern volatile int8_t gs_display_overlay_update_flag_old_004703FC; /* 0x0042807C */
extern volatile int8_t gs_display_overlay_update_flag_old_00470400; /* 0x00428080 */
extern volatile int8_t gs_display_packet_dma_blocked_old_00470408; /* 0x00428088 */
extern volatile uint32_t gs_display_aligned_width_old_00470424;  /* 0x004280A4 */
extern volatile int32_t gs_display_gif_queue_state_old_004704B0; /* 0x00428130 */
extern volatile int32_t gs_display_gif_queue_state_old_004704B4; /* 0x004704B4 (2004 release) */
extern volatile int16_t gs_display_busy_probe_old_0047E084;     /* 0x0047E084 (2004 release) */
extern volatile int16_t gs_display_busy_probe_old_0047E090;     /* 0x0047E090 (2004 release) */

extern volatile float gs_display_width_scale_input;          /* 0x0042808C */
extern volatile float gs_display_height_scale_input;         /* 0x00428090 */
extern volatile int32_t gs_display_pixel_width;               /* 0x00428094 */
extern volatile int32_t gs_display_pixel_height;              /* 0x00428098 */
extern volatile float gs_display_view_width;                  /* 0x004280AC */
extern volatile float gs_display_view_height;                 /* 0x004280B0 */

extern volatile float gs_display_x_ratio;                     /* 0x004280B4 */
extern volatile float gs_display_y_ratio;                     /* 0x004280B8 */
extern volatile float gs_display_view_width_adjusted;         /* 0x004280BC */
extern volatile float gs_display_view_height_adjusted;        /* 0x004280C0 */
extern volatile float gs_display_x_shift;                     /* 0x004280C4 */
extern volatile float gs_display_y_shift;                     /* 0x004280C8 */
extern volatile int32_t gs_display_x_offset;                   /* 0x00428118 */
extern volatile int32_t gs_display_y_offset;                   /* 0x0042811C */
extern volatile float gs_display_x_scale;                      /* 0x00428120 */
extern volatile float gs_display_y_scale;                      /* 0x00428124 */

extern volatile float gs_display_vu_scale_z;                  /* 0x00434700 */
extern volatile float gs_display_vu_scale_w;                  /* 0x004346E8 */
extern volatile float gs_display_vu_offset_z;                 /* 0x00434704 */
extern volatile float gs_display_vu_offset_w;                 /* 0x004346EC */

/* The linker map will bind this reconstructed data symbol to the target base. */
extern volatile GsDisplayBufferStorage gs_display_buffer_storage; /* 0x2047E540 */
#define GS_DISPLAY_BUFFER_STORAGE (&gs_display_buffer_storage)

/* GS/DMAC MMIO registers used by display startup. */
#define GS_CSR (*(volatile uint64_t *)(uintptr_t)0x12001000u)
#define GS_PMODE (*(volatile uint64_t *)(uintptr_t)0x12000000u)
#define GS_DISPFB1 (*(volatile uint64_t *)(uintptr_t)0x12000070u)
#define GS_DISPLAY1 (*(volatile uint64_t *)(uintptr_t)0x12000080u)
#define DMAC_GIF_CHCR (*(volatile uint32_t *)(uintptr_t)0x1000A000u)
#define DMAC_GIF_MADR (*(volatile uint32_t *)(uintptr_t)0x1000A010u)
#define DMAC_GIF_QWC (*(volatile uint32_t *)(uintptr_t)0x1000A020u)
#define DMAC_GIF_TADR (*(volatile uint32_t *)(uintptr_t)0x1000A030u)
#define DMAC_STAT (*(volatile uint32_t *)(uintptr_t)0x1000E010u)
#define DMAC_PCR (*(volatile uint32_t *)(uintptr_t)0x1000E020u)
#define RCNT0_COUNT (*(volatile uint32_t *)(uintptr_t)0x10000000u)
#define RCNT0_MODE (*(volatile uint32_t *)(uintptr_t)0x10000010u)

uint32_t update_gs_display_mode(uint32_t mode_flags);
void initialize_gs_output_configuration(
    GsDisplayOutputConfiguration *configuration);
void initialize_gs_display_output(GsDisplayOutputConfiguration *configuration);
void apply_gs_display_configuration(GsDisplayOutputConfiguration *configuration);
void set_gs_display_output_option(uint32_t option);
void configure_gs_display_buffer(const volatile GsDisplayBufferStorage *display_configuration,
                                 uint32_t buffer_index);
void update_gs_display_frame(void);
void initialize_gs_display_frame_state(void);
void gs_display_frame_write_sync(void);

#endif
