// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ s32 unk_0x18; // never below 0
    /* 0x1C */ u8 unk_0x1C[0xAC];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkActor_801E2180 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_801E2180;

typedef struct UnkMember_801E2180 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801E2180;

typedef struct UnkClass_801E2180 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x3C];
    /* 0x270 */ UnkMember_801E2180 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x24];
    /* 0x2BC */ s32 mActorId;
    /* 0x2C0 */ s32 unk_0x2C0; // amount still to be added to the save data
} UnkClass_801E2180;

extern UnkStruct_8050EC80 lbl_8050EC80; /* the save data */
extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* base class vtable */
extern u8 lbl_804A51E4[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline void addToSaveData(s32 amount) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x18 += amount;
    if (lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x18 < 0) {
        lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x18 = 0;
    }
}

