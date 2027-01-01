// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkTrail {
    /* 0x00 */ Vec2f mPos;
    /* 0x08 */ u8 unk_0x08[0x8];
    /* 0x10 */ s32 mLayer;
    /* 0x14 */ u8 unk_0x14[0x4];
} UnkTrail; // size 0x18

typedef struct UnkPlayerTrail {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ Vec2f mPos;
    /* 0x10 */ u8 unk_0x10[0x4];
    /* 0x14 */ s32 mLayer;
} UnkPlayerTrail; // size 0x18

// Same actor as in text_80168C38.c
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mPlayer; // the spawn parameters until the init
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x2];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x180 - 0x9C];
    /* 0x180 */ s32 unk_0x180;
    /* 0x184 */ f32 unk_0x184;
    /* 0x188 */ u8 unk_0x188[0x230 - 0x188];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260;
    /* 0x261 */ u8 unk_0x261;
    /* 0x262 */ u8 unk_0x262[0x2];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ UnkTrail mTrail[5];
    /* 0x2EC */ UnkPlayerTrail mPlayerTrail[5];
    /* 0x364 */ Vec3f unk_0x364;
    /* 0x370 */ Box2f unk_0x370;
} UnkActor;

extern s32 lbl_804A0718[]; // angle of each direction
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053D8A8; // 0.0f
extern const f32 lbl_8053D8C0; // 4.0f
extern const f32 lbl_8053D8D8; // 32.0f
extern const f32 lbl_8053D8DC; // 0.5f
extern const f32 lbl_8053D8E0; // 3.0f
extern const f32 lbl_8053D8E4; // 9.0f
extern const f32 lbl_8053D8E8; // 6.0f
extern const f32 lbl_8053D900;
extern const f32 lbl_8053D904; // 1000.0f
extern const f32 lbl_8053D908;
extern const f32 lbl_8053D90C;

void fn_8016890C(UnkActor* self, const Vec3f* pos, s32 layer, Box2f* box);
s32 fn_8023DE58(s32 player); /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline f32 TSinCosTable_sinShort(const SinCosEntry* table, s16 angle) {
    return table[(u16)angle >> 5].sin;
}

static inline f32 TSinCosTable_cosShort(const SinCosEntry* table, s16 angle) {
    return table[(u16)angle >> 5].cos;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053D8A8) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053D8DC * guess * (lbl_8053D8E0 - x * (guess * guess));
}

static inline f32 getEpsilon(void) {
    return lbl_8053D8D8 * lbl_80539D44[0];
}

#pragma cplusplus on
struct TVec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    TVec2f(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    void normalize() {
        f32 squared = lengthSquared(x, y);

        if (!(squared <= getEpsilon())) {
            f32 scale = invSqrt(squared);

            x *= scale;
            y *= scale;
        }
    }
}; // size 0x8
#pragma cplusplus reset

static inline f32 Vec2f_squared(const Vec2f* self) {
    return self->x * self->x + self->y * self->y;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_normalize(Vec2f* self) {
    f32 squared = lengthSquared(self->x, self->y);

    if (!(squared <= 32.0f * lbl_80539D44[0])) {
        f32 scale = invSqrt(squared);

        self->x *= scale;
        self->y *= scale;
    }
}

void fn_80169DCC(UnkActor* self) {
    s32 i;
    f32 scale;
    f32 y;
    f32 x;

    self->mDirection = (self->mPlayer >> 4) & 7;
    self->unk_0x25C = (self->mPlayer >> 8) & 1;
    self->mPlayer &= 3;
    self->unk_0x080 = lbl_8053D900;
    self->unk_0x084 = lbl_8053D900;
    self->unk_0x088 = lbl_8053D8C0;
    self->unk_0x08C = lbl_8053D8C0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;

    for (i = 0; i < 5; i++) {
        self->mTrail[i].mPos.x = self->mPos.x;
        self->mTrail[i].mPos.y = self->mPos.y;
        self->mTrail[i].mLayer = self->mLayer;
    }
    for (i = 0; i < 5; i++) {
        const Vec3f* pos = fn_8023E724(self->mPlayer);

        self->mPlayerTrail[i].mPos.x = pos->x;
        self->mPlayerTrail[i].mPos.y = pos->y;
        self->mPlayerTrail[i].mLayer = fn_8023DE58(self->mPlayer);
    }

    self->unk_0x264 = 0;
    self->unk_0x268 = 0;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->unk_0x250 = 0;
    self->unk_0x364.x = self->unk_0x364.y = self->unk_0x364.z = lbl_8053D8A8;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053D8A8;
    fn_8016890C(self, &self->mPos, self->mLayer, &self->unk_0x370);

    y = lbl_8053D904 * TSinCosTable_cosShort(lbl_8052EBC0, lbl_804A0718[self->mDirection]);
    x = lbl_8053D904 * TSinCosTable_sinShort(lbl_8052EBC0, lbl_804A0718[self->mDirection]);
    scale = x * x + y * y;
    if (!(scale <= lbl_8053D8D8 * lbl_80539D44[0])) {
        scale = invSqrt(scale);
        x *= scale;
        y *= scale;
    }
    if (self->unk_0x25C != 0) {
        self->mVelocity.x = lbl_8053D8E4 * x;
        self->mVelocity.y = lbl_8053D8E4 * y;
    } else {
        self->mVelocity.x = lbl_8053D8E8 * x;
        self->mVelocity.y = lbl_8053D8E8 * y;
    }

    self->unk_0x094 = 0;
    self->unk_0x23C = 4;
    if (self->mDirection > 3) {
        self->mVelocity.x *= lbl_8053D908;
        self->mVelocity.y *= lbl_8053D908;
    }
    self->unk_0x254 = 0;
    self->unk_0x260 = 0;
    self->unk_0x261 = 0;
    self->unk_0x258 = 300;
    self->unk_0x180 = 60;
    self->unk_0x184 = lbl_8053D90C;
    self->unk_0x230 = 0;
}
