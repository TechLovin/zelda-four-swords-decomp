// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x3C */ Vec3f mVelocity;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_80541D10;     /* 0.0f */
extern const f32 lbl_80541D14;     /* 8.0f */
extern const f32 lbl_80541D18;     /* 1.0f */
extern const f32 lbl_80541D20;
extern const f32 lbl_80541D3C; /* 3.0f */
extern const f32 lbl_80541D44;
extern const f64 lbl_80541D68; /* 2.5 */
extern const f32 lbl_80541D70; /* 1280.0f */
extern const f32 lbl_80541D74;
extern const f32 lbl_80541D78;

u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */
void* fn_801F856C(void);    /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);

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

static inline f32 sinShort(s32 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s32 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkActor_setAngleVelocity(UnkActor* self, s32 angle) {
    Vec3f velocity;

    angle += (s32)(1280.0f - 4096.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
    velocity.z = 3.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + 3.0f;
    velocity.x = 2.0f * sinShort(angle);
    velocity.y = 2.0f * cosShort(angle);
    Vec3f_copy(&self->mVelocity, &velocity);
}

static inline void UnkActor_setRandomVelocity(UnkActor* self) {
    Vec3f velocity;

    velocity.z = 3.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + 3.0f;
    velocity.y = 2.0f - 4.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    velocity.x = 2.0f - 4.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

void fn_8032A4FC(s32 id, s32 angle, u8 useAngle) {
    UnkActor* actor;
    UnkActor* rupee;
    u32 type;
    Vec3f pos;

    actor = fn_801F666C(fn_801F856C(), id);
    if (actor != NULL) {
        Vec3f_copy(&pos, &actor->mPos);
        pos.x += 8.0f;
        pos.y += 12.0f;
        pos.z = 0.0f;

        type = fn_80067334(2.5 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
        id = fn_801F8544(fn_801F856C(), 'RUPY', actor->mLayer, &pos, type);
        if (id >= 0) {
            rupee = fn_801F666C(fn_801F856C(), id);
            if (rupee != NULL) {
                if (useAngle) {
                    Vec3f velocity;

                    angle += (s32)(1280.0f - 4096.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
                    velocity.z = 3.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + 3.0f;
                    velocity.x = 2.0f * sinShort(angle);
                    velocity.y = 2.0f * cosShort(angle);
                    Vec3f_copy(&rupee->mVelocity, &velocity);
                } else {
                    Vec3f velocity;

                    velocity.z = 3.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + 3.0f;
                    velocity.y = 2.0f - 4.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
                    velocity.x = 2.0f - 4.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
                    Vec3f_copy(&rupee->mVelocity, &velocity);
                }
            }
        }
    }
}
