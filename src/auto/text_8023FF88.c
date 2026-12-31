/* Functions from 0x8023FF88 to 0x8023FFC4, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xC8C];
    /* 0x0C8C */ f32 unk_0xC8C; /* climbs back to 1.0f, see fn_80247F0C */
    /* 0x0C90 */ Vec3f unk_0xC90;
} UnkPlayer;

extern const f32 lbl_80540030; /* 1.0f */

u8 fn_8023FF88(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1200);
}

void fn_8023FF90(UnkPlayer* __restrict player, const Vec3f* __restrict src) {
    player->unk_0xC90.x = src->x;
    player->unk_0xC90.y = src->y;
    player->unk_0xC90.z = src->z;
}

BOOL fn_8023FFAC(UnkPlayer* player) {
    return player->unk_0xC8C < lbl_80540030;
}

