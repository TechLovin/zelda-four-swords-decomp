/* Functions from 0x803BACF8 to 0x803BAE68, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSaveBlock_803BACF8 {
    /* 0x00 */ u8 data[0xC0];
    /* 0xC0 */ u64 checksum;
} UnkSaveBlock_803BACF8; // size 0xC8

static inline u64 calcChecksum(const void* data, u32 size) {
    const u8* p = (const u8*)data;
    u32 high;
    u32 low;

    high = low = 0;
    while (size > 0) {
        high += *p;
        low += ~*p;
        p++;
        size--;
    }
    return ((u64)high << 32) | low;
}

static inline BOOL isChecksumValid(const void* data, u32 size, u64 checksum) {
    return calcChecksum(data, size) == checksum;
}

void fn_803BACF8(UnkSaveBlock_803BACF8* blocks, u8 index) {
    UnkSaveBlock_803BACF8* block = &blocks[index];

    block->checksum = calcChecksum(block->data, sizeof(block->data));
}

BOOL fn_803BADAC(UnkSaveBlock_803BACF8* block) {
    u64 checksum = calcChecksum(block->data, sizeof(block->data));

    return checksum == block->checksum;
}

