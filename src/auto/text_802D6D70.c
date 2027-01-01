// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkStruct_8053AAF8_04_0C_3C8 {
    /* 0x000 */ u64 unk_0x00; /* bit flags */
    /* 0x008 */ u8 pad_0x008[0x318];
} UnkStruct_8053AAF8_04_0C_3C8; /* size = 0x320; where an entry starts is a guess */

typedef struct UnkStruct_8053AAF8_04_0C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ s32 unk_0x08;
    /* 0x00C */ u8 pad_0x00C[0x8];
    /* 0x014 */ s32 unk_0x14;
    /* 0x018 */ s32 unk_0x18;
    /* 0x01C */ u8 pad_0x01C[0x18];
    /* 0x034 */ s32 unk_0x34;
    /* 0x038 */ s32 unk_0x38;
    /* 0x03C */ s32 unk_0x3C;
    /* 0x040 */ s32 unk_0x40;
    /* 0x044 */ s32 unk_0x44;
    /* 0x048 */ s32 unk_0x48;
    /* 0x04C */ s32 unk_0x4C;
    /* 0x050 */ s32 unk_0x50;
    /* 0x054 */ s32 unk_0x54;
    /* 0x058 */ s32 unk_0x58;
    /* 0x05C */ s32 unk_0x5C; /* 0 when unset, else a value + 1 that overrides unk_0x58 */
    /* 0x060 */ u8 unk_0x60[10][10]; /* [unk_0x18][unk_0x14] */
    /* 0x0C4 */ u8 pad_0x0C4[0x18];
    /* 0x0DC */ f32 unk_0xDC;
    /* 0x0E0 */ f32 unk_0xE0;
    /* 0x0E4 */ f32 unk_0xE4;
    /* 0x0E8 */ f32 unk_0xE8;
    /* 0x0EC */ s32 unk_0xEC;
    /* 0x0F0 */ f32 unk_0xF0[16][2];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
    /* 0x172 */ u8 pad_0x172[0x2];
    /* 0x174 */ u32 unk_0x174; /* bit flags */
    /* 0x178 */ u32 unk_0x178[10][10]; /* bit flags */
    /* 0x308 */ u8 unk_0x308[0x20]; /* counters, stop at 0xFF */
    /* 0x328 */ u8 unk_0x328[0x20];
    /* 0x348 */ u32 flags_0x348[8][4]; /* bit flags */
    /* 0x3C8 */ UnkStruct_8053AAF8_04_0C_3C8 unk_0x3C8[1]; /* more than one, count unknown */
    /* 0x6E8 */ u8 pad_0x6E8[0x960];
    /* 0x1048 */ u64 unk_0x1048[10][10][8]; /* 4 bits per entry; the first dimension is a guess */
    /* 0x2948 */ u8 pad_0x2948[0xC00];
    /* 0x3548 */ u32 unk_0x3548[10][10][32]; /* bit flags */
    /* 0x6748 */ s32 unk_0x6748[8]; /* counters */
    /* 0x6768 */ u32 unk_0x6768[10][10][32]; /* bit flags */
    /* 0x9968 */ u8 unk_0x9968[10][10][256];
    /* 0xFD68 */ u8 pad_0xFD68[0x3200];
    /* 0x12F68 */ u32 unk_0x12F68[32]; /* bit flags */
    /* 0x12FE8 */ u32 unk_0x12FE8[32]; /* bit flags, count unknown */
    /* 0x13068 */ u32 unk_0x13068[8]; /* params; 0x13068, 0x13088 and 0x130C8 are parallel arrays */
    /* 0x13088 */ Vec2f unk_0x13088[8];
    /* 0x130C8 */ u32 unk_0x130C8[8]; /* -1 when the entry is free */
    /* 0x130E8 */ Vec2f unk_0x130E8[8];
    /* 0x13128 */ u32 unk_0x13128[8]; /* -1 when the entry is free */
    /* 0x13148 */ Vec2f unk_0x13148[8];
    /* 0x13188 */ u32 unk_0x13188[8];
    /* 0x131A8 */ u8 pad_0x131A8[0x10];
    /* 0x131B8 */ u16 unk_0x131B8[16]; /* bit flags */
    /* 0x131D8 */ u8 unk_0x131D8[4];
    /* 0x131DC */ u16 unk_0x131DC;
    /* 0x131DE */ u8 unk_0x131DE;
    /* 0x131DF */ u8 pad_0x131DF[0x10];
    /* 0x131EF */ u8 unk_0x131EF;
    /* 0x131F0 */ u8 unk_0x131F0;
    /* 0x131F1 */ u8 pad_0x131F1[0x6];
    /* 0x131F7 */ u8 unk_0x131F7;
    /* 0x131F8 */ u8 unk_0x131F8;
    /* 0x131F9 */ u8 pad_0x131F9[0x43];
    /* 0x1323C */ f32 unk_0x1323C[4]; /* vertical offset per player */
    /* 0x1324C */ f32 unk_0x1324C[4];
    /* 0x1325C */ f32 unk_0x1325C[4];
    /* 0x1326C */ f32 unk_0x1326C[4];
    /* 0x1327C */ u8 unk_0x1327C[4];
    /* 0x13280 */ u8 pad_0x13280[0xC];
    /* 0x1328C */ s32 unk_0x1328C;
} UnkStruct_8053AAF8_04_0C; /* the rest isn't known yet */

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkStruct_8053AAF8_04_0C* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
    /* 0x08 */ u8 pad_0x08[0x44];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 pad_0x50[0xC];
    /* 0x5C */ u32 unk_0x5C; /* bit flags */
    /* 0x60 */ u8 pad_0x60[0x1E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 pad_0x000[0x154];
    /* 0x154 */ f32 unk_0x154[4];
    /* 0x164 */ u8 pad_0x164[0x78];
    /* 0x1DC */ f32 unk_0x1DC; /* x, y, z */
    /* 0x1E0 */ f32 unk_0x1E0;
    /* 0x1E4 */ f32 unk_0x1E4;
    /* 0x1E8 */ u8 unk_0x1E8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ struct UnkStruct_8053AB10_20* unk_0x20;
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 pad_0x28[0x4];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

typedef struct UnkStruct_802D9FBC {
    /* 0x00 */ u8 pad_0x00[0x14];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ s32 unk_0x2C; /* direction x, y */
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ u8 pad_0x34[0xC];
    /* 0x40 */ s32 unk_0x40;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ u8 pad_0x48[0x7C];
    /* 0xC4 */ s32 unk_0xC4;
    /* 0xC8 */ u8 pad_0xC8[0x1];
    /* 0xC9 */ u8 unk_0xC9;
    /* 0xCA */ u8 pad_0xCA[0x2];
    /* 0xCC */ f32 unk_0xCC;
    /* 0xD0 */ f32 unk_0xD0;
} UnkStruct_802D9FBC;

typedef struct UnkStruct_802D7544 {
    /* 0x0000 */ u8 pad_0x0000[0x4];
    /* 0x0004 */ s32 unk_0x04;
    /* 0x0008 */ s32 unk_0x08;
    /* 0x000C */ u8 pad_0x000C[0x8];
    /* 0x0014 */ s32 unk_0x14;
    /* 0x0018 */ s32 unk_0x18;
    /* 0x001C */ u8 pad_0x001C[0x44];
    /* 0x0060 */ u8 unk_0x60[10][10]; /* map numbers, 0xFF when unset */
    /* 0x00C4 */ u8 pad_0x00C4[0x4];
    /* 0x00C8 */ u8 unk_0xC8; /* direction bit: 1 = +x, 2 = -x, 4 = +y, 8 = -y */
    /* 0x00C9 */ u8 unk_0xC9;
    /* 0x00CA */ u8 pad_0x00CA[0x2];
    /* 0x00CC */ f32 unk_0xCC[4];
    /* 0x00DC */ u8 pad_0x00DC[0x346C];
    /* 0x3548 */ u32 unk_0x3548[10][10][32]; /* bit flags */
    /* 0x6748 */ s32 unk_0x6748[8]; /* counters */
    /* 0x6768 */ u32 unk_0x6768[10][10][32]; /* bit flags */
    /* 0x9968 */ u8 unk_0x9968[10][10][256];
    /* 0xFD68 */ u8 pad_0xFD68[0x3492];
    /* 0x131FA */ char unk_0x131FA[0x20]; /* file name */
    /* 0x1321A */ char unk_0x1321A[0x20]; /* file name, size a guess */
} UnkStruct_802D7544;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A[0x5E];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

extern UnkStruct_8050EC80 lbl_8050EC80;
typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 pad_0x120[0x8];
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ s32 unk_0x12C;
} UnkStruct_80529DEC; /* the rest isn't known yet */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 pad_0x0000[0x2368];
    /* 0x2368 */ Vec3f unk_0x2368;
} UnkStruct_8053AB10_20; /* the rest isn't known yet */

