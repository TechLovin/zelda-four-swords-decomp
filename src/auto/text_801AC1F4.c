// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkActor_801AC1F4 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C; /* last seen unk_0x108 */
    /* 0x260 */ u8 unk_0x260[0x264 - 0x260];
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
} UnkActor_801AC1F4;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053E744;     /* 0.0f */
extern const f32 lbl_8053E7B0;     /* -10.0f */

u16 fn_801F6874(s32 direction); /* direction to angle */

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

void fn_801AC1F4(UnkActor_801AC1F4* self) {
    u16 direction;

    if (self->unk_0x25C != self->unk_0x108) {
        if (self->unk_0x258 > 0) {
            self->unk_0x258--;
        }
        if (self->unk_0x258 <= 0) {
            self->unk_0xB0 = 0;
        }
        self->unk_0x25C = self->unk_0x108;

        if (self->unk_0x254 == 1 || self->unk_0x254 == 3) {
            self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = self->unk_0x264 = self->unk_0x268 = self->unk_0x26C =
                lbl_8053E744;
            self->unk_0xB0 = 0xA040004;
            self->unk_0x248 = 1;
            self->mState = 12;
        } else {
            direction = (u16)self->mDirection + 0x8000;
            self->unk_0x3C = lbl_8053E7B0 * sinShort(fn_801F6874(direction));
            self->unk_0x40 = lbl_8053E7B0 * cosShort(fn_801F6874(direction));
            self->mState = 5;
        }
    }
}
