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

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053EFEC; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053F000; /* 2.0f */
extern const f32 lbl_8053F004; /* 1.0f / 32768.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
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

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EFEC;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

s32 fn_801D0338(UnkActor* self, const Vec3f* pos, s16 angle) {
    s32 closest = -1;
    f32 minDistance = lbl_8053F000;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (canTargetPlayer(self, i)) {
            const Vec3f* target = &self->mPlayerPos[i];
            s32 targetAngle = atan2Angle(target->x - pos->x, target->y - pos->y);
            f32 distance = lbl_8053F004 * fabsf((s16)(angle - targetAngle));

            if (distance < minDistance) {
                minDistance = distance;
                closest = i;
            }
        }
    }

    return closest;
}