extern UnkStruct_80529DEC lbl_80529DEC;
extern const f32 lbl_80541160; /* -70.0f */
extern const f32 lbl_80541164;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char* lbl_804A9530[19][4];
extern const char* lbl_804A9660[28];
extern const char* lbl_804A96D0[16];
extern const char lbl_8054106C[2];
extern const char lbl_805410DC[2];
extern const char lbl_80541128[4];
extern const char lbl_8046E7E8[]; /* "d_map%s_%d%d_mmm_2_%d.szs" */
extern const char lbl_8046E804[];

int fn_8006B334(char* str, const char* format, ...); /* sprintf */
void* fn_8013C824(void);
void fn_8013C8CC(void* self);
void fn_801F6204(void* self, s8 arg1);
void fn_801F7CAC(void* self);
void fn_801F7E88(void* self);

typedef struct UnkActor_802D6D70 {
    /* 0x000 */ u8 pad_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x78];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x094[0x10C];
    /* 0x1A0 */ u32 mType; /* four-character code */
    /* 0x1A4 */ u8 pad_0x1A4[0x8C];
    /* 0x230 */ s32 unk_0x230;
} UnkActor_802D6D70; /* the rest isn't known yet */

typedef struct UnkActorManager_802D6D70 {
    /* 0x0000 */ u8 pad_0x0000[0x8];
    /* 0x0008 */ UnkActor_802D6D70* mActors[1024];
    /* 0x1008 */ s32 mCount;
} UnkActorManager_802D6D70; /* the rest isn't known yet */

UnkActorManager_802D6D70* fn_801F856C(void); /* actor manager */

static inline s32 getCount(const UnkActorManager_802D6D70* self) {
    return self->mCount;
}

