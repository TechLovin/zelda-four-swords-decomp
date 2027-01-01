// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1A0 - 0x18];
    /* 0x1A0 */ s32 mType; // four character code
    /* 0x1A4 */ u8 unk_0x1A4[0x1AC - 0x1A4];
    /* 0x1AC */ Vec3f mPlayerPos[4];
} UnkActor;

extern f32 lbl_80539D40[];     // __float_max
extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053EFC4; // 0.0f
extern const f32 lbl_8053EFE0; // 32.0f
extern const f32 lbl_8053EFE4; // 0.5f
extern const f32 lbl_8053EFE8; // 3.0f

u8 fn_801CCFE4(s32 player);
void fn_801D2CF0(UnkActor* self, const Vec2f* velocity);
u8 fn_801F320C(const UnkActor* self, s32 player);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); // actor manager
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022CAF8(s32 player);
u8 fn_8022F514(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */

static inline BOOL isPlayerLayer(s32 layer, s32 player) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

/* same code as fn_801D0B44 */
static inline u8 canTargetPlayer(UnkActor* self, s32 player) {
    u8 result = FALSE;

    if (fn_801CCFE4(player)) {
        u8 sameLayer = FALSE;

        switch (self->mType) {
            case 'FALL':
            case 'FBGE':
            case 'FLOR':
            case 'HRMN':
            case 'KEPO':
            case 'NAVI':
            case 'SLK2':
            case 'TINK':
            case 'TZOK':
                if (isPlayerLayer(self->mLayer, player)) {
                    sameLayer = TRUE;
                }
                break;
            default:
                sameLayer = fn_801F320C(self, player);
                break;
        }

        if (sameLayer) {
            switch (self->mType) {
                case 'FALL':
                case 'FLOR':
                case 'HRMN':
                case 'KEPO':
                case 'NAVI':
                case 'TINK':
                case 'TNDR':
                case 'TZOK':
                    if (fn_8022CAF8(player) == 4) {
                        result = TRUE;
                    } else if (!fn_8022F514(player)) {
                        result = TRUE;
                    }
                    break;
                default:
                    result = TRUE;
                    break;
            }
        }
    }

    return result;
}

static inline f32 square(f32 x) {
    return x * x;
}

/* same code as fn_801D0DA0 */
static inline f32 getPlayerDistanceSquared(UnkActor* self, s32 player, const Vec3f* pos) {
    const Vec3f* target = &self->mPlayerPos[player];

    return square(target->x - pos->x) + square(target->y - pos->y);
}

/* same code as fn_801D05F8 */
static inline s32 getClosestPlayer(UnkActor* self, const Vec3f* pos, f32 range) {
    s32 closest = -1;
    f32 minDistance = lbl_80539D40[0];
    f32 maxDistance = square(range);
    s32 i;

    for (i = 0; i < 4; i++) {
        if (canTargetPlayer(self, i)) {
            f32 distance = getPlayerDistanceSquared(self, i, pos);

            if (distance < minDistance && (lbl_8053EFC4 == range || distance <= maxDistance)) {
                minDistance = distance;
                closest = i;
            }
        }
    }

    return closest;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EFC4) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053EFE4 * guess * (lbl_8053EFE8 - x * (guess * guess));
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return square(x) + square(y);
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline BOOL Vec2f_isZero(const Vec2f* self) {
    return lengthSquared(self->x, self->y) <= lbl_8053EFE0 * lbl_80539D44[0];
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_normalize(Vec2f* self) {
    if (!Vec2f_isZero(self)) {
        f32 scale = lengthSquared(self->x, self->y);

        scale = invSqrt(scale);
        Vec2f_scale(self, scale);
    }
}

u8 fn_801CECF4(UnkActor* self, s32 actorId, f32 speed, f32 range) {
    s32 player = getClosestPlayer(self, &self->mPos, range);
    s32 id;
    u8 result;

    if (player < 0) {
        return FALSE;
    }

    result = FALSE;
    id = fn_801F9484(fn_801F856C(), actorId, self->mLayer, &self->mPos, 0, -1, -1);
    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            const Vec3f* target = &self->mPlayerPos[player];
            Vec2f velocity;
            f32 length;

            Vec2f_set(&velocity, target->x - self->mPos.x, target->y - self->mPos.y);
            length = lengthSquared(velocity.x, velocity.y);
            if (length <= lbl_8053EFE0 * lbl_80539D44[0]) {
                Vec2f_set(&velocity, lbl_8053EFC4, speed);
            } else {
                if (!(length <= lbl_8053EFE0 * lbl_80539D44[0])) {
                    Vec2f_scale(&velocity, invSqrt(length));
                }
                Vec2f_scale(&velocity, speed);
            }
            fn_801D2CF0(actor, &velocity);
            result = TRUE;
        }
    }

    return result;
}
