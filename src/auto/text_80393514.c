// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) : x(newX), y(newY), z(newZ) {}

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
}; // size 0x8

struct UnkScales {
    /* 0x00 */ f32 values[12];
}; // size 0x30

/* same actor as in text_80393BF4.c */
struct UnkActor_803939E0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mTimer;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mPlayer;
    /* 0x23C */ s32 mNumber;
    /* 0x240 */ s32 unk_0x240; /* new count */
    /* 0x244 */ s32 unk_0x244; /* the player's count before */
    /* 0x248 */ f32 unk_0x248; /* offset from the player */
    /* 0x24C */ f32 unk_0x24C;
};

extern "C" {
extern const s32 lbl_80475710[10];     /* sounds by number - 1 */
extern const UnkScales lbl_80475738;   /* effect scales */
extern SinCosEntry lbl_8052EBC0[];     /* JMath sin/cos table, 2048 entries */
extern void* lbl_8053AF80;
extern const f32 lbl_805431A8; /* 0.2f */
extern const f32 lbl_805431B8; /* 300.0f */
extern const f32 lbl_805431BC; /* 0.0f */
extern const f32 lbl_805431C0; /* -1.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f& pos, s32 params);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline void UnkActor_createFairy(UnkActor_803939E0* self, const Vec3f* pos) {
    fn_801F9484(fn_801F856C(), 'FARY', self->mLayer, pos, 0, -1, -1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80393514(UnkActor_803939E0* self) {
    if (self->mTimer == 90) {
        UnkScales scales = lbl_80475738;

        fn_8013CC50(self->mLayer, &self->mPos, 0xCB, 0, 0, NULL, NULL, 1, scales.values[0]);
        fn_8013CC50(self->mLayer, &self->mPos, 0xCC, 0, 0, NULL, NULL, 1, scales.values[0]);

        s32 index = 9;
        if (self->mNumber < 10) {
            index = self->mNumber - 1;
        }
        fn_80458880(lbl_8053AF80, lbl_80475710[index], -1);
    }

    s16 angle = self->mTimer % 60 * 0x400;
    if (self->mType == 0) {
        self->mVelocity.x = lbl_805431A8 * sinShort(angle);
        self->mPos += self->mVelocity;
    } else {
        self->unk_0x248 += lbl_805431A8 * sinShort(angle);
        self->unk_0x24C -= lbl_805431A8;
        self->mPos.x = self->unk_0x248 + fn_8023E724(self->mPlayer)->x;
        self->mPos.y = self->unk_0x24C + fn_8023E724(self->mPlayer)->y;
    }

    if (self->mTimer-- == 0) {
        s32 newLevel = self->unk_0x240 / 10;
        s32 oldLevel = self->unk_0x244 / 10;
        s32 level = oldLevel + 1;

        if (newLevel > oldLevel) {
            for (s32 i = 0; i < newLevel - oldLevel; i++) {
                s32 id = -1;

                switch (level) {
                    case 1:
                    case 2:
                        id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer,
                                         Vec3f(fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y, lbl_805431B8), 2);
                        break;
                    case 3:
                    case 4:
                    case 5:
                        id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer,
                                         Vec3f(fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y, lbl_805431B8), 3);
                        break;
                    default:
                        UnkActor_createFairy(self, fn_8023E724(self->mPlayer));
                        break;
                }
                if (id >= 0) {
                    UnkActor_803939E0* rupee = (UnkActor_803939E0*)fn_801F666C(fn_801F856C(), id);

                    if (rupee != NULL) {
                        rupee->mVelocity = Vec3f(lbl_805431BC, lbl_805431BC, lbl_805431C0);
                    }
                }
                level++;
            }
        }

        if (self->unk_0x240 >= 15 && self->unk_0x244 < 15) {
            s32 id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer,
                                 Vec3f(fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y, lbl_805431B8), 2);

            if (id >= 0) {
                UnkActor_803939E0* rupee = (UnkActor_803939E0*)fn_801F666C(fn_801F856C(), id);

                if (rupee != NULL) {
                    rupee->mVelocity = Vec3f(lbl_805431BC, lbl_805431BC, lbl_805431C0);
                }
            }
        }
        self->unk_0x11C = 0;
    }
}
#pragma cplusplus reset
