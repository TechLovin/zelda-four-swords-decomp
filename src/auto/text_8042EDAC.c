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
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ UnkPane* unk_0x0C;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u8 unk_0x12;
};

extern "C" {
extern const f32 lbl_80543AF8; /* 0.0f */
extern const f32 lbl_80543AFC;

char* fn_8009F0D0(J2DPane* textBox);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
f32 fn_803832BC(char* dst, s32 messageId, s32 number, char* line2, char* line3);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_8042EDAC(UnkStruct_8042EB24* self, s32 messageId, u8 number) {
    if (self->unk_0x12 == 0) {
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tmmt01')), messageId, number, 0, 0);
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tmmt02')), messageId, number, 0, 0);

        fn_80402E08(self->unk_0x08, lbl_80543AF8, lbl_80543AFC);
        self->unk_0x08->unk_0x20[1] = 0;
        self->unk_0x0C->mPane->setAlpha(0);
        self->unk_0x0C->unk_0x20[3] = 0;
        self->unk_0x10 = 0;
        self->unk_0x12 = 1;
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset
