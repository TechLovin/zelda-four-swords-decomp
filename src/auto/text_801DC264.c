/* Functions from 0x801DC264 to 0x801DC2D4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801DC264 {
    /* 0x000 */ u8 pad_0x0[0xD8];
    /* 0x0D8 */ s32 unk_0xD8; /* elapsed frames */
    /* 0x0DC */ s32 unk_0xDC; /* total frames */
    /* 0x0E0 */ u8 pad_0xE0[0x278 - 0xE0];
    /* 0x278 */ s32 unk_0x278;
} UnkActor_801DC264;

u8 fn_801DC264(UnkActor_801DC264* self) {
    s32 total;
    s32 frame;
    s32 start;
    u8 alpha = 0;

    if (self->unk_0x278 == 1) {
        total = self->unk_0xDC;
        frame = self->unk_0xD8;
        start = total - 25;

        if (frame > start || total < 25) {
            if (total < 25) {
                alpha = frame * 255 / total;
            } else {
                alpha = (frame - start) * 255 / 25;
            }
        }
    }
    return alpha;
}
