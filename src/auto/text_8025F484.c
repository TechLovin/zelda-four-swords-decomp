// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTarget_8025F484 {
    /* 0x000 */ u8 unk_0x000[0x1A4];
    /* 0x1A4 */ s32 unk_0x1A4;
} UnkTarget_8025F484;

typedef struct UnkPlayer_8025F484 {
    /* 0x000 */ u8 unk_0x000[0xD64];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0xD68 */ s32 unk_0xD68; /* actor id */
} UnkPlayer_8025F484;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline u8 isUnk0xD64Set(UnkPlayer_8025F484* player) {
    return player->unk_0xD64 == 1;
}

s32 fn_8025F484(UnkPlayer_8025F484* player) {
    if (isUnk0xD64Set(player) == 1) {
        s32 id = player->unk_0xD68;
        if (id >= 0) {
            UnkTarget_8025F484* target = fn_801F666C(fn_801F856C(), id);
            if (target != NULL && target->unk_0x1A4 > 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#pragma cplusplus reset
