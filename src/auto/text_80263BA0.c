// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer_80263BA0 {
    /* 0x000 */ u8 unk_0x000[0x458];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459;
    /* 0x45A */ u8 unk_0x45A[0xD64 - 0x45A];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0xD68 */ s32 unk_0xD68; /* actor id, -1 = none */
    /* 0xD6C */ u32 unk_0xD6C;
    /* 0xD70 */ s32 unk_0xD70; /* 0-3 when valid */
} UnkPlayer_80263BA0;

typedef struct UnkActor_80263BA0 {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
} UnkActor_80263BA0;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_8024F0E8(UnkPlayer_80263BA0* player, s32 arg1);
void fn_8027221C(void* arg0, s32 arg1);

static inline u8 isUnkD64Set(UnkPlayer_80263BA0* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 isHoldingPlayer(UnkPlayer_80263BA0* player) {
    if (isUnkD64Set(player) == TRUE && player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}

void fn_80263BA0(UnkPlayer_80263BA0* player) {
    player->unk_0x458 = 0;
    player->unk_0x459 = 0;
    if (isHoldingPlayer(player)) {
        fn_8027221C(player, 4);
    } else {
        UnkActor_80263BA0* actor = fn_801F666C(fn_801F856C(), player->unk_0xD68);

        if (actor != NULL) {
            fn_8027221C(player, actor->unk_0x118);
        } else {
            fn_8027221C(player, 0);
        }
    }
    fn_8024F0E8(player, 0x1000E);
}
