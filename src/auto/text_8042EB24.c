// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
};

class UnkPane {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 unk_0x08[6];
    /* 0x20 */ s16 unk_0x20[4];
    /* 0x28 */ u8 mAlpha;
}; // size 0x2C

class UnkStruct_8042EB24 {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ UnkPane* unk_0x0C;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u8 unk_0x12;
};

extern "C" {
extern const f32 lbl_80543AF8; /* 0.0f */
extern const f32 lbl_80543AFC;

void fn_80402E08(UnkPane* self, f32 x, f32 y);
}
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" void fn_8042EB24(UnkStruct_8042EB24* self) {
    fn_80402E08(self->unk_0x08, lbl_80543AF8, lbl_80543AFC);
    self->unk_0x08->unk_0x20[1] = 0;
    self->unk_0x0C->mPane->setAlpha(0);
    self->unk_0x0C->unk_0x20[3] = 0;
    self->unk_0x10 = 0;
    self->unk_0x12 = 0;
}
#pragma cplusplus reset
