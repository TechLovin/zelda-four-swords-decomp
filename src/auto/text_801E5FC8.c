// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0; /* size = 0x18 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
} UnkActor;

typedef struct UnkActorRef {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 actorId;
} UnkActorRef;

typedef union UnkColor {
    s32 value;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801EFD34.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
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

extern const f32 lbl_8053F5A0; /* 0.0f */
extern const f32 lbl_8053F5A4; /* -1.0f */
extern const f32 lbl_8053F5A8; /* 1.0f */
extern const f32 lbl_8053F5AC; /* -40.0f */

#pragma cplusplus on

extern "C" {
u8 fn_801DA904(UnkAnim_801DA7C0* self);
const char* fn_801DA938(UnkAnim_801DA7C0* self);
UnkActorRef* fn_801DAC6C(void);
s32 fn_801DAD2C(const UnkActorRef* ref);
void fn_801EFD34(UnkActor* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_801E5FC8(UnkActor* self);
}

static inline void UnkColor_addRGB(UnkColor* self, s32 r, s32 g, s32 b) {
    self->rgba.r += r;
    self->rgba.g += g;
    self->rgba.b += b;
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = y;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
    self->mMtx = 0;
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

void fn_801E5FC8(UnkActor* self) {
    UnkDrawParams params;
    Mtx mtx;
    s32 b, g, r;
    void* texture = fn_804032E8('ICEB', fn_801DA938(&self->mAnim));

    if (texture != 0) {
        UnkDrawParams_init(&params);
        if ((self->mFlags & 0x2000) && fn_801DA904(&self->mAnim)) {
            Mtx_clearTranslation(mtx);
            Mtx_setScale(mtx, -1.0f, 1.0f, 1.0f);
            params.mMtx = &mtx;
        }
        s32 shade = fn_801DAD2C(fn_801DAC6C());
        r = params.mPaletteMap.unk_0x14.rgba.r;
        g = params.mPaletteMap.unk_0x14.rgba.g;
        b = params.mPaletteMap.unk_0x14.rgba.b;
        r += shade;
        g += shade;
        b += shade;
        params.mPaletteMap.unk_0x14.rgba.r = r;
        params.mPaletteMap.unk_0x14.rgba.g = g;
        params.mPaletteMap.unk_0x14.rgba.b = b;
        fn_801EFD34(self, texture, &params, -1, 0.0f, self->mState < 8 ? 0.0f : -40.0f, 0.0f);
    }
}
