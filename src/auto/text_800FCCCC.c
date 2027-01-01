// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* same actor as in text_800FCF80.c */
typedef struct UnkActor_800FCCCC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234; /* frames in the current step */
    /* 0x238 */ u8 unk_0x238[0x254 - 0x238];
    /* 0x254 */ u8 unk_0x254; /* step in the current state */
    /* 0x255 */ u8 unk_0x255[0x25C - 0x255];
    /* 0x25C */ f32 unk_0x25C; /* height the actor bobs around */
    /* 0x260 */ u16 unk_0x260; /* bobbing angle */
    /* 0x262 */ u8 unk_0x262[0x27C - 0x262];
    /* 0x27C */ s32 mAnim;
} UnkActor_800FCCCC;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x8];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053BFAC;     /* 0.0f */
extern const f32 lbl_8053BFF4;     /* 5.0f */
extern const f32 lbl_8053BFF8;     /* 20.0f */
extern const f32 lbl_8053BFFC;     /* 10.0f */
extern const f32 lbl_8053C00C;     /* 0.2f */
extern const f32 lbl_8053C074;     /* 0.05f */
extern const f32 lbl_8053C0A8;     /* 140.0f */

void fn_801EEC98(UnkActor_800FCCCC* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_801F0E34(UnkActor_800FCCCC* actor, u32 soundId, s32 arg2);
s32 fn_801F68E0(void* self);
void* fn_801F856C(void);     /* actor manager */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

/* adds step to value, up to max */
static inline void addCalc(f32* value, f32 step, f32 max) {
    *value += step;
    if (*value >= max) {
        *value = max;
    }
}

static inline void startFade(UnkStruct_8053AB10_30* fade, f32 speed) {
    if (fade->unk_0x284 == 0) {
        fade->unk_0x284 = 1;
        fade->unk_0x28C = speed;
    }
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x, f32 y, f32 z) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7FC.x = x;
        camera->unk_0x7FC.y = y;
        camera->unk_0x7FC.z = z;
        camera->unk_0x7F6 = 0;
    }
}

void fn_800FCCCC(UnkActor_800FCCCC* self) {
    f32 distance;
    s32 direction;
    s32 player;
    u16 angle;

    angle = 0;
    distance = lbl_8053BFAC;
    direction = 0;
    player = 0;
    self->unk_0x234++;
    switch (self->unk_0x254) {
    case 0:
        self->mAnim = 3;
        self->unk_0x25C = lbl_8053BFAC;
        fn_801EEC98(self, self->mId, &angle, &direction, &distance, &player, 0, 0);
        if (player >= 0 && fn_8023E724(player)->y - self->mPos.y < lbl_8053C0A8) {
            self->unk_0x254++;
            self->unk_0x234 = 0;
        }
        break;
    case 1:
        if (fn_801F68E0(fn_801F856C()) == 1) {
            self->unk_0x254++;
            self->unk_0x234 = 0;
        }
        break;
    case 2:
        startFade(lbl_8053AB10->unk_0x30, lbl_8053C074);
        requestUnk7F8(lbl_8053AB10->unk_0x24, 4, self->mPos.x, self->mPos.y - lbl_8053BFF8, lbl_8053BFAC);
        if (self->unk_0x234 > 200) {
            self->mAnim = 0;
        }
        if (self->unk_0x234 > 350) {
            self->unk_0x254++;
            self->unk_0x234 = 0;
            fn_801F0E34(self, 0x40028, 0);
        }
        break;
    case 3:
        startFade(lbl_8053AB10->unk_0x30, lbl_8053C074);
        requestUnk7F8(lbl_8053AB10->unk_0x24, 4, self->mPos.x, self->mPos.y - lbl_8053BFF8, lbl_8053BFAC);
        self->unk_0x25C += 0.2f;
        if (self->unk_0x25C >= 10.0f) {
            self->unk_0x25C = 10.0f;
        }
        self->unk_0x260 += 0x200;
        self->mPos.z = self->unk_0x25C + lbl_8053BFF4 * JMASSin(self->unk_0x260);
        if (self->unk_0x234 > 150) {
            self->unk_0x230 = 1;
            self->unk_0x254 = 0;
            self->unk_0x234 = 1000;
        }
        break;
    }
}