s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80231424(void);
u16 fn_8023CBC0(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_802D8328(UnkStruct_802D7544* self, s32 arg1, s32 arg2);
void fn_802D8D50(UnkStruct_802D7544* self, s32 arg1);
void fn_80308D0C(void);
void fn_8030C928(UnkStruct_8053AB10_24* self, void* arg1);

static inline void Vec3f_set(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Vec3f_init(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

extern f32 lbl_80539D44[];        /* __float_epsilon */
#define FLT_EPSILON (*(f32*)(s32*)lbl_80539D44)
extern const f32 lbl_8054111C;    /* 0.0f */
extern const f32 lbl_80541120;    /* 32.0f */

static inline u8 isNearZero(f32 value, f32 range) {
    u8 result = FALSE;

    if (-range <= value && value <= range) {
        result = TRUE;
    }
    return result;
}

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void Vec2f_copy(Vec2f* dst, const Vec2f* src) {
    f32 x = src->x;
    f32 y = src->y;

    dst->y = y;
    dst->x = x;
}

static inline u8 Vec2f_isNear(const Vec2f* a, const Vec2f* b, f32 range) {
    u8 result = FALSE;

    if (isNearZero(a->x - b->x, range) && isNearZero(a->y - b->y, range)) {
        result = TRUE;
    }
    return result;
}

static inline const Vec2f* getEntryKey(s32 index) {
    return &lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x13148[index];
}

static inline void clearMapFlags(int y, int x, int index) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x3548[y][x][index] = 0;
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x6768[y][x][index] = 0;
}

static inline void clearAllMapFlags(void) {
    int y;
    int x;

    for (y = 0; y < 10; y++) {
        for (x = 0; x < 10; x++) {
            int word = 0;
            int i;

            while (word < 32) {
                clearMapFlags(y, x, word++);
            }
            for (i = 0; i < 256; i++) {
                lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x9968[y][x][i] = 0;
            }
        }
    }
}

#pragma exceptions on
u8 fn_802D6D70(void* scene, const Vec2f* pos, const Vec2f* key, u32 params, u32 id) {
    u8 result = FALSE;
    s32 i;

    for (i = 0; i < 8; i++) {
        UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;

        if (Vec2f_isNear(getEntryKey(i), key, lbl_80541120 * lbl_80539D44[0]) && id == obj->unk_0x0C->unk_0x13188[i]) {
            result = TRUE;
            break;
        }
    }
    if (!result) {
        for (i = 0; i < 8; i++) {
            if (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x13128[i] == -1) {
                Vec2f_set(&lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x130E8[i], pos->x, pos->y);
                Vec2f_set(&lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x13148[i], key->x, key->y);
                lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x13128[i] = params;
                lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x13188[i] = id;
                break;
            }
        }
    }
    return result;
}

void fn_802D6F38(UnkStruct_8053AAF8_04_0C* __restrict self, u32 params, const Vec2f* __restrict pos, u32 id, u8 add) {
    s32 i = 0;
    s32 j;

    if (add == 1) {
        while (TRUE) {
            if (self->unk_0x130C8[i] == -1) {
                break;
            }
            i++;
            if (i >= 8) {
                for (j = 0; j < 7; j++) {
                    self->unk_0x13068[j] = self->unk_0x13068[j + 1];
                    self->unk_0x13088[j].x = self->unk_0x13088[j + 1].x;
                    self->unk_0x13088[j].y = self->unk_0x13088[j + 1].y;
                    self->unk_0x130C8[j] = self->unk_0x130C8[j + 1];
                }
                i = 7;
                break;
            }
        }
        self->unk_0x13068[i] = params;
        self->unk_0x13088[i].x = pos->x;
        self->unk_0x13088[i].y = pos->y;
        self->unk_0x130C8[i] = id;
    } else {
        for (i = 0; i < 8; i++) {
            if ((self->unk_0x13068[i] & ~0xF80) == (params & ~0xF80)
                && Vec2f_isNear(&self->unk_0x13088[i], pos, 32.0f * FLT_EPSILON)
                && self->unk_0x130C8[i] == id) {
                for (j = i; j < 7; j++) {
                    self->unk_0x13068[j] = self->unk_0x13068[j + 1];
                    self->unk_0x13088[j].x = self->unk_0x13088[j + 1].x;
                    self->unk_0x13088[j].y = self->unk_0x13088[j + 1].y;
                    self->unk_0x130C8[j] = self->unk_0x130C8[j + 1];
                }
                self->unk_0x13068[7] = 0;
                Vec2f_set(&self->unk_0x13088[7], 0.0f, 0.0f);
                self->unk_0x130C8[7] = -1;
                break;
            }
        }
    }
}

#pragma exceptions reset

BOOL fn_802D72BC(void* self, s32 index) {
    if ((1 << (index % 32)) & lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x12FE8[index / 32]) {
        return TRUE;
    }
    return FALSE;
}

/* Inlined form of fn_802D9C7C */
static inline const char* getMapGroupName(UnkStruct_802D7544* self, s32 arg1, s32 arg2) {
    if (lbl_8053AAF8->unk_0x7F == 1) {
        return lbl_804A9530[arg1][arg2];
    }
    return lbl_80541128;
}

void fn_802D7310(UnkStruct_8053AAF8_04_0C* self, s32 index, u8 set) {
    s32 word = index / 32;
    s32 bit = index % 32;
    u32 mask;

    if (set) {
        mask = 1 << bit;
        self->unk_0x12FE8[word] |= mask;
    } else {
        mask = (u32)(1 << bit) ^ 0xFFFFFFFFLL;
        self->unk_0x12FE8[word] &= mask;
    }
}

BOOL fn_802D7384(UnkStruct_8053AAF8_04_0C* self, s32 index) {
    if (self->unk_0x12F68[index / 32] & (1 << (index % 32))) {
        return TRUE;
    }
    return FALSE;
}

void fn_802D73CC(UnkStruct_8053AAF8_04_0C* self, s32 index, u8 set) {
    s32 word = index / 32;
    s32 bit = index % 32;
    u32 mask;

    if (set) {
        mask = 1 << bit;
        self->unk_0x12F68[word] |= mask;
    } else {
        mask = (u32)(1 << bit) ^ 0xFFFFFFFFLL;
        self->unk_0x12F68[word] &= mask;
    }
}

void fn_802D7440(void* self, u8 value) {
    if (value == 1) {
        if ((u8)(lbl_8053AAF8->unk_0x7F ? lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x68
                                        : lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x69) != 1) {
            lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F0 = 0;
        } else if (lbl_8053AAF8->unk_0x7F) {
            if (lbl_8053AAF8->unk_0x7E == 1) {
                lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F0 = 1;
            } else {
                lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F0 = 0;
            }
        } else {
            lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F0 = 1;
        }
    } else {
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F0 = 0;
    }
}

void fn_802D752C(void* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131EF = value;
}

u8 fn_802D7544(UnkStruct_802D7544* self, s32 index) {
    if (index >= 0 && index < 256) {
        return self->unk_0x9968[self->unk_0x18][self->unk_0x14][index];
    }
    return 0;
}

void fn_802D7584(UnkStruct_802D7544* self, s32 index, u8 value) {
    if (index >= 0 && index < 256) {
        self->unk_0x9968[self->unk_0x18][self->unk_0x14][index] = value;
    }
}

BOOL fn_802D75BC(UnkStruct_802D7544* self, s32 index) {
    if (self->unk_0x6768[self->unk_0x18][self->unk_0x14][index / 32] & (1 << (index % 32))) {
        return TRUE;
    }
    return FALSE;
}

void fn_802D7618(UnkStruct_802D7544* self, s32 index) {
    self->unk_0x6768[self->unk_0x18][self->unk_0x14][index / 32] |= 1 << (index % 32);
}

void fn_802D766C(UnkStruct_802D7544* self, u8 arg1, s32 arg2) {
    if (arg1) {
        self->unk_0x6748[arg2 < 8 ? 0 : arg2 - 7]++;
    }
}

BOOL fn_802D76A8(UnkStruct_802D7544* self, s32 index) {
    if (self->unk_0x3548[self->unk_0x18][self->unk_0x14][index / 32] & (1 << (index % 32))) {
        return TRUE;
    }
    return FALSE;
}

void fn_802D7704(UnkStruct_802D7544* self, s32 index, u8 arg2, s32 arg3) {
    self->unk_0x3548[self->unk_0x18][self->unk_0x14][index / 32] |= 1 << (index % 32);
    if (arg2) {
        self->unk_0x6748[arg3 < 8 ? 0 : arg3 - 7]++;
    }
}

void fn_802D7790(void* self, s32 index, s32 flags) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131B8[index] &= flags ^ 0xFF;
}

void fn_802D77BC(void* self, s32 index, s32 flags) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131B8[index] |= flags;
}

