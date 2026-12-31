/* Functions from 0x8040336C to 0x80403804, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} UnkColor; /* size = 0x4 */

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x64];
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ s32 unk_0x068[4]; /* 0x068-0x094: used when unk_0x7F is set */
    /* 0x078 */ s32 unk_0x078[4];
    /* 0x088 */ s32 unk_0x088[4];
    /* 0x098 */ s32 unk_0x098[4]; /* 0x098-0x0C4: used otherwise */
    /* 0x0A8 */ s32 unk_0x0A8[4];
    /* 0x0B8 */ s32 unk_0x0B8[4];
    /* 0x0C8 */ s32 unk_0x0C8[4];
    /* 0x0D8 */ s32 unk_0x0D8[4];
    /* 0x0E8 */ s32 unk_0x0E8[4];
    /* 0x0F8 */ s32 unk_0x0F8[4];
    /* 0x108 */ s32 unk_0x108[4];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ s32 unk_0x120; /* 0x120-0x124: saved unk_0x118 and unk_0x11C */
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ s32 unk_0x12C;
    /* 0x130 */ s32 unk_0x130[4];
    /* 0x140 */ s32 unk_0x140[4];
    /* 0x150 */ s32 unk_0x150[4];
    /* 0x160 */ s32 unk_0x160[4];
    /* 0x170 */ s32 unk_0x170[4];
    /* 0x180 */ s32 unk_0x180[4];
    /* 0x190 */ s32 unk_0x190[4];
    /* 0x1A0 */ u8 unk_0x1A0[0x4];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ s32 unk_0x1B0;
    /* 0x1B4 */ s32 unk_0x1B4[4];
    /* 0x1C4 */ Vec3f unk_0x1C4[4];
    /* 0x1F4 */ s16 unk_0x1F4[4];
    /* 0x1FC */ UnkColor unk_0x1FC[6];
    /* 0x214 */ u8 unk_0x214;
    /* 0x215 */ u8 unk_0x215;
    /* 0x216 */ u8 unk_0x216[0x236 - 0x216];
    /* 0x236 */ u8 unk_0x236;
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238;
    /* 0x239 */ u8 unk_0x239;
    /* 0x23A */ u8 unk_0x23A[0x23E - 0x23A];
    /* 0x23E */ u8 unk_0x23E;
    /* 0x23F */ u8 unk_0x23F;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242;
    /* 0x243 */ u8 unk_0x243;
    /* 0x244 */ u8 unk_0x244[0x24A - 0x244];
    /* 0x24A */ u8 unk_0x24A;
    /* 0x24B */ u8 unk_0x24B;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D;
    /* 0x24E */ u8 unk_0x24E;
    /* 0x24F */ u8 unk_0x24F;
    /* 0x250 */ u8 unk_0x250[0x252 - 0x250];
    /* 0x252 */ u8 unk_0x252;
    /* 0x253 */ u8 unk_0x253;
    /* 0x254 */ u8 unk_0x254;
} UnkStruct_80529DEC;

extern const f32 lbl_80543878; /* 0.0f */

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8050EC80 lbl_8050EC80;

static inline BOOL isEntryBitSet(s32 entry, s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    if (bit < 0 || bit > 3) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[entry].unk_0x14) != 0;
}

static inline BOOL isIndexBitSet(s32 index, s32 bit) {
    return isEntryBitSet(lbl_8050EC80.mIndex, index, bit);
}

s32 fn_8040336C(s32 index) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        if (lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 0) {
            return 0;
        }
        return lbl_80529DEC.unk_0x088[index];
    }
    return lbl_80529DEC.unk_0x0B8[index];
}

s32 fn_804033D4(s32 index) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        return lbl_80529DEC.unk_0x078[index];
    }
    return lbl_80529DEC.unk_0x0A8[index];
}

s32 fn_80403414(s32 index) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        return lbl_80529DEC.unk_0x068[index];
    }
    return lbl_80529DEC.unk_0x098[index];
}

