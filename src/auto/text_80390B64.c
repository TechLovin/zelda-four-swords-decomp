/* Functions from 0x80390B64 to 0x80390E68, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSubStruct2_80390B64 {
    /* 0x000 */ u8 pad_0x000[0x2D0];
    /* 0x2D0 */ s32 unk_0x2D0;
} UnkSubStruct2_80390B64;

typedef struct UnkSubStruct_80390B64 {
    /* 0x000 */ u8 pad_0x000[0x14];
    /* 0x014 */ UnkSubStruct2_80390B64* unk_0x14;
    /* 0x018 */ u8 pad_0x018[0x148 - 0x18];
    /* 0x148 */ s32 unk_0x148;
    /* 0x14C */ u8 pad_0x14C[0x150 - 0x14C];
    /* 0x150 */ u32 unk_0x150;
    /* 0x154 */ u8 pad_0x154[0x19E - 0x154];
    /* 0x19E */ u8 unk_0x19E;
    /* 0x19F */ u8 unk_0x19F;
    /* 0x1A0 */ u8 pad_0x1A0[0x3AF - 0x1A0];
    /* 0x3AF */ u8 unk_0x3AF;
} UnkSubStruct_80390B64;

typedef struct UnkStruct_80390B64 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ u8* unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u8 pad_0x18[0x20 - 0x18];
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ u8 mState;
    /* 0x25 */ u8 pad_0x25;
    /* 0x26 */ u16 unk_0x26;
    /* 0x28 */ u16 unk_0x28;
    /* 0x2A */ u8 pad_0x2A[0x40 - 0x2A];
    /* 0x40 */ u8 unk_0x40;
    /* 0x41 */ u8 unk_0x41;
    /* 0x42 */ u8 pad_0x42;
    /* 0x43 */ u8 unk_0x43;
    /* 0x44 */ u8 pad_0x44[0x48 - 0x44];
    /* 0x48 */ UnkSubStruct_80390B64* unk_0x48; /* used in state 8 */
    /* 0x4C */ UnkSubStruct_80390B64* unk_0x4C; /* used in states 3-5 */
} UnkStruct_80390B64;

/* reads a big-endian u16 from unaligned data */
static inline u16 readU16(const u8* data) {
    u8 low = data[1];
    u8 high = data[0];
    return (high << 8) | low;
}

void fn_80390B64(UnkStruct_80390B64* self) {
    if (self->mState == 5) {
        UnkSubStruct_80390B64* sub = self->unk_0x4C;
        sub->unk_0x19E = 0xFF;
        sub->unk_0x19F = 1;
    } else if (self->mState == 8) {
        UnkSubStruct_80390B64* sub = self->unk_0x48;
        sub->unk_0x19E = 0xFF;
        sub->unk_0x19F = 1;
    }
}

u8 fn_80390BA8(UnkStruct_80390B64* self) {
    if (self->mState == 5) {
        return self->unk_0x4C->unk_0x19E;
    }
    if (self->mState == 8) {
        return self->unk_0x48->unk_0x19E;
    }
    return 0xFF;
}

u32 fn_80390BDC(UnkStruct_80390B64* self) {
    UnkSubStruct_80390B64* sub;

    if (self->mState == 5) {
        sub = self->unk_0x4C;
        if (sub->unk_0x150 != 0) {
            sub->unk_0x150--;
        }
        return sub->unk_0x150;
    }
    if (self->mState == 8) {
        sub = self->unk_0x48;
        if (sub->unk_0x150 != 0) {
            sub->unk_0x150--;
        }
        return sub->unk_0x150;
    }
    return 0;
}

s32 fn_80390C38(UnkStruct_80390B64* self) {
    if (self->mState == 5) {
        return self->unk_0x4C->unk_0x148;
    }
    if (self->mState == 8) {
        return self->unk_0x48->unk_0x148;
    }
    return -1;
}

u16 fn_80390C6C(UnkStruct_80390B64* self) {
    if (self->mState == 3) {
        switch (self->unk_0x41) {
            case 0:
                self->unk_0x26 = makeU16(self->unk_0x0C[0], self->unk_0x0C[1]);
                self->unk_0x41 = 1;
                self->unk_0x10 = 2;
                self->unk_0x14 = 0;
                self->unk_0x43++;
                self->unk_0x0C++;
                self->unk_0x0C++;
                break;
            case 1:
                if (self->unk_0x28 & 1) {
                    self->unk_0x26 = 0xFFFC;
                    self->unk_0x41 = 2;
                    self->unk_0x43++;
                    break;
                }
                self->unk_0x41 = 2;
                /* fallthrough */
            case 2:
                self->unk_0x26 = makeU16(self->unk_0x0C[0], self->unk_0x0C[1]);
                if (self->unk_0x26 == 0xFFF0) {
                    self->unk_0x10 += 2;
                    self->unk_0x14++;
                    self->unk_0x0C++;
                    self->unk_0x0C++;
                } else if (self->unk_0x26 == 0xFFFE) {
                    self->unk_0x41 = 3;
                    self->unk_0x40 = self->unk_0x4C->unk_0x3AF;
                } else {
                    self->unk_0x10 += 2;
                    self->unk_0x0C++;
                    self->unk_0x0C++;
                }
                if (self->unk_0x10 >= self->unk_0x4C->unk_0x14->unk_0x2D0) {
                    self->unk_0x41 = 3;
                    self->unk_0x40 = self->unk_0x4C->unk_0x3AF;
                }
                self->unk_0x43++;
                break;
            case 3:
                self->mState = 4;
                self->unk_0x26 = 0xFFFE;
                self->unk_0x41 = 0;
                self->unk_0x43++;
                break;
        }
    } else {
        self->unk_0x26 = 0;
    }
    return self->unk_0x26;
}

s32 fn_80390E40(UnkStruct_80390B64* self, s32 arg1, u8 arg2) {
    if (self->mState == 0 || arg2) {
        self->unk_0x20 = arg1;
        return 1;
    }
    return 0;
}