void fn_802D77E4(void* self, s32 index, u16 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131B8[index] = value;
}

BOOL fn_802D7804(UnkStruct_8053AAF8_04_0C* self, s32 index, u16 mask) {
    return (self->unk_0x131B8[index] & mask) != 0;
}

void fn_802D782C(void* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131DE = value;
}

void fn_802D7844(void* self, u8 value, s32 index) {
    if (index >= 0 && index < 4) {
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131D8[index] = value;
    }
}

void fn_802D7870(void* self, u16 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131DC = value;
}

BOOL fn_802D7888(void* self, s32 index) {
    return ((1 << index) & lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x174) != 0;
}

void fn_802D78B4(void* self, s32 index, u8 value) {
    u32 mask;

    if (value) {
        mask = 1 << index;
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x174 |= mask;
    } else {
        mask = (u32)(1 << index) ^ 0xFFFFFFFFLL;
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x174 &= mask;
    }
}

void fn_802D790C(void* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x171 = value;
}

void fn_802D7920(void* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x170 = value;
}

void fn_802D7934(void* self, s32 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x5C = value;
}

s32 fn_802D7948(void* self) {
    UnkStruct_8053AAF8_04_0C* obj = lbl_8053AAF8->unk_0x04->unk_0x0C;

    if (obj->unk_0x5C == 0) {
        return obj->unk_0x58;
    }
    return obj->unk_0x5C - 1;
}

void fn_802D7970(void* self, s32 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x34 = value;
    if (value < 0x11) {
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1328C = 0;
    }
}

void fn_802D79A4(UnkStruct_8053AAF8_04_0C* self, s32 index, f32 arg2, f32 arg3, f32 arg4) {
    if (self->unk_0x1327C[index] == 0 && 0.0f == self->unk_0x1324C[index]) {
        self->unk_0x1324C[index] = arg2;
        self->unk_0x1325C[index] = arg3;
        self->unk_0x1326C[index] = arg4;
        self->unk_0x1327C[index] = 1;
    }
}

void fn_802D79E8(UnkStruct_8053AAF8_04_0C* self, s32 index, f32 arg2, f32 arg3, u8 arg4) {
    s32 i;

    if (self->unk_0xF0[index][0] < arg3) {
        self->unk_0xF0[index][0] = arg3;
    }
    if (self->unk_0xF0[index][1] < arg2) {
        self->unk_0xF0[index][1] = arg2;
    }
    if (!arg4) {
        arg3 = 0.75f * arg3;
        arg2 = 0.75f * arg2;
        for (i = 0; i < 16; i++) {
            if (self->unk_0xF0[i][0] < arg3) {
                self->unk_0xF0[i][0] = arg3;
            }
            if (self->unk_0xF0[i][1] < arg2) {
                self->unk_0xF0[i][1] = arg2;
            }
        }
    }
}

u64 fn_802D7AC4(UnkStruct_802D7544* self, s32 arg1) {
    if (arg1 < 8) {
        return lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][0];
    }
    return lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][arg1 - 7];
}

static inline UnkStruct_8053AAF8_04_0C* getScene(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x0C;
}

static inline s32 getNibbleIndex(s32 arg0) {
    return arg0 < 8 ? 0 : arg0 - 7;
}

static inline s32 getNibbleShift(s32 arg0) {
    return 60 - arg0 * 4;
}