void fn_80403454(s32 index, s32 value) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        lbl_80529DEC.unk_0x088[index] = value;
    } else {
        lbl_80529DEC.unk_0x0B8[index] = value;
    }
}

void fn_80403494(s32 index, s32 value) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        lbl_80529DEC.unk_0x078[index] = value;
    } else {
        lbl_80529DEC.unk_0x0A8[index] = value;
    }
}

void fn_804034D4(s32 index, s32 value) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        lbl_80529DEC.unk_0x068[index] = value;
    } else {
        lbl_80529DEC.unk_0x098[index] = value;
    }
}

void fn_80403514(UnkStruct_80529DEC* self) {
    s32 i;
    s32 j;

    self->unk_0x118 = 0;
    self->unk_0x11C = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            if (!isIndexBitSet(i, j)) {
                self->unk_0x118 = i;
                self->unk_0x11C = j;
                if ((self->unk_0x118 == 0 && self->unk_0x11C == 2) || (self->unk_0x118 == 1 && self->unk_0x11C == 2) ||
                    (self->unk_0x118 == 2 && self->unk_0x11C == 2) || (self->unk_0x118 == 3 && self->unk_0x11C == 2) ||
                    (self->unk_0x118 == 4 && self->unk_0x11C == 2) || (self->unk_0x118 == 5 && self->unk_0x11C == 2) ||
                    (self->unk_0x118 == 6 && self->unk_0x11C == 2) || (self->unk_0x118 == 7 && self->unk_0x11C == 1)) {
                    self->unk_0x11C++;
                }
                return;
            }
        }
    }
}

void fn_80403680(UnkStruct_80529DEC* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        self->unk_0x068[i] = 0;
        self->unk_0x078[i] = 1;
        self->unk_0x088[i] = 2;
        self->unk_0x098[i] = 0;
        self->unk_0x0A8[i] = 1;
        self->unk_0x0B8[i] = 2;
        self->unk_0x0E8[i] = 0;
        self->unk_0x0D8[i] = 4;
        self->unk_0x0C8[i] = 4;
        self->unk_0x108[i] = 0x80;
        self->unk_0x0F8[i] = 0;
        self->unk_0x130[i] = 0;
        self->unk_0x140[i] = 0;
        self->unk_0x150[i] = 0;
        self->unk_0x160[i] = 0;
        self->unk_0x170[i] = 0;
        self->unk_0x180[i] = 0;
        self->unk_0x190[i] = 0;
        self->unk_0x1C4[i].x = lbl_80543878;
        self->unk_0x1C4[i].y = lbl_80543878;
        self->unk_0x1C4[i].z = lbl_80543878;
    }

    for (i = 0; i < 4; i++) {
        self->unk_0x1B4[i] = 0;
        self->unk_0x180[i] = 0;
    }

    self->unk_0x1B0 = 0;
    self->unk_0x214 = 0;
    self->unk_0x215 = 0;
    self->unk_0x064 = -1;
    self->unk_0x1A8 = -1;
    self->unk_0x1A4 = -1;
    self->unk_0x236 = 0;
    self->unk_0x118 = 0;
    self->unk_0x11C = 0;
    self->unk_0x120 = 0;
    self->unk_0x124 = 0;
    self->unk_0x128 = 0;
    self->unk_0x12C = 0;
    self->unk_0x239 = 0;
    self->unk_0x1AC = 0;
    self->unk_0x253 = 0;
    self->unk_0x254 = 0;
    self->unk_0x237 = 0;

    for (i = 0; i < 6; i++) {
        self->unk_0x1FC[i].r = 0xFF;
        self->unk_0x1FC[i].g = 0xFF;
        self->unk_0x1FC[i].b = 0xFF;
        self->unk_0x1FC[i].a = 0xFF;
    }

    self->unk_0x242 = 0;
    self->unk_0x243 = 0;
    self->unk_0x23E = 0;
    self->unk_0x240 = 0;
    self->unk_0x24A = 0;
    self->unk_0x24B = 0;
    self->unk_0x24E = 0;
    self->unk_0x24F = 0;
    self->unk_0x24D = 0;
    self->unk_0x252 = 0;
}

