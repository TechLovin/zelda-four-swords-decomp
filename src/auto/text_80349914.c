// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80349914 {
    /* 0x000 */ u8 unk_0x000[0x238];
    /* 0x238 */ s32 mDirection;
    /* 0x23C */ u8 unk_0x23C[0x40];
    /* 0x27C */ s32 mPlayer;
} UnkStruct_80349914;

extern const f32 lbl_805424D0;
extern const f32 lbl_805424D4;

s32 fn_8022CAF8(s32 player);
s32 fn_8022E970(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */

void fn_80349914(UnkStruct_80349914* self, Vec3f* outPos) {
    Vec3f* playerPos = fn_8023E724(self->mPlayer);
    s32 count;

    outPos->x = playerPos->x;
    outPos->y = playerPos->y;
    outPos->z = playerPos->z;

    count = fn_8022E970(self->mPlayer);
    switch (fn_8022CAF8(self->mPlayer)) {
        case 0:
            switch (count) {
                case 1:
                    break;
                case 2:
                case 3:
                case 4:
                    outPos->x += lbl_805424D0 * (count - 1);
                    break;
            }
            break;
        case 1:
            switch (count) {
                case 1:
                    break;
                case 2:
                case 3:
                case 4:
                    outPos->y += lbl_805424D0 * (count - 1);
                    break;
            }
            break;
        case 2:
            switch (count) {
                case 1:
                    break;
                case 2:
                    outPos->x += lbl_805424D0;
                    break;
                case 3:
                case 4:
                    outPos->x += lbl_805424D0;
                    outPos->y += lbl_805424D0;
                    break;
            }
            break;
        case 3:
            if (count != 1) {
                switch (self->mDirection) {
                    case 0:
                        outPos->y += lbl_805424D4;
                        break;
                    case 1:
                        outPos->x += lbl_805424D4;
                        break;
                    case 2:
                        outPos->x -= lbl_805424D4;
                        break;
                    case 3:
                        outPos->y -= lbl_805424D4;
                        break;
                }
            }
            break;
        case 5:
            break;
    }
}
