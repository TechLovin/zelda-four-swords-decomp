// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
/* Same actor as in text_8015EDF4.c, which sets it up */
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 mType;
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x260 - 0x24C];
    /* 0x260 */ f32 mScale;
    /* 0x264 */ JPABaseEmitter* mEmitters[4];
};

extern "C" {
extern u16 lbl_80539F70[4];    /* effect id for each direction */
extern const f32 lbl_8053D59C; /* 1.0f */
extern const f32 lbl_8053D5A4; /* 0.1f */
extern const f32 lbl_8053D5EC; /* 0.0f */
extern const f32 lbl_8053D610; /* 80.0f */
extern const f32 lbl_8053D614; /* 96.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8015EA2C(UnkActor* self) {
    f32 distance = lbl_8053D5EC;
    s32 direction;

    switch (self->mState) {
    case 0:
        if (self->unkVirtual_0x34()) {
            if (self->unk_0x240 != 0 && (self->mType == 4 || self->mType == 5)) {
                fn_801F0D20(self, 3);
            }
            self->unk_0x240 = 0;
            if (self->mType == 6) {
                self->mState = 4;
            }
        } else {
            self->unk_0x240 = 1;
        }
        break;
    case 1:
        if (self->unkVirtual_0x34()) {
            self->unk_0x240 = 1;
        } else {
            self->unk_0x240 = 0;
        }
        break;
    case 2:
        if (self->unkVirtual_0x34()) {
            self->unk_0x240 = 0;
            self->mState = 4;
            break;
        }
        fn_801EEC98(self, self->mId, 0, &direction, &distance, 0, 0, 0);
        if (self->unk_0x240 == 0) {
            if (direction >= 0 && distance <= lbl_8053D610) {
                self->unk_0x240 = 1;
            }
        } else {
            if (direction >= 0 && distance >= lbl_8053D614) {
                self->unk_0x234 = 8;
                self->unk_0x240 = 0;
            }
        }
        break;
    case 3:
        if (self->unkVirtual_0x34()) {
            self->unk_0x240 = 0;
            self->mState = 4;
            break;
        }
        if (self->unk_0x238 != 0) {
            if (self->unk_0x238 == 1) {
                self->unk_0x238 = 0;
                self->unk_0x240 = 0;
                self->unk_0x23C = 180;
            }
        } else if (self->unk_0x23C == 0) {
            self->unk_0x238 = 120;
            self->unk_0x240 = 1;
        }
        break;
    case 4:
        self->unk_0x240 = 0;
        if (self->mScale < lbl_8053D5A4) {
            JPABaseEmitter* emitter;
            bool soundPlayed = false;

            for (s32 i = 0; i < 4; i++) {
                emitter = self->mEmitters[i];
                if (emitter != 0) {
                    emitter->mFlags |= 1;
                    emitter->mMaxFrame = 1;
                    self->mEmitters[i] = 0;
                    if (!soundPlayed) {
                        fn_801F0E34(self, 0x30061, 0);
                        soundPlayed = true;
                    }
                }
            }
            self->mEmitters[0] = fn_8013CC50(self->mLayer, &self->mPos, lbl_80539F70[self->mDirection], 1, 0, 0, 0, 1, lbl_8053D59C);
            self->mState = 5;
        }
        break;
    case 5:
        break;
    case 6:
        if (self->unk_0x244 != 0) {
            self->unkVirtual_0x30(0xFF, 1);
            self->unk_0x11C = 0;
        }
        break;
    case 7:
        if (self->unk_0x244 != 0) {
            self->unkVirtual_0x30(0xFF, 1);
            self->unk_0x11C = 0;
        }
        break;
    case 8:
        if (self->unk_0x234 == 0) {
            if (self->unk_0x248 == 0) {
                if (self->unk_0x244 != 0) {
                    self->unkVirtual_0x30(0xFF, 1);
                    self->unk_0x234 = 8;
                    self->unk_0x248 = 1;
                }
            } else if (self->unk_0x244 == 0) {
                self->unkVirtual_0x30(0xFF, 1);
                self->unk_0x234 = 8;
                self->unk_0x248 = 0;
            }
        }
        break;
    }
}
#pragma cplusplus reset
