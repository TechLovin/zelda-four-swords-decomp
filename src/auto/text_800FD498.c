/* Functions from 0x800FD498 to 0x800FD894, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkEntry_800FD498 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mType;
    /* 0x08 */ u8 unk_0x08[0x88];
    /* 0x90 */ u32 mFlags;
} UnkEntry_800FD498;

typedef struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x03 */ u8 unk_0x03;
    /* 0x04 */ UnkEntry_800FD498* mEntries[1];
} UnkStruct_800FD498;

typedef struct UnkPos_800FD4A0 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkPos_800FD4A0;

extern const f32 lbl_8053C0B0;

static inline s32 getEntryType(UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->unk_0x03]->mType;
    }
    return self->mEntries[idx]->mType;
}

void fn_800FD498(void) {

}

void fn_800FD49C(void) {

}

void fn_800FD4A0(UnkPos_800FD4A0* self) {
    self->unk_0x0C += lbl_8053C0B0;
    self->unk_0x10 += lbl_8053C0B0;
}

BOOL fn_800FD4C0(UnkStruct_800FD498* self, u8 idx0, u8 idx1) {
    u8 found0 = FALSE;
    u8 found1 = FALSE;
    u32 flags;

    flags = self->mEntries[idx0]->mFlags;
    if (flags & 0x8) {
        found0 = TRUE;
    } else if (flags & 0x10) {
        found1 = TRUE;
    }

    flags = self->mEntries[idx1]->mFlags;
    if (flags & 0x8) {
        found0 = TRUE;
    } else if (flags & 0x10) {
        found1 = TRUE;
    }

    if (found0 == TRUE && found1 == TRUE) {
        return TRUE;
    }
    return FALSE;
}

u32 fn_800FD548(UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        idx = self->unk_0x03;
    }
    if (self->unk_0x01 != 0) {
        return (self->mEntries[idx]->mFlags >> 3) & 1;
    }
    return (self->mEntries[idx]->mFlags >> 4) & 1;
}

BOOL fn_800FD594(UnkStruct_800FD498* self, u8 idx) {
    u32 flag;

    if (idx == 0xFF) {
        flag = self->mEntries[self->unk_0x03]->mFlags & 0x4;
    } else {
        flag = self->mEntries[idx]->mFlags & 0x4;
    }
    if (flag != 0) {
        return FALSE;
    }
    return TRUE;
}

void fn_800FD818(UnkStruct_800FD498* self, s8 delta) {
    u8 count = self->unk_0x02;
    s16 idx = self->unk_0x03;
    u32 mode = self->mEntries[count - 1]->mFlags & 0x3;

    idx += delta;
    if (idx < 0) {
        if (mode == 1) {
            self->unk_0x03 = count + idx;
        } else {
            self->unk_0x03 = 0;
        }
    } else if (idx >= count) {
        idx -= count;
        if (mode == 1) {
            self->unk_0x03 = idx;
        } else {
            self->unk_0x03 = count - 1;
        }
    } else {
        self->unk_0x03 = idx;
    }
}

