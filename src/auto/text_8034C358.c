// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_8034C358 {
    /* 0x000 */ u8 unk_0x000[0x2A3];
    /* 0x2A3 */ u8 unk_0x2A3; /* set on the chosen actor */
} UnkActor_8034C358;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80542518; /* 1.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

/* bits of a random float in [1, 2) */
static inline u32 UnkStruct_8053AAF8_getRandomFloatBits(UnkStruct_8053AAF8* self) {
    return (UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000;
}

void fn_8034C358(void) {
    s32 ids[30];
    s32 id = -1;
    s32 count = 0;
    u32 randomBits;
    UnkActor_8034C358* actor;

    while (TRUE) {
        s32 nextId = fn_801F78F4(fn_801F856C(), 'NIWA', id);
        id = nextId;
        if (nextId < 0) {
            break;
        }
        if (count < 30) {
            ids[count] = nextId;
            count++;
        }
    }
    randomBits = UnkStruct_8053AAF8_getRandomFloatBits(lbl_8053AAF8);
    actor = fn_801F666C(fn_801F856C(), ids[(s32)(count * (*(f32*)&randomBits - lbl_80542518))]);
    if (actor != NULL) {
        actor->unk_0x2A3 = 1;
    }
}