u32 fn_802D7B34(UnkStruct_802D7544* self, s32 arg1, s32 arg2) {
    s32 index = arg1 < 8 ? 0 : arg1 - 7;
    s32 shift = 60 - arg2 * 4;

    return (((u64)0xF << shift) & lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index]) >> shift;
}

void fn_802D7BE8(UnkStruct_802D7544* self, s32 arg1, s32 arg2, u32 value) {
    s32 index = arg1 < 8 ? 0 : arg1 - 7;
    s32 shift = getNibbleShift(arg2);

    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index] &= ((u64)0xF << shift) ^ 0xFFFFFFFFFFFFFFFFLL;
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index] |= (u64)value << shift;
}

void fn_802D7D00(UnkStruct_802D7544* self, s32 arg1, s32 bit, u8 set) {
    s32 index = arg1 < 8 ? 0 : arg1 - 7;
    u64 mask;

    if (set) {
        mask = 1ULL << bit;
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index] |= mask;
    } else {
        mask = (1ULL << bit) ^ 0xFFFFFFFFFFFFFFFFULL;
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index] &= mask;
    }
}

u8 fn_802D7E04(void* self, s32 index) {
    return lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x308[index];
}

u8 fn_802D7E1C(void* self, s32 index) {
    return lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x328[index];
}

void fn_802D7E34(void* self, s32 index) {
    UnkStruct_8053AAF8_04_0C* obj = lbl_8053AAF8->unk_0x04->unk_0x0C;

    if (obj->unk_0x308[index] < 0xFF) {
        obj->unk_0x308[index]++;
    }
}

u8 fn_802D7E5C(void* self, u8 index, s32 bit) {
    return ((1 << bit) & lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x3C8[index].unk_0x00) != 0;
}

void fn_802D7EB0(void* self, u8 index, s32 bit, u8 set) {
    if (set) {
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x3C8[index].unk_0x00 |= 1 << bit;
    } else {
        u32 mask = (u32)(1 << bit) ^ 0xFFFFFFFFLL;
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x3C8[index].unk_0x00 &= mask;
    }
}

BOOL fn_802D7F40(UnkStruct_8053AAF8_04_0C* self, s32 bit) {
    if ((1 << bit) & lbl_8053AAF8->unk_0x04->unk_0x0C->flags_0x348[self->unk_0x04][self->unk_0x08]) {
        return TRUE;
    }
    return FALSE;
}

void fn_802D7F84(UnkStruct_8053AAF8_04_0C* self, s32 bit, u8 set) {
    u32 mask;

    if (set) {
        mask = 1 << bit;
        lbl_8053AAF8->unk_0x04->unk_0x0C->flags_0x348[self->unk_0x04][self->unk_0x08] |= mask;
    } else {
        mask = (u32)(1 << bit) ^ 0xFFFFFFFFLL;
        lbl_8053AAF8->unk_0x04->unk_0x0C->flags_0x348[self->unk_0x04][self->unk_0x08] &= mask;
    }
}

BOOL fn_802D800C(UnkStruct_802D7544* self, s32 bit) {
    return ((1 << bit) & lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x178[self->unk_0x18][self->unk_0x14]) != 0;
}

void fn_802D8050(UnkStruct_802D7544* self, s32 index, u8 set, u8 value) {
    if (set) {
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x178[self->unk_0x18][self->unk_0x14] |= 1 << index;
        fn_802D7E34(self, index);
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x328[index] = value;
    } else {
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x178[self->unk_0x18][self->unk_0x14] &= (1 << index) ^ 0xFFFFFFFFLL;
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x328[index] = 0xFF;
    }
}

const char* fn_802D8128(UnkStruct_802D7544* self, s32 arg1) {
    s32 x = self->unk_0x14;

    if (x >= 0 && x < 10) {
        s32 y = self->unk_0x18;

        if (y >= 0 && y < 10) {
            const char* name = getMapGroupName(self, self->unk_0x04, self->unk_0x08);
            s32 map = self->unk_0x60[y][x];

            if (map == 0xFF) {
                map = 0;
            }
            fn_8006B334(self->unk_0x1321A, lbl_8046E7E8, name, map / 10, map % 10, arg1 - 7);
            return self->unk_0x1321A;
        }
    }
    return NULL;
}

const char* fn_802D8228(UnkStruct_802D7544* self, s32 arg1) {
    s32 x = self->unk_0x14;

    if (x >= 0 && x < 10) {
        s32 y = self->unk_0x18;

        if (y >= 0 && y < 10) {
            const char* name = getMapGroupName(self, self->unk_0x04, self->unk_0x08);
            s32 map = self->unk_0x60[y][x];

            if (map == 0xFF) {
                map = 0;
            }
            fn_8006B334(self->unk_0x131FA, lbl_8046E804, name, map / 10, map % 10, arg1 - 7);
            return self->unk_0x131FA;
        }
    }
    return NULL;
}

const char* fn_802D9C1C(UnkStruct_802D9FBC* arg0) {
    if (arg0->unk_0x44 >= 0 && arg0->unk_0x44 < 16) {
        return lbl_804A96D0[arg0->unk_0x44];
    }
    return lbl_805410DC;
}

const char* fn_802D9C4C(UnkStruct_802D9FBC* arg0) {
    if (arg0->unk_0x40 >= 0 && arg0->unk_0x40 < 28) {
        return lbl_804A9660[arg0->unk_0x40];
    }
    return lbl_8054106C;
}

const char* fn_802D9C7C(void* self, s32 arg1, s32 arg2) {
    if (lbl_8053AAF8->unk_0x7F == 1) {
        return lbl_804A9530[arg1][arg2];
    }
    return lbl_80541128;
}

void fn_8030C85C(UnkStruct_8053AB10_24* self);

void fn_802D9CB0(void) {
    fn_8030C85C(lbl_8053AB10->unk_0x24);
}

