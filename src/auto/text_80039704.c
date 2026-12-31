/* Functions from 0x80039704 to 0x80039B24, found by decomp-toolkit. */
#include "common.h"

#define TRACK_PORT_MAX 16

typedef struct PointerTable {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ void** mEntries;
    /* 0x8 */ u32 mCount;
} PointerTable;

/* JSystem's JASTrackPort */
typedef struct JASTrackPort {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 unk_0x02;
    /* 0x04 */ u16 mValues[TRACK_PORT_MAX];
} JASTrackPort; /* size: 0x24 */

void* fn_80039940(PointerTable* table, u32 index) {
    if (index >= table->mCount) {
        return NULL;
    }
    return table->mEntries[index];
}

void fn_80039964(JASTrackPort* port) {
    u32 i;

    for (i = 0; i < TRACK_PORT_MAX; i++) {
        port->mValues[i] = 0;
    }
    port->unk_0x00 = 0;
    port->unk_0x02 = 0;
}

u16 fn_800399B4(JASTrackPort* port, u32 index) {
    port->unk_0x00 &= ~(1 << index);
    return port->mValues[index];
}

u16 fn_800399D8(JASTrackPort* port, u32 index) {
    port->unk_0x02 &= ~(1 << index);
    return port->mValues[index];
}

