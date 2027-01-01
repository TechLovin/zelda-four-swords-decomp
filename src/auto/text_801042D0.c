// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same actor as in text_801045D8.c and text_80104934.c */
typedef struct UnkActor_801042D0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 unk_0x234; /* kind: 0 shown, 1 hidden, 2 opened by a player */
    /* 0x238 */ s32 unk_0x238; /* index in the tables */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240; /* y offset of the door */
} UnkActor_801042D0;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801EFD34.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams;

typedef struct UnkStruct_8049C3B8 {
    /* 0x0 */ s16 unk_0x0;
    /* 0x2 */ s16 unk_0x2;
    /* 0x4 */ s16 unk_0x4;
    /* 0x6 */ u8 unk_0x6[0x28 - 0x6];
} UnkStruct_8049C3B8; // size 0x28

extern const char lbl_80463C30[]; /* "bg_tenkuu.bti" */
extern const char lbl_80463C40[]; /* "tenkuunotou.bti" */
extern const char lbl_80463C50[]; /* "koorinoshinden.bti" */
extern const char lbl_80463C64[]; /* "yaminosinden.bti" */
extern const char lbl_80463C78[]; /* "honounotou.bti" */
extern const char lbl_80463C88[]; /* "pyramid.bti" */
extern const char lbl_80463C94[]; /* "sabaku_sinden_l.bti" */
extern const char lbl_8053C1F0[];
extern const char lbl_80463CA8[]; /* "higasi_sinden.bti" */
extern const char lbl_80463CBC[]; /* "bg_tenkuu_ue.bti" */
extern const char lbl_80463CD0[]; /* "tenkuunotou_ue.bti" */
extern const char lbl_80463CE4[]; /* "koorinoshinden_kabuse.bti" */
extern const char lbl_80463D00[]; /* "yaminosinden_ue.bti" */
extern const char lbl_80463D14[]; /* "honounotou_ue.bti" */
extern const char lbl_80463D28[]; /* "pyramid_kabuse.bti" */
extern const char lbl_80463D3C[]; /* "sabaku_sinden_l_ue.bti" */
extern const char lbl_80463D54[]; /* "ana_ue.bti" */
extern const char lbl_80463D60[]; /* "higasi_sinden_ue.bti" */
extern const char lbl_80463D78[]; /* "bg_tenkuu_tobira.bti" */
extern const char lbl_80463D90[]; /* "tenkuunotou_tobira.bti" */
extern const char lbl_80463DA8[]; /* "koorinoshinden_tobira.bti" */
extern const char lbl_80463DC4[]; /* "yaminosinden_tobira.bti" */
extern const char lbl_80463DDC[]; /* "honounotou_tobira.bti" */
extern const char lbl_80463DF4[]; /* "pyramid_tobira.bti" */
extern const char lbl_80463E08[]; /* "sabaku_sinden_l_tobira.bti" */
extern const char lbl_80463E24[]; /* "ana_tobira.bti" */
extern const char lbl_80463E34[]; /* "higasi_sinden_tobira.bti" */
extern const s32 lbl_80463E50[9]; /* y offsets of the doors */
extern const f32 lbl_80463E74[9]; /* y offsets of the covers */
extern UnkStruct_8049C3B8 lbl_8049C3B8;

/* textures of the buildings */
const char* lbl_8049CA98[9] = {
    lbl_80463C30, lbl_80463C40, lbl_80463C50, lbl_80463C64, lbl_80463C78, lbl_80463C88, lbl_80463C94, lbl_8053C1F0, lbl_80463CA8,
};

/* textures of their covers */
const char* lbl_8049CABC[9] = {
    lbl_80463CBC, lbl_80463CD0, lbl_80463CE4, lbl_80463D00, lbl_80463D14, lbl_80463D28, lbl_80463D3C, lbl_80463D54, lbl_80463D60,
};

/* textures of their doors */
const char* lbl_8049CAE0[9] = {
    lbl_80463D78, lbl_80463D90, lbl_80463DA8, lbl_80463DC4, lbl_80463DDC, lbl_80463DF4, lbl_80463E08, lbl_80463E24, lbl_80463E34,
};

void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_801EFD34(UnkActor_801042D0* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}
