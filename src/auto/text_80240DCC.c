// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x3B4];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 pad_0x3B8[0xCE4 - 0x3B8];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 pad_0xCE9[0x1240 - 0xCE9];
    /* 0x1240 */ s32 unk_0x1240;
    /* 0x1244 */ s32 unk_0x1244;
} UnkActor;

void* fn_802D6A9C(void);
u8 fn_802D7804(void* scene, s32 id, s32 arg2);

static inline u8 isState(UnkActor* self, s32 state) {
    u8 result = FALSE;
    if (self->unk_0x1240 == state || self->unk_0x1244 == state) {
        result = TRUE;
    }
    return result;
}

static inline u8 hasId(UnkActor* self) {
    return self->unk_0xCE8 != 0 && self->unk_0x3B4 != 8;
}

static inline u8 isIdUnset(UnkActor* self) {
    return hasId(self) && !fn_802D7804(fn_802D6A9C(), self->unk_0x3B4, 1);
}

static inline u8 isIdSetOrNone(s32 id) {
    return id == 8 || fn_802D7804(fn_802D6A9C(), id, 1);
}

static inline u8 isReady(UnkActor* self) {
    return isIdUnset(self) && isIdSetOrNone(self->unk_0xCE4);
}
