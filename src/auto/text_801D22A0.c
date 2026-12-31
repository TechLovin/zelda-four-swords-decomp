// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 index;
} AnimPlayer;

void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);

// Switches to another animation; returns whether it changed.
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode) {
    BOOL changed = FALSE;

    if (anim->index != index) {
        fn_801D22DC(anim, index, mode, 0);
        changed = TRUE;
    }
    return changed;
}
