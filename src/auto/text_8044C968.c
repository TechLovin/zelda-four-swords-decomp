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

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x08];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ u8 unk_0x22[0x26 - 0x22];
    /* 0x26 */ s16 unk_0x26;
};

struct UnkStruct_8044C968 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPane* mScreen;
    /* 0x008 */ u8 unk_0x008[0x48 - 0x08];
    /* 0x048 */ UnkPane* unk_0x048[3];
    /* 0x054 */ UnkPane* unk_0x054[3];
    /* 0x060 */ UnkPane* unk_0x060[3];
    /* 0x06C */ u8 unk_0x06C[0xF8 - 0x6C];
    /* 0x0F8 */ s16 unk_0x0F8; /* index into unk_0x108 */
    /* 0x0FA */ s16 unk_0x0FA;
    /* 0x0FC */ u8 unk_0x0FC[0x2];
    /* 0x0FE */ s16 unk_0x0FE;
    /* 0x100 */ u8 unk_0x100[0x108 - 0x100];
    /* 0x108 */ f32 unk_0x108[3];
    /* 0x114 */ f32 unk_0x114;
    /* 0x118 */ f32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x132 - 0x11C];
    /* 0x132 */ s16 unk_0x132;
};

extern "C" {
extern const f32 lbl_80543DF8; /* 300.0f */
extern const f32 lbl_80543DFC; /* 0.0f */

void fn_80402E08(UnkPane* self, f32 x, f32 y);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8044C968(UnkStruct_8044C968* self) {
    for (s32 i = 0; i < 3; i++) {
        fn_80402E08(self->unk_0x048[i], lbl_80543DF8, lbl_80543DFC);
        fn_80402E08(self->unk_0x060[i], lbl_80543DF8, lbl_80543DFC);
        self->unk_0x048[i]->unk_0x20 = 0;
        self->unk_0x060[i]->unk_0x20 = 0;
        self->unk_0x048[i]->mPane->setAlpha(0);
        self->unk_0x048[i]->unk_0x26 = 0;
        self->unk_0x054[i]->mPane->setAlpha(0);
        self->unk_0x054[i]->unk_0x26 = 0;
        self->unk_0x060[i]->mPane->setAlpha(0);
        self->unk_0x060[i]->unk_0x26 = 0;
    }

    self->mScreen->search('Pcul01')->move(lbl_80543DF8 + self->unk_0x114, self->unk_0x118 + self->unk_0x108[self->unk_0x0F8]);
    self->mScreen->search('Pcul01')->setAlpha(0);
    self->unk_0x132 = 0;
    self->unk_0x0FE = 0;
    self->unk_0x0FA = 2;
}
#pragma cplusplus reset
