/* Functions from 0x802F6BBC to 0x802F6CF4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802F6BBC {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16* unk_0x28[4]; /* buffers 0-3 */
    /* 0x38 */ u16* unk_0x38[4]; /* buffers 4-7 */
    /* 0x48 */ u16* unk_0x48[4]; /* buffers 8 and up (count unknown) */
} UnkStruct_802F6BBC;

static inline u16* getBuffer(UnkStruct_802F6BBC* self, s32 index) {
    if (index >= 0 && index < 4) {
        return self->unk_0x28[index];
    }
    if (index >= 4 && index < 8) {
        return self->unk_0x38[index - 4];
    }
    return self->unk_0x48[index - 8];
}

static inline void copyBuffer(const u16* src, u16* dst) {
    int i;

    for (i = 0; i < 0x1000; i++) {
        dst[i] = src[i];
    }
}

void fn_802F6BBC(UnkStruct_802F6BBC* self, s32 srcIndex, s32 dstIndex) {
    u16* src = getBuffer(self, srcIndex);
    u16* dst = getBuffer(self, dstIndex);
    int i;
    int j;

    for (i = 0; i < 256; i++) {
        for (j = 0; j < 16; j++) {
            dst[i * 16 + j] = src[i * 16 + j];
        }
    }
}
