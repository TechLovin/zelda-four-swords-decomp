/* Functions from 0x803006E8 to 0x803007A0, found by decomp-toolkit. */
#include "common.h"

#pragma push
#pragma optimization_level 1
u8 fn_803006E8(u32 data) {
    u32 crc = 0;
    u32 mask;
    u32 i;

    for (mask = 0x80; mask != 0; mask >>= 1) {
        crc <<= 1;
        if (data & mask) {
            if (crc & 0x100) {
                crc ^= 0xCC;
            } else {
                crc += 1;
            }
        } else if (crc & 0x100) {
            crc ^= 0xCD;
        }
    }
    data >>= 8;
    for (mask = 0x80; mask != 0; mask >>= 1) {
        crc <<= 1;
        if (data & mask) {
            if (crc & 0x100) {
                crc ^= 0xCC;
            } else {
                crc += 1;
            }
        } else if (crc & 0x100) {
            crc ^= 0xCD;
        }
    }
    i = 0;
    do {
        crc <<= 1;
        if (crc & 0x100) {
            crc ^= 0xCD;
        }
        i++;
    } while (i < 8);
    return crc;
}
#pragma pop
