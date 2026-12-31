// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

/* Same class as UnkClass_80440C6C (text_80440C6C.c) */
class UnkClass_80440C6C {
public:
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ u8 mPaneAlpha[7];
};

/* Pba04, Pba03, Pba02, Pba01, Pbb03, Pbb02, Pbb01 */
extern "C" const u64 lbl_8048FAA8[7];

/* Scales the alpha of every pane by the given rate */
extern "C" void fn_80440E0C(UnkClass_80440C6C* self, f32 rate) {
    for (s32 i = 0; i < 7; i++) {
        self->mScreen->search(lbl_8048FAA8[i])->setAlpha(self->mPaneAlpha[i] * rate);
    }
}
#pragma cplusplus reset
