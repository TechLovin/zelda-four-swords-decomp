/* Functions from 0x80215D38 to 0x80215DB8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802162B8 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2; /* frame countdown, starts at 30 */
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_802162B8; // size 0x8

typedef struct UnkStruct_80215E18 {
    /* 0x00 */ void* unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ UnkStruct_802162B8 unk_0x8;
    /* 0x10 */ u8 unk_0x10[0x14];
} UnkStruct_80215E18; // size 0x24

typedef struct UnkStruct_80215DB8 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ UnkStruct_80215E18 mEntries[1]; /* real capacity unknown */
} UnkStruct_80215DB8;

/* started and its countdown has run out */
static inline u8 isFinished(UnkStruct_802162B8* self) {
    u8 finished = FALSE;

    if (self->unk_0x0 != 0 && self->unk_0x2 == 0) {
        finished = TRUE;
    }
    return finished;
}

static inline void start(UnkStruct_802162B8* self) {
    if (self->unk_0x0 == 0 && self->unk_0x1 == 0) {
        self->unk_0x1 = 1;
    }
}

u8 fn_80215D38(UnkStruct_80215DB8* self) {
    s32 i;
    u8 result = TRUE;

    for (i = 0; i < self->mCount; i++) {
        if (!isFinished(&self->mEntries[i].unk_0x8)) {
            result = FALSE;
            break;
        }
    }
    return result;
}

void fn_80215D8C(UnkStruct_80215DB8* self, s32 index) {
    start(&self->mEntries[index].unk_0x8);
}

