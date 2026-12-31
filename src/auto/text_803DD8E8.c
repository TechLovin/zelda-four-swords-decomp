/* Functions from 0x803DD8E8 to 0x803DD970, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_803DD8E8 {
    /* 0x00 */ u8 unk_0x0[0x78];
    /* 0x78 */ f32 unk_0x78;
    /* 0x7C */ f32 unk_0x7C;
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 mState;
    /* 0x88 */ u8 unk_0x88[0x12];
    /* 0x9A */ s16 unk_0x9A;
} UnkActor_803DD8E8;

extern const f32 lbl_80543604;
extern const f32 lbl_8054360C;
extern const f32 lbl_80543610;

/* adds step to value, stops at max: TRUE once it's reached */
static inline BOOL addClamped(f32* value, f32 step, f32 max) {
    *value += step;
    if (*value >= max) {
        *value = max;
        return TRUE;
    }
    return FALSE;
}

void fn_803DD8E8(UnkActor_803DD8E8* self) {
    self->unk_0x78 += lbl_8054360C;
    if (self->unk_0x78 >= lbl_80543610) {
        self->unk_0x78 = lbl_80543610;
        self->unk_0x7C = lbl_80543604;
        self->unk_0x9A++;
        if (self->unk_0x9A > 100) {
            self->mState = 7;
        }
    }
}

void fn_803DD93C(UnkActor_803DD8E8* self) {
    self->unk_0x7C += lbl_8054360C;
    if (self->unk_0x7C >= lbl_80543610) {
        self->unk_0x7C = lbl_80543610;
        self->mState = 6;
    }
}

