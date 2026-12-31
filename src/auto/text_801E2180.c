// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 unk_0x18; // never below 0
    /* 0x10 */ u8 unk_0x10[0xB0];
    /* 0xC0 */ u32 mChecksum;
    /* 0xC4 */ u32 mInverseChecksum;
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ UnkEntry_8050EC80 mEntries[3];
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

static inline void addToCurrentEntry(UnkStruct_8050EC80* self, s32 amount) {
    self->mEntries[self->mIndex].unk_0x18 += amount;
    if (self->mEntries[self->mIndex].unk_0x18 < 0) {
        self->mEntries[self->mIndex].unk_0x18 = 0;
    }
}

static inline UnkEntry_8050EC80* getCurrentEntry(void) {
    return &lbl_8050EC80.mEntries[lbl_8050EC80.mIndex];
}

static inline s32 getValue(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x18;
}

static inline void setValue(s32 value) {
    getCurrentEntry()->unk_0x18 = value;
}

static inline void addValue(s32 amount) {
    getCurrentEntry()->unk_0x18 += amount;
    if (getValue() < 0) {
        setValue(0);
    }
}

static inline void addToSaveData(s32 amount) {
    getCurrentEntry()->unk_0x18 += amount;
    if (getCurrentEntry()->unk_0x18 < 0) {
        getCurrentEntry()->unk_0x18 = 0;
    }
}

UnkClass_801E2180* fn_801E2180(UnkClass_801E2180* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A51E4;
        if (self->mActorId >= 0) {
            UnkActor_801E2180* actor;

            if (self->unk_0x2C0 > 0) {
                if (!(self->mFlags & 0x80000)) {
                    addToCurrentEntry(&lbl_8050EC80, self->unk_0x2C0);
                }
                self->unk_0x2C0 = 0;
            }
            actor = fn_801F666C(fn_801F856C(), self->mActorId);
            if (actor != NULL) {
                actor->unk_0x11C = 0;
            }
            self->mActorId = -1;
        }
        if (self != NULL) {
            self->vtable = lbl_804A4808;
            if (&self->unk_0x270 != NULL && &self->unk_0x270.vtable != NULL) {
                self->unk_0x270.vtable = lbl_8049CC34;
            }
            dtor_801F593C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
