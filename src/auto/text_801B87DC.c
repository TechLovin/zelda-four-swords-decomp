// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; // four-character code
    /* 0x1A4 */ u8 unk_0x1A4[0xA4];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C; // timer?
} UnkActor;

/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(UnkActor* self, u32 id, u32 excludeId, u32* excludeIds);

static inline u8 isState1To3Or5(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 1:
        case 2:
        case 3:
        case 5:
            result = TRUE;
            break;
    }
    return result;
}
