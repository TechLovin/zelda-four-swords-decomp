// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80248FF0 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_80248FF0;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 index;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x32C - 0x14];
    /* 0x032C */ Vec3f unk_0x32C;
    /* 0x0338 */ u8 unk_0x338[0x3C4 - 0x338];
    /* 0x03C4 */ u16 unk_0x3C4; /* animation */
    /* 0x03C6 */ u8 unk_0x3C6[0x3DC - 0x3C6];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x434 - 0x3E0];
    /* 0x0434 */ u8 unk_0x434;
    /* 0x0435 */ u8 unk_0x435[0x450 - 0x435];
    /* 0x0450 */ u16 unk_0x450; /* requested animation */
    /* 0x0452 */ u16 unk_0x452;
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455;
    /* 0x0456 */ u8 unk_0x456[0xCA2 - 0x456];
    /* 0x0CA2 */ u8 unk_0xCA2;
    /* 0x0CA3 */ u8 unk_0xCA3[0xCAE - 0xCA3];
    /* 0x0CAE */ u8 unk_0xCAE;
    /* 0x0CAF */ u8 unk_0xCAF;
    /* 0x0CB0 */ u8 unk_0xCB0[0xCE8 - 0xCB0];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xCFE - 0xCE9];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0xD64[0x11F0 - 0xD64];
    /* 0x11F0 */ s32 unk_0x11F0;
    /* 0x11F4 */ u8 unk_0x11F4[0x1216 - 0x11F4];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x121F - 0x1217];
    /* 0x121F */ u8 unk_0x121F;
    /* 0x1220 */ u8 unk_0x1220[0x1230 - 0x1220];
    /* 0x1230 */ s32 unk_0x1230; /* actor id, -1 if none */
    /* 0x1234 */ u8 unk_0x1234[0x1240 - 0x1234];
    /* 0x1240 */ s32 unk_0x1240; /* current state */
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
} UnkPlayer;

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_80241E64(UnkPlayer* player);
bool fn_80251BFC(UnkPlayer* player, s32 state);
bool fn_8025F448(UnkPlayer* player);
bool fn_8025F684(UnkPlayer* player);
bool fn_80270A8C(UnkPlayer* player);

u8 fn_8024DCD0(UnkPlayer* player);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline bool canStart(UnkPlayer* player) {
    if (player->unk_0x454) {
        return false;
    }
    if (player->unk_0xCE8 == 1) {
        return false;
    }
    if (player->unk_0x1216 == 1) {
        return false;
    }
    return true;
}

/* same test as fn_80241200 */
static inline bool isState_80241200(UnkPlayer* player) {
    return player->unk_0x1240 == 1 || (player->unk_0x3C4 >= 0x1BF && player->unk_0x3C4 < 0x1C6);
}

static inline bool isState4A(UnkPlayer* player) {
    return player->unk_0x1240 == 0x4A || player->unk_0x1240 == 0x4B;
}

/* same as the state reset in fn_8024AFF8 */
static inline bool resetState(UnkPlayer* player) {
    if (!fn_80251BFC(player, 0)) {
        return false;
    }
    if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << player->index)) && player->unk_0xD60 < 0) {
        player->unk_0x1244 = 1;
    } else if (player->unk_0x434 != 0) {
        if (player->unk_0x1240 == 2) {
            return false;
        }
        player->unk_0x1244 = 2;
    } else {
        player->unk_0x1244 = 0;
    }
    player->unk_0x124C = 1;
    if (player->unk_0xD60 < 0 && player->unk_0xCFE == 1 && player->unk_0x1244 != 0) {
        player->unk_0xCFE = 0;
    }
    return true;
}

/* same as fn_80248FF0 */
static inline void releaseActor(UnkPlayer* player) {
    UnkActor_80248FF0* actor = (UnkActor_80248FF0*)fn_801F666C(fn_801F856C(), player->unk_0x1230);
    if (actor != NULL) {
        actor->unk_0x11C = 0;
        player->unk_0x1230 = -1;
    } else if (player->unk_0x121F == 1) {
        player->unk_0x121F = 0;
        if (player->unk_0x11F0 < 5) {
            player->unk_0x11F0 = 5;
        }
    }
}
