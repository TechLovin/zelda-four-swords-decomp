// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkActor_8020BD00 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x194 - 0xB4];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkActor_8020BD00;

extern const AnimFrame* lbl_8053A170[1];
extern const f32 lbl_8053F9B8;
extern const f32 lbl_8053F9BC;
extern const f32 lbl_8053F9C4;
extern const f32 lbl_8053F9DC;

void fn_801D0ED0(UnkActor_8020BD00* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

void fn_8020BD00(UnkActor_8020BD00* self) {
    const UnkBox* box;

    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053F9B8;
    self->unk_0x64 = lbl_8053F9B8;
    self->unk_0x68 = lbl_8053F9BC;
    self->unk_0x6C = lbl_8053F9BC;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = lbl_8053F9B8;
    self->unk_0x84 = lbl_8053F9B8;
    self->unk_0x88 = lbl_8053F9BC;
    self->unk_0x8C = lbl_8053F9BC;
    self->unk_0xB0 = 0x50003;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x80;
    self->unk_0x194 = 1;
    self->unk_0x2A8 = self->unk_0x90;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F9C4;
    self->unk_0x258 = lbl_8053F9C4;
    fn_801D2608(&self->mAnim, lbl_8053A170, 1);
    fn_801D22DC(&self->mAnim, 0, 2, 0);

    box = getLayerBox(self->mLayer);
    Vec3f_set(&self->mPos, lbl_8053F9DC * (box->left + box->right), lbl_8053F9DC * (box->top + box->bottom), lbl_8053F9C4);
}
