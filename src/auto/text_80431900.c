// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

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
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    void show() { mVisible = true; }
    void hide() { mVisible = false; }

    /* 0x04 */ u8 unk_0x04[0xAC];
    /* 0xB0 */ u8 mVisible;
};

class UnkPane {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 unk_0x08[6];
    /* 0x20 */ s16 unk_0x20[4];
    /* 0x28 */ u8 mAlpha;
}; // size 0x2C

class UnkSelectWindow {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ J2DPane* mScreen;
    /* 0x0C */ UnkPane* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0xD8];
    /* 0xE8 */ s16 unk_0xE8;
    /* 0xEA */ u8 unk_0xEA;
    /* 0xEB */ u8 unk_0xEB;
    /* 0xEC */ u8 unk_0xEC;
};

extern "C" {
extern const f32 lbl_80543AF8; /* 0.0f */
extern const f32 lbl_80543AFC;

s32 fn_8009F0D0(J2DPane* textBox);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_8042EF9C(UnkSelectWindow* self, s32 arg1, s32 arg2, s32 arg3);
void fn_8042F6DC(UnkSelectWindow* self);
}
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" BOOL fn_80431900(UnkSelectWindow* self, s32 arg1, s32 arg2, u8* arg3) {
    if (self->unk_0xEC == 0) {
        fn_8042EF9C(self, fn_8009F0D0(self->mScreen->search('Twt01')), arg1, arg2);

        if (arg3 != NULL) {
            self->mScreen->search('Pwcur01')->mVisible = TRUE;
            self->mScreen->search('Pwcur02')->mVisible = TRUE;
        } else {
            self->mScreen->search('Pwcur01')->mVisible = FALSE;
            self->mScreen->search('Pwcur02')->mVisible = FALSE;
        }

        fn_80402E08(self->unk_0x0C, lbl_80543AF8, lbl_80543AFC);
        self->unk_0x0C->unk_0x20[1] = 0;
        self->unk_0xE8 = 0;
        self->unk_0xEB = 0;
        self->unk_0xEC = 1;
        fn_8042F6DC(self);

        if (arg3 != NULL) {
            *arg3 = self->unk_0xEA;
        }
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset
