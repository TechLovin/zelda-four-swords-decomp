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

struct UnkStruct_80402628 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x8];
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x26 - 0x24];
    /* 0x26 */ s16 mAlphaTimer;
};

#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_80402628(UnkStruct_80402628* self, s16 duration, u8 startAlpha, u8 endAlpha) {
    if (self->mAlphaTimer < duration - 1) {
        self->mAlphaTimer++;
        self->mPane->setAlpha((f32)self->mAlphaTimer / (f32)duration * (f32)(endAlpha - startAlpha) + startAlpha);
    } else {
        self->unk_0x22 = duration;
        self->mPane->setAlpha(endAlpha);
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset
