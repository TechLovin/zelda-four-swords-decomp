// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

class UnkActor_802E69B0 {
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
    /* 0x060 */ Box2f mBox; // relative to the position
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mSoundIndex; // 0: no sound
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mDuration;
    /* 0x240 */ s32 mTimer;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;

    u8 requestUnk7F5() {
        u8 accepted = FALSE;
        if (unk_0x7F4 == 0) {
            accepted = TRUE;
            unk_0x7F5 = TRUE;
        }
        return accepted;
    }
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u32 lbl_8046F260[4]; /* sound ids */
extern const f32 lbl_80541238;    /* 0.0f */

void fn_801F0D20(UnkActor_802E69B0* self, u32 soundId);
void fn_801F3668(UnkActor_802E69B0* self);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); /* index of the player in the box, or -1 */
}

static inline void Box2f_move(Box2f* box, f32 x, f32 y) {
    box->minX += x;
    box->minY += y;
    box->maxX += x;
    box->maxY += y;
}

static inline void Box2f_setMoved(Box2f* box, const Box2f* src, f32 x, f32 y) {
    box->minX = src->minX;
    box->minY = src->minY;
    box->maxX = src->maxX;
    box->maxY = src->maxY;
    Box2f_move(box, x, y);
}

static inline void UnkActor_getBox(const UnkActor_802E69B0* self, Box2f* box) {
    Box2f_setMoved(box, &self->mBox, self->mPosX, self->mPosY);
}

extern "C" void fn_802E69B0(UnkActor_802E69B0* self) {
    switch (self->mState) {
    case 0: {
        Box2f box;

        UnkActor_getBox(self, &box);
        if (fn_8023AF14(&box, self->mLayer, lbl_80541238, 0) >= 0) {
            if (lbl_8053AB10->unk_0x24->requestUnk7F5() == TRUE) {
                if (self->mParams >> 27 != 0) {
                    self->unkVirtual_0x30(0xFF, 1);
                }
                self->mState = 1;
                self->mTimer = self->mDuration;
                if (self->mSoundIndex != 0) {
                    fn_801F0D20(self, lbl_8046F260[self->mSoundIndex]);
                }
            }
        }
        break;
    }
    case 1:
        if (self->unk_0x238 == 0) {
            if (fn_8023077C() == TRUE) {
                self->mState = 2;
                fn_801F0D20(self, 0x3C);
            }
        } else {
            self->mState = 2;
            fn_801F0D20(self, 0x3C);
        }
        break;
    case 2:
        lbl_8053AB10->unk_0x24->requestUnk7F5();
        if (self->mTimer == 0) {
            self->mState = 3;
        } else {
            self->mTimer--;
        }
        break;
    case 3:
        lbl_8053AB10->unk_0x24->requestUnk7F5();
        if (self->unk_0x238 == 0) {
            if (fn_80230534(0) == TRUE) {
                fn_801F3668(self);
            }
        } else {
            fn_801F3668(self);
        }
        break;
    }
}
