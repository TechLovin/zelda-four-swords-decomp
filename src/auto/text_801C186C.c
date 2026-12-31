// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on

typedef struct UnkStruct_801C186C {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ f32 pos[3];
    /* 0x018 */ u8 pad_0x018[0x290];
    /* 0x2A8 */ u8 mMin;
    /* 0x2A9 */ u8 mMax;
} UnkStruct_801C186C;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */

/* random integer in [min, max] */
static inline s32 getRandomInRange(s32 min, s32 max) {
    s32 range = max - min;
    return min + fn_801CD664(range + 1);
}

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
u32 fn_801C5660(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 arg2, f32* pos, s32 params, s32 arg5, s32 arg6);
void fn_801C26D8(void* arg0);
void fn_801C186C(UnkStruct_801C186C* self) {
    s32 max = self->mMax;
    s32 min = self->mMin;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 value = min + fn_801CD664(max - min + 1);
        s32 params = fn_801C5660(8, 0, value, 0, 0);
        s32 id = fn_801F9484(fn_801F856C(), 'SLK2', self->unk_0x004, self->pos, params, -1, -1);

        if (id >= 0) {
            void* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != NULL) {
                fn_801C26D8(actor);
            }
        }
    }
}