void fn_80158B3C(void* self);
void* fn_8016A3AC(void);
void fn_8016A330(void* self);
void fn_801F7B18(void* self);
void fn_802D3D48(UnkStruct_802D7544* self);
void fn_802D92F0(UnkStruct_802D7544* self);
#pragma exceptions on
extern const f32 lbl_8054111C; /* 0.0f */
void fn_802D9CD8(UnkStruct_802D7544* self) {
    UnkStruct_8053AB10_24* obj;
    Vec3f pos;

    fn_802D3D48(self);
    clearAllMapFlags();
    fn_801F7B18(fn_801F856C());
    fn_8016A330(fn_8016A3AC());
    fn_80158B3C(lbl_8053AB10->unk_0x2C);
    fn_802D92F0(self);
    fn_802D8D50(self, 0);
    fn_802D8328(self, 1, 0);
    obj = lbl_8053AB10->unk_0x24;
    obj->unk_0x154[0] = self->unk_0xCC[0];
    obj->unk_0x154[1] = self->unk_0xCC[1];
    obj->unk_0x154[2] = self->unk_0xCC[2];
    obj->unk_0x154[3] = self->unk_0xCC[3];
    Vec3f_init(&pos, self->unk_0xCC[0], self->unk_0xCC[1], 0.0f);
    Vec3f_copy(&lbl_8053AB10->unk_0x20->unk_0x2368, &pos);
}
#pragma exceptions reset
void fn_802D9FBC(UnkStruct_802D9FBC* arg0) {
    if (lbl_8053AAF8->unk_0x7F == 1) {
        arg0->unk_0xC4 = 36000;
    } else {
        arg0->unk_0xC4 = 10800;
    }
}

void fn_802D9FE8(UnkStruct_802D9FBC* arg0, s32 arg1, s32 arg2) {
    arg0->unk_0x1C = arg1;
    arg0->unk_0x20 = arg2;
}

void fn_802D9FF4(UnkStruct_802D9FBC* arg0, s32 arg1, s32 arg2) {
    arg0->unk_0x24 = arg1;
    arg0->unk_0x28 = arg2;
}

u8 fn_802DA000(void) {
    return lbl_8053AB10->unk_0x24->unk_0x1E8;
}

u8 fn_802DA630(UnkStruct_802D9FBC* self) {
    u8 busy = fn_802DA000();

    if (!busy) {
        f32 offset = self->unk_0x2C > 0 ? lbl_80541160 : lbl_80541164;
        Vec3f pos;
        s32 count;
        s32 i;

        for (i = 0; i < 4; i++) {
            Vec3f_copy(&pos, fn_8023E724(i));
            pos.x += offset;
            fn_80230498(i, &pos, fn_8023CBC0(i), 0xFF, -0x80, -0x80, 1);
        }
        count = getCount(fn_801F856C());
        for (i = 0; i < count; i++) {
            UnkActor_802D6D70* actor = fn_801F856C()->mActors[i];

            if (actor != NULL && actor->mType == 'OSIN' && actor->unk_0x230 == 2) {
                Vec3f_copy(&pos, &actor->mPos);
                pos.x += offset;
                Vec3f_copy(&actor->mPos, &pos);
                break;
            }
        }
    }
    return busy;
}

extern const Vec3f lbl_8046E148[4]; /* player start positions */
extern void* lbl_8053AD70;
void fn_8022BD70(void);
void fn_8023F1D4(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);
void fn_8037AE30(void* self);
void fn_8038D454(void);
u8 fn_802DEDFC(s32* direction);
void fn_802DA788(UnkStruct_802D9FBC* arg0) {
    s32 i;

    if (arg0->unk_0x14 < arg0->unk_0x1C) {
        arg0->unk_0x2C = 1;
        arg0->unk_0x30 = 0;
    } else {
        arg0->unk_0x2C = -1;
        arg0->unk_0x30 = 0;
    }
    if (fn_802DEDFC(&arg0->unk_0x2C)) {
        fn_8038D454();
        fn_801F7CAC(fn_801F856C());
        fn_801F6204(fn_801F856C(), 0);
        fn_80308D0C();
        fn_802D782C(arg0, 0);
        fn_8013C8CC(fn_8013C824());
        arg0->unk_0xC9 = 0;
        for (i = 0; i < 4; i++) {
            Vec3f pos;

            Vec3f_set(&pos, &lbl_8046E148[i]);
            pos.x += arg0->unk_0xCC;
            pos.y += arg0->unk_0xD0;
            fn_8023F1D4(i, &pos, 2, 0, 0);
        }
        fn_8022BD70();
        fn_8037AE30(lbl_8053AD70);
        fn_802D9FBC(arg0);
    }
}

u8 fn_802DCD0C(void) {
    return lbl_8053AB10->unk_0x24->unk_0x1E8;
}

u8 fn_802DCD1C(UnkStruct_802D7544* self, s32* direction) {
    BOOL moved = FALSE;

    if (lbl_8053AB10->unk_0x24->unk_0x1E8 == 0) {
        if (direction[0] > 0) {
            self->unk_0x14++;
        } else if (direction[0] < 0) {
            self->unk_0x14--;
        } else if (direction[1] > 0) {
            self->unk_0x18++;
        } else {
            self->unk_0x18--;
        }
        fn_80231424();
        fn_801F7E88(fn_801F856C());
        fn_802D8D50(self, 1);
        fn_802D8328(self, 0, 0);
        fn_8030C928(lbl_8053AB10->unk_0x24, self->unk_0xCC);
        moved = TRUE;
    }
    return moved;
}

