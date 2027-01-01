// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

/* screen fade, same object as in text_80119468.c */
typedef struct UnkStruct_80119468 {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mDuration;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 mAlpha;
    /* 0x18 */ f32 mAlphaStep;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
} UnkStruct_80119468;

extern const f32 lbl_8053C798; /* 0.0f */
extern const f32 lbl_8053C7A0; /* 1.0f */
extern const f32 lbl_8053C7B0; /* 255.0f */
extern const f32 lbl_8053C7B4; /* 510.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_80119998(UnkStruct_80119468* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    self->unk_0x0 = 1;
    self->unk_0x1 = 0;
    self->unk_0x2 = 0;
    self->unk_0x4 = 0;
    self->mDuration = arg1;
    self->unk_0xC = arg2;
    self->unk_0x1C = arg3;
    self->unk_0x20 = arg4;
    self->unk_0x24 = arg5;
    self->unk_0x28 = arg7;
    self->unk_0x10 = arg6;
    if (self->unk_0x10 > 0) {
        self->unk_0x2 = 1;
    } else {
        self->unk_0x2 = 0;
    }

    if (self->unk_0x24 == 2) {
        s32 duration;

        switch (arg3) {
        case 0:
        case 1:
            duration = 0x23;
            break;
        case 2:
        default:
            duration = 0x46;
            break;
        }
        self->mDuration = duration;
    }

    switch (self->unk_0x1C) {
    case 0:
        if (self->unk_0x24 == 2) {
            Vec3f pos;

            pos.x = lbl_8053C798;
            pos.y = lbl_8053C798;
            pos.z = lbl_8053C798;
            fn_8013CC50(0, &pos, 0x3EC, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3ED, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3EE, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3EF, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
        }
        self->mAlpha = lbl_8053C7B0;
        self->mAlphaStep = lbl_8053C7B0 / (self->mDuration - 1);
        break;
    case 1:
        if (self->unk_0x24 == 2) {
            Vec3f pos;

            pos.x = lbl_8053C798;
            pos.y = lbl_8053C798;
            pos.z = lbl_8053C798;
            fn_8013CC50(0, &pos, 0x3F0, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3F1, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3F2, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3F3, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
        }
        self->mAlpha = lbl_8053C798;
        self->mAlphaStep = lbl_8053C7B0 / (self->mDuration - 1);
        break;
    case 2:
        if (self->unk_0x24 == 2) {
            Vec3f pos;

            pos.x = lbl_8053C798;
            pos.y = lbl_8053C798;
            pos.z = lbl_8053C798;
            fn_8013CC50(0, &pos, 0x3F0, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3F1, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3F2, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            fn_8013CC50(0, &pos, 0x3F3, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
        }
        self->mAlpha = lbl_8053C798;
        self->mAlphaStep = lbl_8053C7B4 / (self->mDuration - 1);
        break;
    }
}
