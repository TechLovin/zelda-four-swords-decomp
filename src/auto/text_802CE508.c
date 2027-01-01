// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 mType;
    /* 0x244 */ u8 unk_0x244[0x258 - 0x244];
    /* 0x258 */ u8 mHasEffect;
    /* 0x259 */ u8 mLayerOffset;
};

extern "C" {
extern const f32 lbl_80540E34; /* 0.0f */
extern const f32 lbl_80540E38; /* 8.0f */
extern const f32 lbl_80540E3C;
extern const f32 lbl_80540E40;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
}

/* Appears and disappears in smoke: an actor on layers 8 and up, two effects below. */
extern "C" void fn_802CE508(UnkActor* self) {
    Vec3f pos;

    switch (self->mState) {
        case 0:
            if (self->mParams >> 27 == 0 || self->unkVirtual_0x34() == 1) {
                if (self->mHasEffect) {
                    if (self->mLayer >= 8) {
                        pos.x = lbl_80540E38 + self->mPos.x;
                        pos.y = lbl_80540E38 + self->mPos.y;
                        pos.z = lbl_80540E34;
                        fn_801F9484(fn_801F856C(), 'KMRI', self->mLayer + self->mLayerOffset, &pos, 0, -1, -1);
                    } else {
                        fn_8013CC50(self->mLayer + self->mLayerOffset, &self->mPos, 0x564, 0, 0, NULL, NULL, 1, lbl_80540E3C);
                        fn_8013CC50(self->mLayer + self->mLayerOffset, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80540E40);
                    }
                    fn_801F0E34(self, 0x30003, 0);
                }
                self->mState = 1;
            }
            break;
        case 1:
            if ((self->mType == 2 || self->mType == 3) && !self->unkVirtual_0x34()) {
                if (self->mHasEffect) {
                    if (self->mLayer >= 8) {
                        pos.x = lbl_80540E38 + self->mPos.x;
                        pos.y = lbl_80540E38 + self->mPos.y;
                        pos.z = lbl_80540E34;
                        fn_801F9484(fn_801F856C(), 'KMRI', self->mLayer + self->mLayerOffset, &pos, 0, -1, -1);
                    } else {
                        fn_8013CC50(self->mLayer + self->mLayerOffset, &self->mPos, 0x564, 0, 0, NULL, NULL, 1, lbl_80540E3C);
                        fn_8013CC50(self->mLayer + self->mLayerOffset, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80540E40);
                    }
                    fn_801F0E34(self, 0x30003, 0);
                }
                self->mState = 0;
            } else if (self->mType == 4 && self->unkVirtual_0x34() == 1) {
                self->mState = 2;
            }
            break;
    }
}
