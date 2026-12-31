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

/* per player counters */
typedef struct UnkOwner_801008FC {
    /* 0x000 */ u8 unk_0x000[0x260];
    /* 0x260 */ u16 unk_0x260[4];
    /* 0x268 */ u16 unk_0x268[4];
} UnkOwner_801008FC;

typedef struct UnkActor_801008FC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x10C - 0x18];
    /* 0x10C */ s32 mPlayer; /* -1 if none */
    /* 0x110 */ u8 unk_0x110[0x244 - 0x110];
    /* 0x244 */ u8 mKind; /* 1: hurts the player, 2 and up: belongs to player mKind - 2 */
    /* 0x245 */ u8 unk_0x245[0x290 - 0x245];
    /* 0x290 */ UnkOwner_801008FC* mOwner;
} UnkActor_801008FC;

extern const f32 lbl_8053C140;
extern const f32 lbl_8053C144;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_801008FC* actor, u32 soundId, s32 arg2);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkOwner_addCounts(UnkOwner_801008FC* owner, s32 player, s32 count, s32 bonus) {
    owner->unk_0x260[player] += count;
    owner->unk_0x268[player] += bonus;
}

void fn_801008FC(UnkActor_801008FC* self) {
    s32 player = self->mPlayer;

    if (player >= 0) {
        fn_801F0E34(self, 0x40099, 0);
        if (fn_8022F514(player)) {
            player = fn_8022F3DC(player);
        }

        if (self->mKind == 1) {
            Vec3f pos;
            Vec2f center;

            Vec3f_copy(&pos, &self->mPos);
            pos.x += lbl_8053C144;
            fn_8013CC50(self->mLayer, &pos, 0x59, 1, 1, NULL, NULL, 1, lbl_8053C140);
            fn_8013CC50(self->mLayer, &pos, 0x5A, 1, 1, NULL, NULL, 1, lbl_8053C140);
            fn_8013CC50(self->mLayer, &pos, 0x5B, 1, 1, NULL, NULL, 1, lbl_8053C140);
            fn_801F0E34(self, 0x30001, 0);
            center.x = pos.x;
            center.y = pos.y;
            fn_80238548(player, 0, &center, 11);
        } else {
            s32 count = 1;
            s32 bonus = 0;

            if (player == self->mKind - 2) {
                count = 3;
            } else if (self->mKind != 0) {
                bonus = 1;
            }
            self->mOwner->unk_0x260[player] += count;
            self->mOwner->unk_0x268[player] += bonus;
        }
    }
}
