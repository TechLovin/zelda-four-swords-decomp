/* Functions from 0x802D6A9C to 0x802D6D70, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkScene {
    /* 0x00000 */ u8 pad_0x00000[0x14];
    /* 0x00014 */ s32 unk_0x14;
    /* 0x00018 */ s32 unk_0x18;
    /* 0x0001C */ u8 pad_0x0001C[0xFD4C];
    /* 0x0FD68 */ u32 unk_0xFD68[10][10][32]; // bit flags; the first dimension is a guess
    /* 0x12F68 */ u8 pad_0x12F68[0x28A];
    /* 0x131F2 */ u8 unk_0x131F2;
    /* 0x131F3 */ u8 unk_0x131F3;
    /* 0x131F4 */ u8 unk_0x131F4;
    /* 0x131F5 */ u8 pad_0x131F5[0x4];
    /* 0x131F9 */ u8 unk_0x131F9;
} UnkScene;

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkScene* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

static inline u32 getBitMask(s32 bit) {
    return 1 << bit;
}

static inline u32 invertBits(u32 bits, u32 mask) {
    return bits ^ mask;
}

static inline u32* getFlagWord(UnkScene* self, s32 index) {
    return &self->unk_0xFD68[self->unk_0x18][self->unk_0x14][index];
}

UnkScene* fn_802D6A9C(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x0C;
}

void fn_802D6AAC(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F9 = value;
}

BOOL fn_802D6AC4(UnkScene* self, s32 id) {
    return (self->unk_0xFD68[self->unk_0x18][self->unk_0x14][id / 32] & (1LL << (id % 32))) != 0;
}

void fn_802D6B24(UnkScene* self, s32 id, u8 value) {
    s32 index = id / 32;
    s32 bit = id % 32;

    if (value) {
        self->unk_0xFD68[self->unk_0x18][self->unk_0x14][index] |= 1 << bit;
    } else {
        self->unk_0xFD68[self->unk_0x18][self->unk_0x14][index] &= (u32)(1 << bit) ^ 0xFFFFFFFFLL;
    }
}

void fn_802D6BC8(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F4 = value;
}

void fn_802D6BE0(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F3 = value;
}

void fn_802D6BF8(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F2 = value;
}

