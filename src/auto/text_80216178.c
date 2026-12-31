// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim_8021BFA8 {
    /* 0x0 */ s32 mFrame;
    /* 0x4 */ s32 mIndex; // index in the frame table
    /* 0x8 */ s32 mTimer;
} UnkAnim_8021BFA8; // size 0xC

typedef struct UnkStatus {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u8 unk_0x8;
    /* 0x9 */ u8 unk_0x9;
} UnkStatus; // size 0xC

typedef struct UnkStruct_80216238 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08;
    /* 0x09 */ u8 unk_0x09;
    /* 0x0A */ u8 unk_0x0A;
    /* 0x0C */ UnkAnim_8021BFA8 unk_0x0C;
    /* 0x18 */ UnkStatus mStatus;
} UnkStruct_80216238; // size 0x24

typedef struct UnkStruct_802160F4 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ UnkStruct_80216238 mEntries[4];
    /* 0x94 */ UnkAnim_8021BFA8 unk_0x94;
    /* 0xA0 */ u8 unk_0xA0;
} UnkStruct_802160F4;

extern void* lbl_8053AAF8;

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
s32 fn_80138A30(void* arg0);
UnkStruct_80216238* fn_80216238(UnkStruct_80216238* self);
void fn_8021C00C(UnkAnim_8021BFA8* self);
void fn_8021C078(UnkAnim_8021BFA8* self);
void fn_801ED7F0(UnkStatus* status);

static inline void resetEntry(UnkStruct_80216238* self, s32 index) {
    self->unk_0x00 = index;
    self->unk_0x04 = -1;
    self->unk_0x08 = 0;
    self->unk_0x09 = 0;
    self->unk_0x0A = 0;
    fn_8021C00C(&self->unk_0x0C);
    fn_801ED7F0(&self->mStatus);
}

// Inlined copy of fn_802160F4
static inline void reset(UnkStruct_802160F4* self) {
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        resetEntry(&self->mEntries[i], i);
    }
    fn_8021C078(&self->unk_0x94);
    self->unk_0xA0 = 0;
}

#pragma use_lmw_stmw on
UnkStruct_802160F4* fn_80216178(UnkStruct_802160F4* self) {
    self->mCount = fn_80138A30(lbl_8053AAF8);
    fn_80066FFC(self->mEntries, fn_80216238, NULL, sizeof(UnkStruct_80216238), 4);
    fn_8021C078(&self->unk_0x94);
    reset(self);
    return self;
}
#pragma use_lmw_stmw reset
