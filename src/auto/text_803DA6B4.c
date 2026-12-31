// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class J2DGrafContext;
class J2DScreen;

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
};

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
} UnkStruct_8053AB10;

typedef struct UnkStruct_803DA6B4 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ J2DPane* unk_0x08;
    /* 0x0C */ J2DPane* unk_0x0C;
    /* 0x10 */ f32 mPosX;
    /* 0x14 */ f32 mPosY;
    /* 0x18 */ f32 mAlphaRate;
    /* 0x1C */ s16 mTimer;
    /* 0x1E */ u8 unk_0x1E; /* base alpha of unk_0x08 */
    /* 0x1F */ u8 unk_0x1F; /* base alpha of unk_0x0C */
    /* 0x20 */ u8 mVisible;
    /* 0x21 */ u8 mIndex;
} UnkStruct_803DA6B4;

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_804774A0[5];

void fn_8013B490(UnkStruct_8053AB10* self);
void fn_8009D340(J2DScreen* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_803DA6B4(UnkStruct_803DA6B4* self);
}

extern "C" void fn_803DA6B4(UnkStruct_803DA6B4* self) {
    self->mAlphaRate = 0.0f;
    if (self->mVisible) {
        self->mTimer++;
        if (self->mTimer <= 26) {
            int diff = self->mTimer - 13;
            if (self->mTimer < 13) {
                diff = 13 - self->mTimer;
            }
            self->mAlphaRate = 50.0f / 255.0f + 205.0f / 255.0f * (diff * diff) / 169.0f;
        } else {
            self->mAlphaRate = 1.0f;
            if (self->mTimer >= 46) {
                self->mTimer = 0;
            }
        }
        if (self->mIndex != 1) {
            self->unk_0x0C->move(self->mPosX, self->mPosY + lbl_804774A0[self->mIndex]);
            self->unk_0x08->setAlpha(self->unk_0x1E * self->mAlphaRate);
            self->unk_0x0C->setAlpha(self->unk_0x1F * self->mAlphaRate);
            fn_8013B490(lbl_8053AB10);
            fn_8009D340(self->mScreen, 0.0f, 0.0f, lbl_8053AB10->mGrafContext);
        }
        self->mVisible = 0;
    } else if (self->mTimer != 0) {
        self->mTimer = 0;
    }
}
#pragma cplusplus reset
