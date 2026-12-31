// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SlotActor {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x34A - 0x11D];
    /* 0x34A */ s8 unk_0x34A;
} SlotActor;

typedef struct SlotPair {
    /* 0x0 */ SlotActor* unk_0x0;
    /* 0x4 */ SlotActor* unk_0x4;
} SlotPair;

typedef struct SlotTable {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ SlotPair unk_0x4[1]; /* indexed by SlotActor::unk_0x34A, real count unknown */
} SlotTable;

u8 fn_80204D44(SlotActor* actor);

/* Puts the actor in the first free slot of its pair; fn_802049E0 takes it out again. */
void fn_80204A20(SlotTable* table, SlotActor* actor) {
    SlotPair* pair = &table->unk_0x4[(u8)actor->unk_0x34A];

    if (pair->unk_0x0 == NULL) {
        pair->unk_0x0 = actor;
        if (pair->unk_0x4 != NULL && fn_80204D44(pair->unk_0x4)) {
            actor->unk_0x11C = 0;
        }
    } else if (pair->unk_0x4 == NULL) {
        pair->unk_0x4 = actor;
        if (pair->unk_0x0 != NULL && fn_80204D44(pair->unk_0x0)) {
            actor->unk_0x11C = 0;
        }
    }
}
