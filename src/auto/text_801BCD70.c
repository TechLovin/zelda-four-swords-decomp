/* Functions from 0x801BCD70 to 0x801BCEE4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkDirState {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 dirs[3];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 index;
    /* 0x20 */ s32 dir;
    /* 0x24 */ s32 unk_0x24;
} UnkDirState;

void fn_801BCD70(UnkDirState* state, u32 params) {
    state->type = (params >> 5) & 7;

    switch (state->type) {
        case 0:
            state->dirs[0] = 3;
            state->dirs[1] = 0;
            state->dirs[2] = 2;
            break;
        case 1:
            state->dirs[0] = 3;
            state->dirs[1] = 1;
            state->dirs[2] = 2;
            break;
        case 2:
            state->dirs[0] = 1;
            state->dirs[1] = 3;
            state->dirs[2] = 0;
            break;
        case 3:
            state->dirs[0] = 1;
            state->dirs[1] = 2;
            state->dirs[2] = 0;
            break;
        case 4:
            state->dirs[0] = 2;
            state->dirs[1] = 0;
            state->dirs[2] = 3;
            break;
        case 5:
            state->dirs[0] = 2;
            state->dirs[1] = 1;
            state->dirs[2] = 3;
            break;
        case 6:
            state->dirs[0] = 0;
            state->dirs[1] = 3;
            state->dirs[2] = 1;
            break;
        case 7:
            state->dirs[0] = 0;
            state->dirs[1] = 2;
            state->dirs[2] = 1;
            break;
    }

    switch (state->type) {
        case 0:
        case 1:
        case 4:
        case 5:
            state->unk_0x14 = 480;
            break;
        default:
            state->unk_0x14 = 240;
            break;
    }

    state->unk_0x10 = state->unk_0x18 = 40;
    state->index = 0;
    state->dir = state->dirs[state->index];
    state->unk_0x24 = 0;
}
