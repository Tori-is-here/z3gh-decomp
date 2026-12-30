#ifndef DBZ_MODE_EXIT_H
#define DBZ_MODE_EXIT_H

/* Inlined at the top of nearly every game mode callback. The Greatest Hits
 * version added the second half: while D_0046A624 is set, the button behind
 * bit 3 on either controller also leaves the current mode, for mode 4. */
typedef struct ModeExitPad {
    unsigned char unknown_00[0xC];
    unsigned short state;
    unsigned short pressed;
    unsigned char unknown_10[0xA8];
} ModeExitPad;

extern signed char D_0046A624[];
extern signed char D_0046A625[];
extern signed char D_0046A626[];
extern ModeExitPad D_00586640[2];
extern void initialize_game_mode_runtime();

static inline int leave_mode_if_requested(void)
{
    int i;

    if (*D_0046A625) {
        initialize_game_mode_runtime(*D_0046A626);
        return 1;
    }
    if (!*D_0046A624)
        return 0;
    for (i = 0; i < 2; i++) {
        if ((D_00586640[i].state & 1) && (D_00586640[i].pressed & 8)) {
            initialize_game_mode_runtime(4);
            return 1;
        }
    }
    return 0;
}

#endif
