// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98; /* animation index */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B0 - 0x2A8];
    /* 0x2B0 */ Vec2f unk_0x2B0;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern f32 lbl_80534C00[]; /* atan table */

/* vertical launch speeds, computed on first use */
extern f32 lbl_8053AC80;
extern s8 lbl_8053AC84;
extern f32 lbl_8053AC88;
extern s8 lbl_8053AC8C;

extern const f32 lbl_8053EFB8; /* -0.2f */
extern const f32 lbl_8053FE18; /* 0.0f */
extern const f32 lbl_8053FE20; /* 1.0f */
extern const f32 lbl_8053FE24; /* -1.0f */
extern const f32 lbl_8053FE28;
extern const f32 lbl_8053FE2C;
extern const f32 lbl_8053FE30;
extern const f32 lbl_8053FE34;
extern const f32 lbl_8053FE38;
extern const f32 lbl_8053FE3C;
extern const f32 lbl_8053FE40;
extern const f32 lbl_8053FE44;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, u8 keepFrame);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F3604(UnkActor* self);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle
void fn_80221670(UnkActor* self);

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053FE44;
}

void fn_8022089C(UnkActor* self, s32 state) {
    switch (state) {
        case 3:
            self->unk_0x60 = lbl_8053FE28;
            self->unk_0x64 = lbl_8053FE28;
            self->unk_0x68 = lbl_8053FE2C;
            self->unk_0x6C = lbl_8053FE2C;
            self->unk_0x80 = lbl_8053FE28;
            self->unk_0x84 = lbl_8053FE28;
            self->unk_0x88 = lbl_8053FE2C;
            self->unk_0x8C = lbl_8053FE2C;
            break;
        case 4:
            self->unk_0x230 &= ~0x4000;
            self->unk_0x60 = lbl_8053FE20;
            self->unk_0x64 = lbl_8053FE20;
            self->unk_0x68 = lbl_8053FE24;
            self->unk_0x6C = lbl_8053FE24;
            self->unk_0x70 = self->unk_0x60;
            self->unk_0x74 = self->unk_0x64;
            self->unk_0x78 = self->unk_0x68;
            self->unk_0x7C = self->unk_0x6C;
            self->unk_0x80 = lbl_8053FE20;
            self->unk_0x84 = lbl_8053FE20;
            self->unk_0x88 = lbl_8053FE24;
            self->unk_0x8C = lbl_8053FE24;
            if (!lbl_8053AC84) {
                lbl_8053AC80 = lbl_8053FE30 * (lbl_8053FE34 * -lbl_8053EFB8);
                lbl_8053AC84 = 1;
            }
            self->mVelocity.z = lbl_8053AC80;
            switch (self->unk_0x2B8) {
                case 0:
                case 1:
                    self->mVelocity.x = lbl_8053FE38;
                    if (self->unk_0x2B8 == 1) {
                        self->mVelocity.x = -self->mVelocity.x;
                    }
                    if (self->unk_0x2BC & 1) {
                        self->mVelocity.x = -self->mVelocity.x;
                    }
                    self->mVelocity.y = lbl_8053FE18;
                    break;
                case 2:
                case 3:
                    self->mVelocity.y = lbl_8053FE38;
                    if (self->unk_0x2B8 == 3) {
                        self->mVelocity.y = -self->mVelocity.y;
                    }
                    if (self->unk_0x2BC & 1) {
                        self->mVelocity.y = -self->mVelocity.y;
                    }
                    self->mVelocity.x = lbl_8053FE18;
                    break;
            }
            fn_801F0E34(self, 0x400C7, 0);
            break;
        case 5:
            self->unk_0x60 = lbl_8053FE28;
            self->unk_0x64 = lbl_8053FE28;
            self->unk_0x68 = lbl_8053FE2C;
            self->unk_0x6C = lbl_8053FE2C;
            self->unk_0x80 = lbl_8053FE28;
            self->unk_0x84 = lbl_8053FE28;
            self->unk_0x88 = lbl_8053FE2C;
            self->unk_0x8C = lbl_8053FE2C;
            if (lbl_8053AAF8->unk_0x7E) {
                self->unk_0x250 = 6;
            } else {
                self->unk_0x250 = 12;
            }
            break;
        case 6:
            fn_801F3604(self);
            self->unk_0x60 = lbl_8053FE20;
            self->unk_0x64 = lbl_8053FE20;
            self->unk_0x68 = lbl_8053FE24;
            self->unk_0x6C = lbl_8053FE24;
            self->unk_0x70 = self->unk_0x60;
            self->unk_0x74 = self->unk_0x64;
            self->unk_0x78 = self->unk_0x68;
            self->unk_0x7C = self->unk_0x6C;
            self->unk_0x80 = lbl_8053FE20;
            self->unk_0x84 = lbl_8053FE20;
            self->unk_0x88 = lbl_8053FE24;
            self->unk_0x8C = lbl_8053FE24;
            if (!lbl_8053AC8C) {
                lbl_8053AC88 = lbl_8053FE30 * (lbl_8053FE3C * -lbl_8053EFB8);
                lbl_8053AC8C = 1;
            }
            self->mVelocity.z = lbl_8053AC88;
            fn_80221670(self);
            self->mVelocity.x = lbl_8053FE40 * (self->unk_0x2B0.x - self->mPos.x);
            self->mVelocity.y = lbl_8053FE40 * (self->unk_0x2B0.y - self->mPos.y);
            self->unk_0x98 = fn_801F681C(atan2Angle(self->mVelocity.x, self->mVelocity.y));
            fn_801D22DC(&self->mAnim, self->unk_0x98 + 8, 0, 0);
            break;
    }
    self->unk_0x24C = 0;
    self->mState = state;
}
