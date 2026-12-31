// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
struct UnkBox2f {
    /* 0x00 */ f32 x1;
    /* 0x04 */ f32 y1;
    /* 0x08 */ f32 x2;
    /* 0x0C */ f32 y2;
};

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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

/* Same object as in text_8044C028.c and text_8044C14C.c */
struct UnkStruct_8044C038 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ J2DPane* mScreen;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ u8 unk_0x18;
};

extern "C" {
UnkBox2f* fn_80095FB4(J2DPane* pane);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8044C038(UnkStruct_8044C038* self) {
    if (self->unk_0x18 != 0) {
        f32 x1 = fn_80095FB4(self->mScreen->search('Tp01'))->x1;
        self->mScreen->search('Tp01')->move(x1, self->unk_0x0C - self->unk_0x14);
        f32 x2 = fn_80095FB4(self->mScreen->search('Tp02'))->x1;
        self->mScreen->search('Tp02')->move(x2, self->unk_0x10 - self->unk_0x14);
    }
}
#pragma cplusplus reset
