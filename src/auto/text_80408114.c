// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

class UnkScreen_80408114 {
public:
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ J2DPane* mScreen;
    /* 0x010 */ u8 unk_0x010[0x340 - 0x10];
    /* 0x340 */ s32 unk_0x340; // selected area
    /* 0x344 */ s32 unk_0x344; // previously selected area
    /* 0x348 */ u8 unk_0x348[0x350 - 0x348];
    /* 0x350 */ s32 mState;
    /* 0x354 */ u8 unk_0x354[0x40E - 0x354];
    /* 0x40E */ s16 mAreaTimers[8];
};

extern "C" {
extern const u64 lbl_8048C2B8[8]; /* pane tags 'Pwarea01' - 'Pwarea08' */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80408114(UnkScreen_80408114* self) {
    if (self->mState == 11 || self->mState == 12 || self->mState == 13) {
        for (s32 i = 0; i < 8; i++) {
            f32 alpha;

            if (i == self->unk_0x340) {
                self->mAreaTimers[i]++;
                if (self->mAreaTimers[i] < 15) {
                    alpha = 155.0f * (self->mAreaTimers[i] / 15.0f);
                    if (alpha > 150.0f) {
                        alpha = 150.0f;
                    } else if (alpha < 0.0f) {
                        alpha = 0.0f;
                    }
                } else {
                    f32 ratio;

                    if (self->mAreaTimers[i] >= 115) {
                        self->mAreaTimers[i] = 15;
                    }
                    if (self->mAreaTimers[i] < 65) {
                        ratio = (self->mAreaTimers[i] - 15) / 50.0f;
                    } else {
                        ratio = (100 - (self->mAreaTimers[i] - 15)) / 50.0f;
                    }
                    alpha = 105.0f * ratio + 150.0f;
                    if (alpha > 255.0f) {
                        alpha = 255.0f;
                    } else if (alpha < 150.0f) {
                        alpha = 150.0f;
                    }
                }
            } else if (i == self->unk_0x344) {
                if (self->mAreaTimers[i] >= 15) {
                    self->mAreaTimers[i] = 15;
                }
                if (self->mAreaTimers[i] > 0) {
                    self->mAreaTimers[i]--;
                }
                alpha = 155.0f * (self->mAreaTimers[i] / 15.0f);
                if (alpha > 150.0f) {
                    alpha = 150.0f;
                } else if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
            } else {
                alpha = 0.0f;
                self->mAreaTimers[i] = 0;
            }
            self->mScreen->search(lbl_8048C2B8[i])->setAlpha(alpha);
        }
    } else {
        for (s32 i = 0; i < 8; i++) {
            self->mAreaTimers[i] = 0;
            self->mScreen->search(lbl_8048C2B8[i])->setAlpha(0);
        }
    }
}
#pragma cplusplus reset
