// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

class UnkScreen_80408F38 {
public:
    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ J2DPane* mScreen;
    /* 0x018 */ u8 unk_0x018[0x62A];
    /* 0x642 */ u8 mAlpha[9];
};

extern "C" {
extern const u64 lbl_8048C5D0[17]; /* pane tags */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80408F38(UnkScreen_80408F38* self, f32 rate) {
    for (s32 i = 0; i < 9; i++) {
        self->mScreen->search(lbl_8048C5D0[i])->setAlpha(self->mAlpha[i] * rate);
    }
}
#pragma cplusplus reset
