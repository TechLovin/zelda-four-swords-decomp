/* Functions from 0x802F6BBC to 0x802F6CF4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkBuffer {
    /* 0x0000 */ u16 unk_0x0000[0x1000];
} UnkBuffer; // size 0x2000

typedef struct UnkTileBuffer {
    /* 0x0000 */ u16 unk_0x0000[256][16];
} UnkTileBuffer; // size 0x2000

typedef struct UnkStruct_802F6BBC {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ UnkBuffer* unk_0x28[4]; /* buffers 0-3 */
    /* 0x38 */ UnkBuffer* unk_0x38[4]; /* buffers 4-7 */
    /* 0x48 */ UnkBuffer* unk_0x48[4]; /* buffers 8 and up (count unknown) */
} UnkStruct_802F6BBC;

static inline UnkBuffer* getBuffer(UnkStruct_802F6BBC* self, s32 index) {
    UnkBuffer* buffer;

    if (index >= 0 && index < 4) {
        buffer = self->unk_0x28[index];
    } else if (index >= 4 && index < 8) {
        buffer = self->unk_0x38[index - 4];
    } else {
        buffer = self->unk_0x48[index - 8];
    }
    return buffer;
}

void fn_802F6BBC(UnkStruct_802F6BBC* self, s32 srcIndex, s32 dstIndex) {
    UnkBuffer* src = getBuffer(self, srcIndex);
    UnkBuffer* dst = getBuffer(self, dstIndex);
    int i;

    for (i = 0; i < 0x1000; i++) {
        dst->unk_0x0000[i] = src->unk_0x0000[i];
    }
}
