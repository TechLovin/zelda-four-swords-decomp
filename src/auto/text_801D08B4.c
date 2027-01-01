// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x1A0 - 0x8];
    /* 0x1A0 */ s32 mType; // four character code
    /* 0x1A4 */ u8 unk_0x1A4[0x1AC - 0x1A4];
    /* 0x1AC */ Vec3f mPlayerPos[4];
} UnkActor;

u8 fn_801CCFE4(s32 player);
u8 fn_801F320C(const UnkActor* self, s32 player);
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

/* same code as fn_801D0D50 */
static inline u8 isPlayerInRange(UnkActor* self, s32 player, const Vec3f* pos, f32 range) {
    const Vec3f* target = &self->mPlayerPos[player];
    u8 result = FALSE;

    if (square(target->x - pos->x) + square(target->y - pos->y) <= square(range)) {
        result = TRUE;
    }
    return result;
}

u8 fn_801D08B4(UnkActor* self, s32 player, const Vec3f* pos, f32 range) {
    u8 result = FALSE;

    if (player >= 0 && player < 4) {
        if (canTargetPlayer(self, player) && isInRange(&self->mPlayerPos[player], pos, range)) {
            result = TRUE;
        }
    }

    return result;
}
