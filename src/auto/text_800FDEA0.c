// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkEntry_800FD498 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mType;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x78];
    /* 0x90 */ u32 mFlags;
} UnkEntry_800FD498;

typedef struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 mCount;
    /* 0x03 */ u8 mNearest;
    /* 0x04 */ UnkEntry_800FD498* mEntries[1];
} UnkStruct_800FD498;

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table
extern const f32 lbl_8053C0B8;     // 0.0f
extern const f32 lbl_8053C0D0;     // 32768.0f / 3.1415927f

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
s32 fn_800FE090(UnkStruct_800FD498* self, const Vec3f& pos, Vec3f* target);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline u8 UnkEntry_canTurnFreely(const UnkEntry_800FD498* entry) {
    return ((entry->mFlags >> 2) & 1) ^ 1;
}

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053C0D0;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053C0D0;
}

// Turns from current towards target, by maxTurn at most.
static inline s32 turnTowards(s32 current, s32 target, s32 maxTurn) {
    s16 diff = target - current;

    if (diff >= 0) {
        if (diff > (s16)maxTurn) {
            return current + maxTurn;
        }
    } else {
        if (diff < -(s16)maxTurn) {
            return current - maxTurn;
        }
    }
    return target;
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline u8 canTurnFreely(const UnkStruct_800FD498* self) {
    return ((self->mEntries[self->mNearest]->mFlags >> 2) & 1) ^ 1;
}

// Turns from current towards target, by maxTurn at most.
static inline s16 limitTurn(s16 current, s16 target, s16 maxTurn) {
    s16 diff = target - current;

    if (diff >= 0) {
        if (diff > maxTurn) {
            return current + maxTurn;
        }
    } else {
        if (diff < -maxTurn) {
            return current - maxTurn;
        }
    }
    return target;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_800FDEA0(UnkStruct_800FD498* self, Vec3f* pos, Vec3f* velocity, s32* layer, s16* angle, s16 maxTurn, f32 speed) {
    Vec3f target;
    Vec3f current;
    s32 result;
    f32 dx;
    f32 dy;
    s16 targetAngle;
    s16 newAngle;

    Vec3f_copy(&current, pos);
    result = fn_800FE090(self, current, &target);
    dx = target.x - pos->x;
    dy = target.y - pos->y;
    targetAngle = atan2s(dx, dy);

    if (layer != NULL) {
        s32 type = self->mEntries[self->mNearest]->mType;

        if (*layer != type) {
            *layer = type;
            velocity->x = dx;
            velocity->y = dy;
            return 4;
        }
    }
    if (lbl_8053C0B8 == velocity->x && lbl_8053C0B8 == velocity->y && UnkEntry_canTurnFreely(self->mEntries[self->mNearest])) {
        newAngle = targetAngle;
    } else {
        s16 oldAngle = atan2s(velocity->x, velocity->y);
        s16 diff = targetAngle - oldAngle;

        if (diff >= 0) {
            if (diff > maxTurn) {
                targetAngle = oldAngle + maxTurn;
            }
        } else if (diff < -maxTurn) {
            targetAngle = oldAngle - maxTurn;
        }
        newAngle = targetAngle;
    }
    velocity->x = speed * sins(newAngle);
    velocity->y = speed * coss(newAngle);
    if (angle != NULL) {
        *angle = newAngle;
    }
    return result;
}
#pragma cplusplus reset
