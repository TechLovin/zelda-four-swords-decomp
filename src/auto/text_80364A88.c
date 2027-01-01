// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkWalkAnims {
    /* 0x00 */ s32 walk[4][4];
    /* 0x40 */ s32 stand[4];
} UnkWalkAnims;

typedef struct UnkWalkTables {
    /* 0x000 */ u8 unk_0x000[0x228];
    /* 0x228 */ UnkWalkAnims anims;
    /* 0x278 */ u8 unk_0x278[0x748 - 0x278];
    /* 0x748 */ s32 frames[4];
    /* 0x758 */ s32 type1Timers[4];
    /* 0x768 */ s32 timers[4];
} UnkWalkTables;

typedef struct UnkWalker {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x238 - 0x48];
    /* 0x238 */ s32 mType;
    /* 0x23C */ s32 mStep;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x25C - 0x24C];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ s32 mFrameDuration;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 mAnim;
    /* 0x270 */ u8 unk_0x270[0x2F4 - 0x270];
    /* 0x2F4 */ const f32* mStepDistance;
    /* 0x2F8 */ f32 mDistance;
} UnkWalker;

// Tables of this actor's original file, the same as in text_80362680.c (probably one file with this one).
/* textures by type and direction */
const s32 lbl_80474320[19][4] = {
    { 0x3AC, 0x3B0, 0x3A8, 0x3A4 },
    { 0x39C, 0x3A0, 0x398, 0x394 },
    { 0x3C0, 0x3BA, 0x3B4, 0x3C6 },
    { 0x436, 0x438, 0x434, 0x432 },
    { 0x484, 0x486, 0x482, 0x480 },
    { 0x490, 0x492, 0x48E, 0x48C },
    { 0x49C, 0x49E, 0x49A, 0x498 },
    { 0x4AA, 0x4AC, 0x4A8, 0x4A6 },
    { 0x4BC, 0x4BE, 0x4BA, 0x4B8 },
    { 0x4CA, 0x4CC, 0x4C8, 0x4C6 },
    { 0x4D8, 0x4DA, 0x4D6, 0x4D4 },
    { 0x4E6, 0x4E8, 0x4E4, 0x4E2 },
    { 0x4F4, 0x4F6, 0x4F2, 0x4F0 },
    { 0x502, 0x504, 0x500, 0x4FE },
    { 0x50E, 0x510, 0x50C, 0x50A },
    { 0x51A, 0x51C, 0x518, 0x516 },
    { 0x528, 0x52A, 0x526, 0x524 },
    { 0x534, 0x536, 0x532, 0x530 },
    { 0x382, 0x384, 0x380, 0x37E },
};
/* frame durations by type */
const s32 lbl_80474450[21][2] = {
    { 20, 2 }, { 20, 2 }, { 12, 2 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 },
    { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 },
    { 15, 0 }, { 15, 0 }, { 15, 0 }, { 20, 0 }, { 20, 0 }, { 20, 0 }, { 15, 2 },
};
const f32 lbl_804744F8[5] = { 80.0f, 80.0f, 224.0f, 80.0f, 80.0f };
const f32 lbl_8047450C[5] = { 112.0f, 80.0f, 160.0f, 80.0f, 112.0f };
const f32 lbl_80474520[5] = { 144.0f, 80.0f, 96.0f, 80.0f, 144.0f };
const f32 lbl_80474534[5] = { 176.0f, 80.0f, 32.0f, 80.0f, 176.0f };
/* textures by type and direction; the last row is for standing still, by type */
const s32 lbl_80474548[5][4] = {
    { 0x353, 0x356, 0x350, 0x34D },
    { 0x388, 0x38B, 0x385, 0x382 },
    { 0x361, 0x364, 0x35E, 0x35B },
    { 0x36F, 0x372, 0x36C, 0x369 },
    { 0x34B, 0x388, 0x359, 0x367 },
};
const s32 lbl_80474598[4] = { 6, 9, 3, 0 };
const s32 lbl_804745A8[4] = { 0x38E, 0x391, 0x38B, 0x388 };
const s32 lbl_804745B8[150] = {
    0x3C0, 0x3BA, 0x3B4, 0x3C6,
    0x2C4, 0x2C6, 0x2C2, 0x2C0,
    0x100, 0x102, 0x0FE, 0x0FC,
    0x0F0, 0x0F2, 0x0EE, 0x0EC,
    0x0F8, 0x0FA, 0x0F6, 0x0F4,
    0x0D3, 0x0DB, 0x0CB, 0x0C3,
    0x386, 0x347, 0x3CE, 0x3D0,
    0x37A, 0x37C, 0x37F, 0x3C8,
    0x3CA, 0x3CC, 0x3D2, 0x3D4,
    0x3D7, 0x3DA, 0x398, 0x3FA,
    0x34A, 0x3F9, 0x3FB,
    0x2D6, 0x2D8, 0x2D4, 0x2D2,
    0x2EA, 0x2EC, 0x2E8, 0x2E6,
    0x087, 0x08B, 0x083, 0x07F,
    0x077, 0x07B, 0x073, 0x06F,
    0x053, 0x056, 0x050, 0x04D,
    0x436, 0x438, 0x434, 0x432,
    0x478, 0x47C,
    0x484, 0x486, 0x482, 0x480,
    0x490, 0x492, 0x48E, 0x48C,
    0x49C, 0x49E, 0x49A, 0x498,
    0x4AA, 0x4AC, 0x4A8, 0x4A6,
    0x4BC, 0x4BE, 0x4BA, 0x4B8,
    0x4CA, 0x4CC, 0x4C8, 0x4C6,
    0x4D8, 0x4DA, 0x4D6, 0x4D4,
    0x4E6, 0x4E8, 0x4E4, 0x4E2,
    0x4F4, 0x4F6, 0x4F2, 0x4F0,
    0x502, 0x504, 0x500, 0x4FE,
    0x50E, 0x510, 0x50C, 0x50A,
    0x51A, 0x51C, 0x518, 0x516,
    0x528, 0x52A, 0x526, 0x524,
    0x534, 0x536, 0x532, 0x530,
    0x120, 0x122, 0x125, 0x124, 0x126, 0x128, 0x12B, 0x12A, 0x12C, 0x132,
    0x138, 0x13A, 0x146, 0x148, 0x14A, 0x14C, 0x152, 0x154, 0x130, 0x475,
    0x382, 0x384, 0x380, 0x37E, 0x537,
};
/* animations: durations end with a negative value, each followed by its frames */
const s8 lbl_80474810[9] = { 8, 8, 8, 8, 8, 8, 8, 8, -1 };
const s8 lbl_8047481C[23] = { 5, 5, 5, 5, 5, 5, 5, 5, 10, 15, 15, 5, 5, 5, 5, 5, 5, 5, 5, 10, 15, 15, -1 };
const s8 lbl_80474834[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
const s8 lbl_80474840[23] = { 0, 1, 0, 1, 0, 1, 0, 1, 0, 3, 2, 4, 5, 4, 5, 4, 5, 4, 5, 4, 3, 2, 0 };
const s32 lbl_80474858[4] = { 0x3BF, 0x3C2, 0x3BC, 0x3B9 };
/* probably several tables, their borders are unknown */
const u8 lbl_80474868[484] = {
    0, 0, 0, 0, 13, 13, 13, 13, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 2, 2, 2, 1, 3, 4, 4, 8, 5, 5, 8,
    6, 6, 8, 7, 7, 9, 10, 10, 10, 10, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 11, 11, 11, 11, 11, 11, 11, 11, 12, 12, 12, 12, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
    8, 8, 10, 10, 8, 8, 10, 10, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 0, 8, 8, 8, 8, 8, 0, 0, 0, 3, 2, 8, 4,
    2, 4, 2, 4, 2, 22, 1, 2, 4, 2, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 1, 3, 1, 1, 1, 3, 3, 1, 3, 3, 1, 3,
    3, 4, 5, 5, 5, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6,
    6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 5, 5,
    1, 1, 5, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
    1, 1, 1, 1, 1, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2, 2, 2, 2,
    0, 0, 0, 0,
};
const f32 lbl_80474A4C[4] = { 0.9f, 1.0f, 0.8f, 0.7f };
const s32 lbl_80474A5C[3] = { 0x38B, 0x388, 0x38E };
/* walking animation: frames, and their durations for type 1 and for the others */
const s32 lbl_80474A68[4] = { 0, 1, 2, 1 };
const s32 lbl_80474A78[4] = { 9, 7, 9, 7 };
const s32 lbl_80474A88[4] = { 10, 7, 10, 7 };

extern const f32 lbl_80542B0C; /* 0.0f */
extern const f32 lbl_80542B5C; /* -1.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

extern const s32 lbl_80474548[5][4];
extern const s32 lbl_80474A68[4];
extern const s32 lbl_80474A78[4];
extern const s32 lbl_80474A88[4];
void fn_80364A88(UnkWalker* self) {
    f32 speed;

    if (self->unk_0x248 == 0) {
        speed = fn_80047090(&self->mVelocity);
        Vec3f_add(&self->mPos, &self->mVelocity);
        self->mDistance += speed;
        if (self->mStepDistance != NULL) {
            if (self->mDistance >= *self->mStepDistance) {
                self->mDistance = lbl_80542B0C;
                self->mStepDistance++;
                self->mStep++;
                if (self->mStep == 1) {
                    Vec3f_set(&self->mVelocity, lbl_80542B0C, lbl_80542B5C * speed, lbl_80542B0C);
                    self->mAnim = lbl_80474548[self->mType][1];
                } else if (self->mStep == 2) {
                    Vec3f_set(&self->mVelocity, speed, lbl_80542B0C, lbl_80542B0C);
                    self->mAnim = lbl_80474548[self->mType][3];
                } else if (self->mStep == 3) {
                    Vec3f_set(&self->mVelocity, lbl_80542B0C, speed, lbl_80542B0C);
                    self->mAnim = lbl_80474548[self->mType][0];
                } else if (self->mStep == 4) {
                    Vec3f_set(&self->mVelocity, speed, lbl_80542B0C, lbl_80542B0C);
                    self->mAnim = lbl_80474548[self->mType][3];
                } else {
                    self->mAnim = lbl_80474548[4][self->mType];
                    self->mFrameTimer = self->mFrameDuration = 15;
                    if (self->mType == 1) {
                        self->mFrame = 1;
                    } else {
                        self->mFrame = 0;
                    }
                    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80542B0C;
                    self->mStepDistance = NULL;
                }
            }
            if (self->mFrameTimer == 0) {
                self->mFrameIndex++;
                if (self->mFrameIndex >= 4) {
                    self->mFrameIndex = 0;
                }
                if (self->mType == 1) {
                    self->mFrameTimer = lbl_80474A78[self->mFrameIndex];
                } else {
                    self->mFrameTimer = lbl_80474A88[self->mFrameIndex];
                }
                self->mFrame = lbl_80474A68[self->mFrameIndex];
            }
        } else if (self->mType != 1 && self->mFrameTimer == 0) {
            self->mFrameTimer = self->mFrameDuration;
            self->mFrame ^= 1;
        }
    }
}
