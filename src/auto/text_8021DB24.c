// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBB];
    /* 0xBB */ u8 mAlpha; /* name inferred */
} JPABaseEmitter;

typedef struct UnkActor_8021DB24 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 state;
    /* 0x24C */ u8 unk_0x24C[0x2B8 - 0x24C];
    /* 0x2B8 */ f32 mAlpha;
    /* 0x2BC */ u8 unk_0x2BC[0x2D0 - 0x2BC];
    /* 0x2D0 */ JPABaseEmitter* unk_0x2D0;
    /* 0x2D4 */ JPABaseEmitter* unk_0x2D4;
} UnkActor_8021DB24;

extern const f32 lbl_8053FD58; /* 0.0f */
extern const f32 lbl_8053FD5C; /* 1.0f */
extern const f32 lbl_8053FD80; /* 268.0f */
extern const f32 lbl_8053FD84; /* -1.0f / 204.0f */
extern const f32 lbl_8053FD88; /* 255.0f */

void fn_801CE0A4(UnkActor_8021DB24* self, s32 arg1);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

static inline f32 clamp01(f32 value) {
    if (value > lbl_8053FD5C) {
        value = lbl_8053FD5C;
    } else if (value < lbl_8053FD58) {
        value = lbl_8053FD58;
    }
    return value;
}

static inline s32 isState9(UnkActor_8021DB24* self) {
    s32 result = FALSE;
    switch (self->state) {
        case 9:
            result = TRUE;
            break;
    }
    return result;
}

void fn_8021DB24(UnkActor_8021DB24* self, s32 arg1) {
    fn_801CE0A4(self, arg1);
    if (self->state == 9) {
        f32 ratio = self->mPos.z - lbl_8053FD80;
        ratio *= lbl_8053FD84;
        if (ratio > lbl_8053FD5C) {
            ratio = lbl_8053FD5C;
        } else if (ratio < lbl_8053FD58) {
            ratio = lbl_8053FD58;
        }
        self->mAlpha = lbl_8053FD88 * ratio;
    } else {
        self->mAlpha = lbl_8053FD88;
    }
    fn_8013CB44(self->unk_0x2D0, &self->mPos, 0, -1, isState9(self));
    fn_8013CB44(self->unk_0x2D4, &self->mPos, 0, -1, isState9(self));
    if (self->unk_0x2D0 != NULL) {
        self->unk_0x2D0->mAlpha = self->mAlpha;
    }
    if (self->unk_0x2D4 != NULL) {
        self->unk_0x2D4->mAlpha = self->mAlpha;
    }
}