void fn_802DCDF4(UnkStruct_802D7544* self) {
    fn_801F7CAC(fn_801F856C());
    fn_801F6204(fn_801F856C(), 0);
    fn_80308D0C();
    fn_802D782C(self, 0);
    fn_8013C8CC(fn_8013C824());
    self->unk_0xC9 = 0;
}

#pragma use_lmw_stmw on
u8 fn_802DD3D4(UnkStruct_802D7544* self, s32* direction) {
    s32 x = self->unk_0x14;
    s32 y = self->unk_0x18;
    BOOL canMove = FALSE;
    u32 openSides = 0xF;

    self->unk_0xC9 = 0;
    if (lbl_8053AB10->unk_0x24->unk_0x1E8 == 0) {
        s32 count = getCount(fn_801F856C());
        s32 i;

        for (i = 0; i < count; i++) {
            UnkActor_802D6D70* actor = fn_801F856C()->mActors[i];

            if (actor != NULL && actor->mType == 'SDSM') {
                openSides = actor->unk_0x90 >> 4;
                break;
            }
        }
        if (direction[0] > 0) {
            x++;
            self->unk_0xC8 = 1;
        } else if (direction[0] < 0) {
            x--;
            self->unk_0xC8 = 2;
        } else if (direction[1] > 0) {
            y++;
            self->unk_0xC8 = 4;
        } else {
            y--;
            self->unk_0xC8 = 8;
        }
        if (y >= 0 && y < 10 && x >= 0 && x < 10) {
            if (self->unk_0x60[y][x] != 0xFF) {
                if (openSides & self->unk_0xC8) {
                    canMove = TRUE;
                } else {
                    self->unk_0xC9 = 1;
                }
            } else if (!(openSides & self->unk_0xC8)) {
                self->unk_0xC9 = 1;
            }
        }
    }
    return canMove;
}
#pragma use_lmw_stmw reset

static inline void setOffset(UnkStruct_8053AB10_24* self, f32 x, f32 y, f32 z) {
    self->unk_0x1DC = x;
    self->unk_0x1E0 = y;
    self->unk_0x1E4 = z;
}

/* Inlined form of fn_802DEBA0 */
static inline u8 isLateStage(void) {
    UnkStruct_8053AAF8_04* obj;

    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    obj = lbl_8053AAF8->unk_0x04;
    if ((obj->unk_0x0C->unk_0x04 == 9 && obj->unk_0x0C->unk_0x08 == 3) ||
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 >= 13) {
        return TRUE;
    }
    return FALSE;
}

void fn_802DD548(void) {

}

extern f32 lbl_8053A1A8; /* 0.2f, how much the shake drops per frame */
extern void* lbl_8053AF80; /* sound manager */
void fn_8023CC5C(s32 index, s32 arg1);
void fn_8023CCE8(s32 index, s32 arg1);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8023F264(s32 player);
void fn_802D3A18(UnkStruct_8053AAF8_04_0C* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);
#pragma use_lmw_stmw on
void fn_802DD54C(UnkStruct_8053AAF8_04_0C* self) {
    f32 shakeX = self->unk_0xF0[0][0];
    f32 shakeY = self->unk_0xF0[0][1];
    s32 i;
    s32 x;
    s32 y;
    s32 j;

    if (lbl_8053AAF8->unk_0x5C & 2) {
        shakeY = -shakeY;
        shakeX = -shakeX;
    }
    setOffset(lbl_8053AB10->unk_0x24, shakeX, shakeY, 0.0f);
    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i)) {
            x = self->unk_0xF0[fn_8023DE58(i)][0];
            y = self->unk_0xF0[fn_8023DE58(i)][1];
            if (lbl_8053AAF8->unk_0x5C & 2) {
                y = -y;
                x = -x;
            }
            fn_8023CCE8(i, x);
            fn_8023CC5C(i, y + (s32)self->unk_0x1323C[i]);
        }
    }
    for (j = 0; j < 16; j++) {
        if (self->unk_0xF0[j][0] > lbl_8053A1A8) {
            self->unk_0xF0[j][0] -= lbl_8053A1A8;
            fn_80458880(lbl_8053AF80, 0x4F, -1);
        } else {
            self->unk_0xF0[j][0] = 0.0f;
        }
        if (self->unk_0xF0[j][1] > lbl_8053A1A8) {
            self->unk_0xF0[j][1] -= lbl_8053A1A8;
            fn_80458880(lbl_8053AF80, 0x4F, -1);
        } else {
            self->unk_0xF0[j][1] = 0.0f;
        }
    }
    if (lbl_8053AAF8->unk_0x4C == 7 && !isLateStage() && lbl_8053AB10->unk_0x24->unk_0x1E8 == 0) {
        fn_802D3A18(self);
    }
    for (i = 0; i < 4; i++) {
        if (self->unk_0x1327C[i] == 1) {
            self->unk_0x1323C[i] += self->unk_0x1324C[i];
            if (self->unk_0x1323C[i] <= 0.0f) {
                self->unk_0x1323C[i] = 0.0f;
                self->unk_0x1327C[i] = 0;
            }
            self->unk_0x1324C[i] -= self->unk_0x1325C[i];
        } else if (0.0f != self->unk_0x1324C[i]) {
            self->unk_0x1324C[i] += self->unk_0x1326C[i];
            if (self->unk_0x1324C[i] > 0.0f) {
                self->unk_0x1324C[i] = 0.0f;
            }
        }
    }
}
#pragma use_lmw_stmw reset

