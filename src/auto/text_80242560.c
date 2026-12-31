// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80242560 {
    u8 pad_0x0[0x3B0];
    s32 unk_0x3B0; /* state */
    u8 pad_0x3B4[0xD68 - 0x3B4];
    s32 mActorId;   /* 0xD68 */
    u32 mActorName; /* 0xD6C */
} UnkStruct_80242560;

typedef struct UnkKey_80242560 UnkKey_80242560;

u8 fn_8025F500(UnkStruct_80242560* player);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
void fn_802C1674(UnkKey_80242560* key);
void fn_802C1778(UnkKey_80242560* key);

static inline UnkKey_80242560* getKey(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

void fn_80242560(UnkStruct_80242560* self) {
    s32 id;

    if (fn_8025F500(self) && self->mActorName == 'KEY0') {
        UnkKey_80242560* key = getKey(self->mActorId);
        if (key != NULL) {
            fn_802C1778(key);
        }
    }

    id = -1;
    while (TRUE) {
        void* obj;
        UnkKey_80242560* key;

        id = fn_801F78F4(fn_801F856C(), 'KEY0', id);
        if (id < 0) {
            break;
        }
        obj = fn_801F666C(fn_801F856C(), id);
        key = obj;
        if (key != NULL) {
            fn_802C1674(key);
            fn_802C1778(key);
        }
    }
    self->unk_0x3B0 = 3;
}
