// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8028DDD8 {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ s32 unk_0x90; /* the low 4 bits select the axis */
} UnkStruct_8028DDD8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
s32 fn_8022E970(s32 index);
s32 fn_8022F340(s32 index);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */

void fn_8028DDD8(UnkStruct_8028DDD8* self, s32* order) {
    f32 positions[4];
    s32 i;
    s32 j;
    s32 count;
    s32 leader;

    for (i = 0; i < 4; i++) {
        s32 direction = self->unk_0x90 & 0xF;
        if (direction == 6 || direction == 7) {
            positions[i] = fn_8023E724(i)->y;
        } else {
            positions[i] = fn_8023E724(i)->x;
        }
    }

    switch (fn_80138A30(lbl_8053AAF8)) {
        case 2:
            count = 1;
            if (positions[0] <= positions[1]) {
                order[0] = 0;
                if (fn_8022E970(0) > 1) {
                    for (i = 0; i < 4; i++) {
                        if (fn_8022F514(i) && fn_8022F340(i) == 0) {
                            order[count++] = i;
                        }
                    }
                }
                order[count++] = 1;
                if (fn_8022E970(1) > 1) {
                    for (i = 0; i < 4; i++) {
                        if (fn_8022F514(i) && fn_8022F340(i) == 1) {
                            order[count++] = i;
                        }
                    }
                }
            } else {
                order[0] = 1;
                if (fn_8022E970(1) > 1) {
                    for (i = 0; i < 4; i++) {
                        if (fn_8022F514(i) && fn_8022F340(i) == 1) {
                            order[count++] = i;
                        }
                    }
                }
                order[count++] = 0;
                if (fn_8022E970(0) > 1) {
                    for (i = 0; i < 4; i++) {
                        if (fn_8022F514(i) && fn_8022F340(i) == 0) {
                            order[count++] = i;
                        }
                    }
                }
            }
            break;
        case 3:
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
            order[3] = 3;
            for (i = 0; i < 2; i++) {
                if (positions[order[i]] > positions[order[i + 1]]) {
                    s32 temp = order[i];
                    order[i] = order[i + 1];
                    order[i + 1] = temp;
                    i = -1;
                }
            }
            leader = fn_8022F3DC(3);
            for (i = 0; i < 3; i++) {
                if (leader == order[i]) {
                    if (i == 2) {
                        order[3] = 3;
                    } else {
                        for (j = 3; j > i + 1; j--) {
                            order[j] = order[j - 1];
                        }
                        order[i + 1] = 3;
                    }
                }
            }
            break;
        case 4:
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
            order[3] = 3;
            for (i = 0; i < 3; i++) {
                if (positions[order[i]] > positions[order[i + 1]]) {
                    s32 temp = order[i];
                    order[i] = order[i + 1];
                    order[i + 1] = temp;
                    i = -1;
                }
            }
            break;
        case 1:
        default:
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
            order[3] = 3;
            break;
    }
}
