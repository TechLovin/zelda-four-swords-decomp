/* Functions from 0x803BACF8 to 0x803BAE68, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSaveBlock_803BACF8 {
    /* 0x00 */ u8 data[0xC0];
    /* 0xC0 */ u64 checksum;
} UnkSaveBlock_803BACF8; // size 0xC8

static inline u64 calcChecksum(const void* data, u32 size) {
    const u8* p = (const u8*)data;
    u32 high = 0;
    u32 low = 0;
    u32 i;

    for (i = 0; i < size; i++) {
        high += *p;
        low += ~*p;
        p++;
    }
    return ((u64)high << 32) | low;
}
