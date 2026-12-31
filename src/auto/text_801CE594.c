/* Functions from 0x801CE594 to 0x801CE5D4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801CE594 {
    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x90];
    /* 0xD8 */ s32 unk_0xD8;
    /* 0xDC */ u8 unk_0xDC[0x1C];
    /* 0xF8 */ s32 unk_0xF8;
} UnkStruct_801CE594;

extern const f32 lbl_8053EFD4; /* -0.2f */
extern const f32 lbl_8053EFD8; /* -4.0f */

static inline void addSpeedY(UnkStruct_801CE594* self, f32 accel, f32 minSpeed) {
    self->unk_0x44 += accel;
    if (self->unk_0x44 < minSpeed) {
        self->unk_0x44 = minSpeed;
    }
}

void fn_801CE594(UnkStruct_801CE594* arg0) {
    f32 minSpeed;

    if (arg0->unk_0xD8 > 0 && arg0->unk_0xF8 == 2) {
        return;
    }
    minSpeed = lbl_8053EFD8;
    arg0->unk_0x44 += lbl_8053EFD4;
    if (arg0->unk_0x44 < minSpeed) {
        arg0->unk_0x44 = minSpeed;
    }
}
