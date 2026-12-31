/* Functions from 0x801F6644 to 0x801F6718, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x114];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x7B];
    /* 0x198 */ s32 unk_0x198; /* id */
} UnkObject;

typedef struct UnkObjectManager {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkObject* mObjects[0x400];
    /* 0x1008 */ s32 mCount;
    /* 0x100C */ s32 unk_0x100C[0x400];
    /* 0x200C */ s32 unk_0x200C;
    /* 0x2010 */ u8 unk_0x2010[0x4];
    /* 0x2014 */ s32 unk_0x2014; /* index of the object to check first */
} UnkObjectManager;

s32 fn_801F6644(UnkObjectManager* self, s32 index) {
    if (self->mObjects[index]->unk_0x4 == 0) {
        return self->unk_0x100C[index];
    }
    return self->unk_0x200C;
}
