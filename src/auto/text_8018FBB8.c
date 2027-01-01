// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect2f; // size 0x10

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* Built by fn_80201D00. */
typedef struct UnkActor_80201D00 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect2f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Rect2f unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 mDirection; // 0-15
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[5];
    /* 0x248 */ s32 unk_0x248[3];
    /* 0x254 */ s32 mTurnDirection; // 1 or -1, alternates between actors
    /* 0x258 */ u8 unk_0x258[0x25C - 0x258];
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 mSpeed;
    /* 0x27C */ Vec3f unk_0x27C;
    /* 0x288 */ Vec3f unk_0x288[6];
    /* 0x2D0 */ Vec3f unk_0x2D0[20];
    /* 0x3C0 */ void* unk_0x3C0[3];
} UnkActor_80201D00;

extern const SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8053AB88;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

static inline f32 JMASSin(s32 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s32 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void UnkActor_80201D00_updateVelocity(UnkActor_80201D00* self) {
    self->unk_0x27C.x = self->mSpeed * JMASSin(4000.0f * self->mDirection);
    self->unk_0x27C.y = self->mSpeed * JMASCos(4000.0f * self->mDirection);
}

/* puts a point 6 units from the actor, in one of 16 directions */
static inline void UnkActor_80201D00_setPoint(UnkActor_80201D00* self, Vec3f* point, s32 direction) {
    s32 angle;

    point->x = self->mPos.x;
    point->y = self->mPos.y;
    point->z = self->mPos.z;
    angle = 4000.0f * (direction & 0xF);
    point->x += 6.0f * JMASSin(angle);
    point->y += 6.0f * JMASCos(angle);
}

extern const f32 lbl_8053E1C8; /* 4000.0f */
extern const f32 lbl_8053E1CC; /* 6.0f */
extern const f32 lbl_8053E1D8; /* 0.0f */
extern const f32 lbl_8053E1E0; /* 1.0f */
extern const f32 lbl_8053E1F8; /* -6.0f */
extern const f32 lbl_8053E1FC; /* 15.0f */
extern const f32 lbl_8053E200; /* 0.3f */
extern const f32 lbl_8053E204; /* 1.3f */
void fn_8018FBB8(UnkActor_80201D00* self) {
    int i;
    s32 angle;

    self->unk_0x080.left = lbl_8053E1F8;
    self->unk_0x080.top = lbl_8053E1F8;
    self->unk_0x080.right = lbl_8053E1CC;
    self->unk_0x080.bottom = lbl_8053E1CC;
    self->unk_0x060.left = lbl_8053E1F8;
    self->unk_0x060.top = lbl_8053E1F8;
    self->unk_0x060.right = lbl_8053E1CC;
    self->unk_0x060.bottom = lbl_8053E1CC;

    for (i = 0; i < 3; i++) {
        self->unk_0x248[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        self->mTimers[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        self->unk_0x288[i].x = self->mPos.x;
        self->unk_0x288[i].y = self->mPos.y;
        self->unk_0x288[i].z = self->mPos.z;
    }
    for (i = 0; i < 20; i++) {
        self->unk_0x2D0[i].x = self->mPos.x;
        self->unk_0x2D0[i].y = self->mPos.y;
        self->unk_0x2D0[i].z = self->mPos.z;
    }
    for (i = 0; i < 3; i++) {
        self->unk_0x3C0[i] = NULL;
    }

    self->mDirection = lbl_8053E1FC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x25C = self->mDirection;
    self->unk_0x260 = self->mDirection;
    self->unk_0x264 = -1;
    self->unk_0x27C.x = self->mSpeed * JMASSin(lbl_8053E1C8 * self->mDirection);
    self->unk_0x27C.y = self->mSpeed * JMASCos(lbl_8053E1C8 * self->mDirection);
    self->unk_0x27C.z = lbl_8053E1D8;
    self->mTimers[2] = 8;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053E1D8;
    self->unk_0x268 = lbl_8053E200;
    self->unk_0x26C = lbl_8053E1E0;
    self->unk_0x270 = lbl_8053E1E0;
    self->unk_0x274 = lbl_8053E1D8;
    self->mSpeed = lbl_8053E204;
    if ((lbl_8053AB88 & 1) == 0) {
        self->mTurnDirection = 1;
    } else {
        self->mTurnDirection = -1;
    }
    lbl_8053AB88++;
    lbl_8053AB88 &= 1;
    self->unk_0x0B0 = 0x12202;
    self->mState = 0;
    self->unk_0x27C.x = self->mSpeed * JMASSin(lbl_8053E1C8 * self->mDirection);
    self->unk_0x27C.y = self->mSpeed * JMASCos(lbl_8053E1C8 * self->mDirection);

    self->unk_0x288[3].x = self->mPos.x;
    self->unk_0x288[3].y = self->mPos.y;
    self->unk_0x288[3].z = self->mPos.z;
    angle = lbl_8053E1C8 * ((self->mDirection - 2) & 0xF);
    self->unk_0x288[3].x += lbl_8053E1CC * JMASSin(angle);
    self->unk_0x288[3].y += lbl_8053E1CC * JMASCos(angle);

    self->unk_0x288[4].x = self->mPos.x;
    self->unk_0x288[4].y = self->mPos.y;
    self->unk_0x288[4].z = self->mPos.z;
    angle = lbl_8053E1C8 * ((self->mDirection + 2) & 0xF);
    self->unk_0x288[4].x += lbl_8053E1CC * JMASSin(angle);
    self->unk_0x288[4].y += lbl_8053E1CC * JMASCos(angle);
}
