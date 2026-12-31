/* Functions from 0x8027D4F4 to 0x8027D5F0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8027D4F4 {
    /* 0x0000 */ u8 pad_0x0000[0x3DC];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 pad_0x3E0[0x45C - 0x3E0];
    /* 0x045C */ s32 unk_0x45C;
    /* 0x0460 */ u8 pad_0x460[0x117C - 0x460];
    /* 0x117C */ s32 unk_0x117C[8];
    /* 0x119C */ u8 unk_0x119C[4][4];
    /* 0x11AC */ u8 pad_0x11AC[0x11CC - 0x11AC];
    /* 0x11CC */ s32 unk_0x11CC;
    /* 0x11D0 */ s32 unk_0x11D0;
} UnkStruct_8027D4F4;

/* same as fn_8027023C */
static inline void clearEntries(UnkStruct_8027D4F4* self) {
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        self->unk_0x117C[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            self->unk_0x119C[j][i] = 0;
        }
    }
}

/* index of the first entry that isn't positive, 4 when there is none */
static inline int findFreeEntry(UnkStruct_8027D4F4* self) {
    int i;

    for (i = 0; i < 4; i++) {
        if (self->unk_0x117C[4 + i] <= 0) {
            return i;
        }
    }
    return 4;
}

void fn_8027D4F4(UnkStruct_8027D4F4* self) {
    if (findFreeEntry(self) >= 4) {
        clearEntries(self);
    }
    if (self->unk_0x45C == 0 || self->unk_0x45C == 1 || self->unk_0x45C == 2) {
        self->unk_0x11CC = 20;
        self->unk_0x11D0 = self->unk_0x3DC;
    } else {
        self->unk_0x11CC = 0;
    }
}
