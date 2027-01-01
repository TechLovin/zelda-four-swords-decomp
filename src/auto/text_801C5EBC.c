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

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* same actor as in text_801C573C.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x1AC - 0x9C];
    /* 0x1AC */ Vec3f unk_0x1AC[4]; // positions of the targets, count not known
    /* 0x1DC */ u8 unk_0x1DC[0x33C - 0x1DC];
    /* 0x33C */ s16 mAngle; // 0x8000 is half a turn
    /* 0x33E */ u8 unk_0x33E[0x595 - 0x33E];
    /* 0x595 */ u8 unk_0x595; // calls since the last change of direction
    /* 0x596 */ u8 unk_0x596; // calls until the next one
} UnkActor;

extern f32 lbl_80534C00[]; /* atan table */
extern f32 lbl_80539D44[]; /* __float_epsilon */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EE68; /* 1.0f */
extern const f32 lbl_8053EE70; /* 0.5f */
extern const f32 lbl_8053EE78; /* 1.0f / 32768.0f */
extern const f32 lbl_8053EE7C; /* 0.3f */
extern const f32 lbl_8053EE80; /* 0.05f */
extern const f32 lbl_8053EE90; /* 32.0f */
extern const f32 lbl_8053EE94; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
u8 fn_801CC9F8(const Vec3f* pos, s32 layer);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801CD930(s16* value, s32 target, s32 step);
u8 fn_801CFA70(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer);
void fn_801D11FC(UnkActor* self);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EE68;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EE94;
}

/* Size of an angle, in half turns. */
static inline f32 angleSize(s16 angle) {
    return lbl_8053EE78 * fabsf(angle);
}

void fn_801C5EBC(UnkActor* self, s32 idx, u8 start) {
    s32 layer = self->mLayer;
    u32 isSideView = UnkScene_getUnk131DF(fn_802D6A9C(), layer);

    if (start) {
        self->unk_0x595 = 0;
        if (isSideView && !fn_801CC9F8(&self->mPos, self->mLayer)) {
            switch (self->unk_0x98) {
                case 0:
                    self->mAngle = -0x4000;
                    break;
                case 1:
                    self->mAngle = 0x4000;
                    break;
                default:
                    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE70) {
                        self->mAngle = 0x4000;
                    } else {
                        self->mAngle = -0x4000;
                    }
                    break;
            }
        } else {
            fn_801D11FC(self);
        }
    } else {
        self->unk_0x595++;
        if (self->unk_0x595 >= self->unk_0x596) {
            const Vec3f* target;

            self->unk_0x595 = 0;
            self->unk_0x596 = fn_801CD664(21) + 20;
            target = &self->unk_0x1AC[idx];
            if (isSideView && !fn_801CC9F8(&self->mPos, self->mLayer)) {
                if (angleSize(self->mAngle + 0x4000) < lbl_8053EE80 &&
                    fn_801CFA70(self, (const Vec2f*)&self->mPos, (const Vec2f*)target, self->mLayer) == TRUE) {
                    self->mAngle = -0x4000;
                } else if (angleSize(self->mAngle - 0x4000) < lbl_8053EE80 &&
                           fn_801CFA70(self, (const Vec2f*)&self->mPos, (const Vec2f*)target, self->mLayer) == TRUE) {
                    self->mAngle = 0x4000;
                } else if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE7C) {
                    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE70) {
                        self->mAngle = 0x4000;
                    } else {
                        self->mAngle = -0x4000;
                    }
                } else if (self->mPos.x < target->x) {
                    self->mAngle = -0x4000;
                } else {
                    self->mAngle = 0x4000;
                }
            } else {
                s16 angle = self->mAngle;
                f32 dy = self->mPos.y - target->y;
                f32 dx = self->mPos.x - target->x;
                s32 offset;

                if (!(dx * dx + dy * dy <= lbl_8053EE90 * lbl_80539D44[0])) {
                    angle = atan2Angle(dx, dy);
                }
                offset = fn_801CD664(0x4001) - 0x2000;
                angle += offset;
                fn_801CD930(&self->mAngle, angle, 0xAAA);
            }
        }
    }
}