extern u8 lbl_804A9950[];
void dtor_80084580(void* ptr);
void* fn_802DE604(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804A9950;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_801546E4(void); /* empty Vec2f constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
UnkStruct_8053AAF8_04_0C* fn_802DE64C(UnkStruct_8053AAF8_04_0C* self) {
    self->vtable = lbl_804A9950;
    fn_80066FFC(self->unk_0xF0, fn_801546E4, NULL, sizeof(self->unk_0xF0[0]), 16);
    fn_80066FFC(self->unk_0x13088, fn_801546E4, NULL, sizeof(self->unk_0x13088[0]), 8);
    fn_80066FFC(self->unk_0x130E8, fn_801546E4, NULL, sizeof(self->unk_0x130E8[0]), 8);
    fn_80066FFC(self->unk_0x13148, fn_801546E4, NULL, sizeof(self->unk_0x13148[0]), 8);
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x14 = 0;
    self->unk_0x18 = 0;
    self->unk_0x34 = 0;
    self->unk_0x38 = 0;
    self->unk_0x3C = 0;
    self->unk_0x40 = 0;
    self->unk_0x44 = 0;
    self->unk_0x48 = 0;
    self->unk_0x4C = 0;
    self->unk_0x50 = 0;
    self->unk_0x54 = 0;
    self->unk_0x58 = 0;
    self->unk_0xEC = 0;
    self->unk_0xDC = 0.0f;
    self->unk_0xE0 = 0.0f;
    self->unk_0xE4 = 512.0f;
    self->unk_0xE8 = 512.0f;
    self->unk_0x131F7 = 0;
    self->unk_0x131F8 = 0;
    return self;
}

BOOL fn_802DE764(s32 arg0, s32 arg1, s32 arg2) {
    UnkStruct_8053AAF8_04_0C* obj;

    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    obj = lbl_8053AAF8->unk_0x04->unk_0x0C;
    if (arg0 == obj->unk_0x04 && arg1 == obj->unk_0x08 && arg2 == obj->unk_0x60[obj->unk_0x18][obj->unk_0x14]) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DE7CC(void) {
    UnkStruct_8053AAF8_04_0C* obj;

    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    obj = lbl_8053AAF8->unk_0x04->unk_0x0C;
    if (obj->unk_0x04 == 0 && obj->unk_0x08 == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DE814(void) {
    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    if ((lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 1 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 2 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 3 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 4 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 5 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 6 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 7 && lbl_80529DEC.unk_0x11C == 1) ||
        (lbl_80529DEC.unk_0x118 == 10 && lbl_80529DEC.unk_0x11C == 2)) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DE93C(void) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;

        if ((obj->unk_0x0C->unk_0x04 == 4 && obj->unk_0x0C->unk_0x08 == 0) ||
            (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 == 7 && lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x08 == 2)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL fn_802DE9A0(void) {
    s32 index;

    if (lbl_8053AAF8->unk_0x7F != 0) {
        UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;

        if ((obj->unk_0x0C->unk_0x04 == 2 && obj->unk_0x0C->unk_0x08 == 3) ||
            (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 == 7 && lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x08 == 1)) {
            return TRUE;
        }
        return FALSE;
    }
    index = lbl_80529DEC.unk_0x12C + lbl_80529DEC.unk_0x128 * 4;
    if (index == 1 || index == 6) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DEA34(void) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;

        if (obj->unk_0x0C->unk_0x04 == 6 && obj->unk_0x0C->unk_0x08 == 0) {
            return TRUE;
        }
        if (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 == 6 && lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x08 == 1) {
            return TRUE;
        }
        if (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 == 6 && lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x08 == 3) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL fn_802DEABC(void) {
    s32 index;

    if (lbl_8053AAF8->unk_0x7F != 0) {
        UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;

        if (obj->unk_0x0C->unk_0x04 == 7 && obj->unk_0x0C->unk_0x08 == 0) {
            return TRUE;
        }
        if (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 == 7 && lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x08 == 2) {
            return TRUE;
        }
        return FALSE;
    }
    index = lbl_80529DEC.unk_0x12C + lbl_80529DEC.unk_0x128 * 4;
    if (index == 4 || index == 9) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DEB58(void) {
    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    if (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 == 3 && lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x08 == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DEBA0(void) {
    UnkStruct_8053AAF8_04* obj;

    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    obj = lbl_8053AAF8->unk_0x04;
    if ((obj->unk_0x0C->unk_0x04 == 9 && obj->unk_0x0C->unk_0x08 == 3) ||
        lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x04 >= 13) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802DEBF8(void) {
    UnkStruct_8053AAF8_04_0C* obj;

    if (lbl_8053AAF8->unk_0x7F == 0) {
        return FALSE;
    }
    obj = lbl_8053AAF8->unk_0x04->unk_0x0C;
    if (obj->unk_0x04 == 8 && obj->unk_0x08 == 3) {
        return TRUE;
    }
    return FALSE;
}

#pragma use_lmw_stmw on
void fn_802DEC40(s32 arg0, s32 arg1, u32 value) {
    UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;
    UnkStruct_8053AAF8_04_0C* self = getScene();
    s32 index = getNibbleIndex(arg0);
    s32 shift = 60 - arg1 * 4;

    obj->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index] &= ((u64)0xF << shift) ^ 0xFFFFFFFFFFFFFFFFLL;
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index] |= (u64)value << shift;
}
#pragma use_lmw_stmw reset
u32 fn_802DED40(s32 arg0, s32 arg1) {
    UnkStruct_8053AAF8_04* obj = lbl_8053AAF8->unk_0x04;
    s32 index = getNibbleIndex(arg0);
    UnkStruct_8053AAF8_04_0C* self = getScene();
    s32 shift = 60 - arg1 * 4;

    return (((u64)0xF << shift) & obj->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][index]) >> shift;
}

u8 fn_802DCE5C(UnkStruct_8053AAF8_04_0C* self, s32* direction);
u8 fn_802DEDFC(s32* direction) {
    return fn_802DCE5C(lbl_8053AAF8->unk_0x04->unk_0x0C, direction);
}

