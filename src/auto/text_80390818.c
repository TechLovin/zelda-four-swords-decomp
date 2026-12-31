/* Functions from 0x80390818 to 0x803908D0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSubStruct_80390818 {
    /* 0x000 */ u8 pad_0x000[0x174];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ u8 pad_0x178[0x3B2 - 0x178];
    /* 0x3B2 */ u8 unk_0x3B2[1]; /* size unknown */
} UnkSubStruct_80390818;

typedef struct UnkStruct_80390818 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ u8 mState;
    /* 0x25 */ u8 pad_0x25[0x48 - 0x25];
    /* 0x48 */ UnkSubStruct_80390818* unk_0x48; /* used in states 6-8 */
    /* 0x4C */ UnkSubStruct_80390818* unk_0x4C; /* used in states 1-5 */
} UnkStruct_80390818;

s32 fn_80390818(UnkStruct_80390818* self) {
    s32 result = 0;

    switch (self->mState) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            result = 2;
            break;
        case 6:
        case 7:
        case 8:
            result = 1;
            break;
    }
    return result;
}

s32 fn_80390850(UnkStruct_80390818* self) {
    s32 result = -1;

    switch (self->mState) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            result = self->unk_0x4C->unk_0x174;
            break;
        case 6:
        case 7:
        case 8:
            result = self->unk_0x48->unk_0x174;
            break;
    }
    return result;
}

u8 fn_80390894(UnkStruct_80390818* self, s32 index) {
    if (self->mState == 5) {
        return self->unk_0x4C->unk_0x3B2[index];
    }
    if (self->mState == 8) {
        return self->unk_0x48->unk_0x3B2[index];
    }
    return 0;
}

