/* Functions from 0x802049E0 to 0x80204A20, found by decomp-toolkit. */
#include "common.h"

typedef struct SlotActor {
    /* 0x000 */ u8 unk_0x0[0x34A];
    /* 0x34A */ u8 unk_0x34A;
} SlotActor;

typedef struct SlotPair {
    /* 0x0 */ SlotActor* unk_0x0;
    /* 0x4 */ SlotActor* unk_0x4;
} SlotPair;

typedef struct SlotTable {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ SlotPair unk_0x4[1]; /* indexed by SlotActor::unk_0x34A, real count unknown */
} SlotTable;
