/* Functions from 0x801DC758 to 0x801DC790, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801DC758 {
    /* 0x000 */ u8 pad_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x48[0x248 - 0x48];
    /* 0x248 */ s32 unk_0x248; // state
} UnkActor_801DC758;

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

extern const f32 lbl_8053EFB8; /* -0.2f */
extern const f32 lbl_8053F344; /* 0.0f */
void fn_801DC758(UnkActor_801DC758* self) {
    self->unk_0x3C = lbl_8053F344;
    self->unk_0x44 = lbl_8053F344;
    if (self->unk_0x248 == 2) {
        self->unk_0x40 += __fabsf(lbl_8053EFB8);
    } else {
        self->unk_0x40 = lbl_8053F344;
    }
}
