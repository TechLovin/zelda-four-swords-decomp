// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct UnkRect {
    /* 0x0 */ f32 mLeft;
    /* 0x4 */ f32 mTop;
    /* 0x8 */ f32 mRight;
    /* 0xC */ f32 mBottom;
};

struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
};

struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
}; /* size 0x784 */

struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
}; /* size 0xF0C */

/* Same actor as in text_80379584.c */
class UnkActor {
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
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x090; /* packed parameters */
    /* 0x094 */ u8 unk_0x094[0x16C - 0x94];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x23C - 0x19C];
    /* 0x23C */ s32 mState;
    /* 0x240 */ u8 unk_0x240; /* player that has to push */
    /* 0x241 */ u8 mStep;
    /* 0x242 */ u8 mTimer;
    /* 0x243 */ u8 mCount;
};

extern "C" {
extern const UnkRect lbl_804751F8[5]; /* rects, by step */
extern const f32 lbl_80475248[4];     /* counts needed for the next step */
extern const f32 lbl_80543014;        /* 0.0f */
extern const f32 lbl_8054301C;        /* 18.5f */
extern const f32 lbl_80543020;        /* -7.5f */
extern const f32 lbl_80543024;        /* 7.5f */

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D7D0(UnkList_8020D60C* list, s32 id);
s32 fn_80238BC4(s32 id);
void fn_80238E08(s32 id);
s32 fn_80239108(s32 id);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
void* fn_802D6A9C(void);
void fn_802D7584(void* self, s32 index, u8 value);
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->mLeft = left;
    self->mTop = top;
    self->mRight = right;
    self->mBottom = bottom;
}

static inline void UnkRect_move(UnkRect* self, f32 x, f32 y) {
    self->mLeft += x;
    self->mTop += y;
    self->mRight += x;
    self->mBottom += y;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803792C8(UnkActor* self) {
    UnkRect rect;
    rect.mLeft = self->mRect.mLeft;
    rect.mTop = self->mRect.mTop;
    rect.mRight = self->mRect.mRight;
    rect.mBottom = self->mRect.mBottom;
    rect.mLeft += self->mPosX;
    rect.mTop += self->mPosY;
    rect.mRight += self->mPosX;
    rect.mBottom += self->mPosY;
    fn_80239914(&rect, self->mLayer, self->mId);

    s32 id = self->mId;
    UnkStruct_804CB8B0* manager = fn_8020D58C();
    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);

    switch (self->mState) {
    case 0:
        if (fn_80239108(self->mId) >= 1) {
            s32 player = fn_80238BC4(self->mId);
            if (self->unk_0x240 == player && player >= 0 && player < 4) {
                self->mTimer++;
                if (self->mTimer >= 20) {
                    if (!((self->unk_0x090 >> 4) & 1)) {
                        fn_802D7584(fn_802D6A9C(), self->unk_0x16C, player + 1);
                    }
                    fn_80238E08(self->mId);
                    self->mCount++;
                    if (lbl_80475248[self->mStep] < self->mCount) {
                        self->mStep++;
                        fn_801F0E34(self, 0x3004B, 0);
                    }
                    UnkRect_set(&self->mRect, lbl_80543020, lbl_80543020, lbl_8054301C - self->mCount / 4,
                                lbl_80543024);
                    if (self->mStep == 3) {
                        UnkRect_set(&self->mRect, lbl_80543020, lbl_80543020, lbl_80543014, lbl_80543024);
                        self->unkVirtual_0x30(0xFF, 1);
                        self->mState = 2;
                    }
                }
                break;
            }
        }
        self->mTimer = 0;
        break;
    case 1:
        self->mStep++;
        self->mTimer = 0;
        UnkRect_set(&self->mRect, lbl_804751F8[self->mStep].mLeft, lbl_804751F8[self->mStep].mTop,
                    lbl_804751F8[self->mStep].mRight, lbl_804751F8[self->mStep].mBottom);
        if (self->mStep == 4) {
            self->unkVirtual_0x30(0xFF, 1);
            self->mState = 2;
        } else {
            self->mState = 0;
        }
        break;
    case 2:
        break;
    }
}
#pragma cplusplus reset
