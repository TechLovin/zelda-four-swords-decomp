// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
};

struct UnkStruct_8040245C {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x26 - 0x8];
    /* 0x26 */ s16 mAlphaTimer;
};

#pragma cplusplus reset

extern const f32 lbl_80543868; /* 0.5f */
extern const f32 lbl_8054386C; /* 1.0f */
#pragma cplusplus on
extern "C" BOOL fn_8040245C(UnkStruct_8040245C* self, s16 duration, u8 startAlpha, u8 endAlpha, u8 easing) {
    f32 ratio;

    self->mAlphaTimer++;
    if (self->mAlphaTimer >= duration) {
        self->mAlphaTimer = 0;
    }

    if (easing == 1) {
        if (self->mAlphaTimer < duration / 2) {
            ratio = (f32)(self->mAlphaTimer * self->mAlphaTimer) / ((duration * lbl_80543868) * (duration * lbl_80543868));
        } else {
            s32 time = self->mAlphaTimer - duration / 2;
            ratio = lbl_8054386C - (f32)(time * time) / ((duration * lbl_80543868) * (duration * lbl_80543868));
        }
    } else {
        s32 time = duration - self->mAlphaTimer;
        if (self->mAlphaTimer < duration / 2) {
            time = self->mAlphaTimer;
        }
        ratio = (f32)time / (duration * lbl_80543868);
    }

    self->mPane->setAlpha(ratio * (f32)(endAlpha - startAlpha) + startAlpha);
    return FALSE;
}
#pragma cplusplus reset
