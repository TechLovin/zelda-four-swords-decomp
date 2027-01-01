// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* Class and method names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void func_0x08();
    /* 0x0C */ virtual void func_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
};

struct UnkActor_803AC998 {
    /* 0x000 */ u8 unk_0x000[0x94];
    /* 0x094 */ J2DPane* unk_0x094;
    /* 0x098 */ J2DPane* unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xA0 - 0x9C];
    /* 0x0A0 */ J2DPane* unk_0x0A0;
    /* 0x0A4 */ J2DPane* unk_0x0A4;
    /* 0x0A8 */ u8 unk_0x0A8[0x400 - 0xA8];
    /* 0x400 */ f32 unk_0x400; // resting y of unk_0x094
    /* 0x404 */ u8 unk_0x404[0x408 - 0x404];
    /* 0x408 */ f32 unk_0x408; // resting y of unk_0x098
    /* 0x40C */ f32 unk_0x40C; // resting y of unk_0x0A4
    /* 0x410 */ f32 unk_0x410; // resting y of unk_0x0A0
    /* 0x414 */ u8 unk_0x414[0x440 - 0x414];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 unk_0x444[0x450 - 0x444];
    /* 0x450 */ s32 unk_0x450;
    /* 0x454 */ u8 unk_0x454[0x4C1 - 0x454];
    /* 0x4C1 */ u8 mState;
};

extern "C" {
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern const f32 lbl_80543404; // -150.0f
extern const f32 lbl_80543408; // 12.0f

TBox2* fn_80095FB4(J2DPane* self); // J2DPane::getGlbBounds
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

extern "C" void fn_803AC998(UnkActor_803AC998* self) {
    self->mTimer--;
    if (fn_80309C4C(lbl_8053AD30, 0x100, -1)) {
        if (self->mTimer >= 60) {
            if (self->unk_0x450 < 2) {
                self->unk_0x098->mVisible = FALSE;
                f32 x = fn_80095FB4(self->unk_0x098)->x0;
                self->unk_0x098->move(x, self->unk_0x408);
            } else {
                if (self->unk_0x094->mVisible) {
                    self->unk_0x094->mVisible = FALSE;
                    f32 x = fn_80095FB4(self->unk_0x094)->x0;
                    self->unk_0x094->move(x, self->unk_0x400);
                }
                if (self->unk_0x0A0->mVisible) {
                    self->unk_0x0A0->mVisible = FALSE;
                    f32 x = fn_80095FB4(self->unk_0x0A0)->x0;
                    self->unk_0x0A0->move(x, self->unk_0x410);
                }
            }
            self->unk_0x0A4->mVisible = TRUE;
            f32 x = fn_80095FB4(self->unk_0x0A4)->x0;
            self->unk_0x0A4->move(x, self->unk_0x40C);
            fn_80458880(lbl_8053AF80, 0x2C, -1);
        }
        self->mTimer = 0;
    }

    s32 timer = self->mTimer;
    if (timer == 0) {
        self->mTimer = 150;
        self->mState = 0x1D;
    } else if (timer >= 138) {
        f32 offset = lbl_80543404 * ((f32)(12 - (timer - 138)) / lbl_80543408);
        if (self->unk_0x450 < 2) {
            f32 x = fn_80095FB4(self->unk_0x098)->x0;
            self->unk_0x098->move(x, self->unk_0x408 + offset);
        } else {
            if (self->unk_0x094->mVisible) {
                f32 x = fn_80095FB4(self->unk_0x094)->x0;
                self->unk_0x094->move(x, self->unk_0x400 + offset);
            }
            if (self->unk_0x0A0->mVisible) {
                f32 x = fn_80095FB4(self->unk_0x0A0)->x0;
                self->unk_0x0A0->move(x, self->unk_0x410 + offset);
            }
        }
        if (self->mTimer == 138) {
            if (self->unk_0x450 < 2) {
                self->unk_0x098->mVisible = FALSE;
            } else {
                if (self->unk_0x094->mVisible) {
                    self->unk_0x094->mVisible = FALSE;
                }
                if (self->unk_0x0A0->mVisible) {
                    self->unk_0x0A0->mVisible = FALSE;
                }
            }
            self->unk_0x0A4->mVisible = TRUE;
            f32 x = fn_80095FB4(self->unk_0x0A4)->x0;
            self->unk_0x0A4->move(x, self->unk_0x40C + offset);
        }
    } else if (timer >= 128) {
        f32 x = fn_80095FB4(self->unk_0x0A4)->x0;
        f32 offset = lbl_80543404 * ((f32)(timer - 128) / lbl_80543408);
        self->unk_0x0A4->move(x, self->unk_0x40C + offset);
        if (self->mTimer == 128) {
            if (self->unk_0x450 < 2) {
                x = fn_80095FB4(self->unk_0x098)->x0;
                self->unk_0x098->move(x, self->unk_0x408);
            } else {
                if (self->unk_0x094->mVisible) {
                    x = fn_80095FB4(self->unk_0x094)->x0;
                    self->unk_0x094->move(x, self->unk_0x400);
                }
                if (self->unk_0x0A0->mVisible) {
                    x = fn_80095FB4(self->unk_0x0A0)->x0;
                    self->unk_0x0A0->move(x, self->unk_0x410);
                }
            }
            fn_80458880(lbl_8053AF80, 0x2C, -1);
        }
    }
}
