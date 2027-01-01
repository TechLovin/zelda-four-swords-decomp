// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkScene;

typedef struct UnkActor_8035680C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mMoveType;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 mTimer; // frames until the next look at the player
    /* 0x248 */ s32 mDirection;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 mType;
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x268 - 0x260];
    /* 0x268 */ u8 unk_0x268;
} UnkActor_8035680C;

extern const f32 lbl_80534C00[]; /* atan table */
extern const f32 lbl_805427E8;   /* 100.0f */
extern const f32 lbl_805427EC;   /* 32768 / pi */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
/* direction and distance to the nearest player, or to one player (number + 1) */
void fn_801EE558(UnkActor_8035680C* self, Vec3f* direction, f32* distance, s32 player);
UnkScene* fn_802D6A9C(void);

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return (s32)(radians * lbl_805427EC);
}
