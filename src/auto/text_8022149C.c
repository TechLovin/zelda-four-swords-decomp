// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

/* Initialized by fn_802217C8 */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ u8 unk_0x044[0x60 - 0x44];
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
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98; /* animation index */
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x9C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x254 - 0x250];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 mDirection;
    /* 0x2AC */ u8 unk_0x2AC[0x4];
    /* 0x2B0 */ Vec2f unk_0x2B0;
} UnkActor;

extern const f32 lbl_8053FE74; /* 1.0f */
extern const f32 lbl_8053FE78; /* 0.0f */
extern const f32 lbl_8053FE84;
extern const f32 lbl_8053FE88;

UnkScene* fn_802D6A9C(void);
u16 fn_801F6874(s32 direction); /* direction to angle */
/* where the line from pos along angle leaves the box, pushed out by margin */
void fn_801CBB98(const UnkBox* box, const Vec3f* pos, s16 angle, Vec2f* result, f32 margin);
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F3604(UnkActor* self);

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }
    return box;
}

/* Same code as fn_80221670 */
static inline void UnkActor_findTarget(UnkActor* self) {
    const Vec3f* pos = &self->mPos;
    const UnkBox* box = getLayerBox(self->mLayer);

    fn_801CBB98(box, pos, fn_801F6874(self->mDirection), &self->unk_0x2B0, lbl_8053FE88);
}

void fn_8022149C(UnkActor* self, s32 state) {
    switch (state) {
        case 0:
        case 1:
            fn_801F3604(self);
            self->unk_0x60 = lbl_8053FE74;
            self->unk_0x64 = lbl_8053FE74;
            self->unk_0x68 = lbl_8053FE84;
            self->unk_0x6C = lbl_8053FE84;
            self->unk_0x70 = self->unk_0x60;
            self->unk_0x74 = self->unk_0x64;
            self->unk_0x78 = self->unk_0x68;
            self->unk_0x7C = self->unk_0x6C;
            self->unk_0x80 = lbl_8053FE74;
            self->unk_0x84 = lbl_8053FE74;
            self->unk_0x88 = lbl_8053FE84;
            self->unk_0x8C = lbl_8053FE84;
            self->unk_0x254 = lbl_8053FE78;
            self->unk_0x258 = lbl_8053FE78;
            self->unk_0x3C = lbl_8053FE78;
            self->unk_0x40 = lbl_8053FE78;
            fn_801D22DC(&self->mAnim, self->unk_0x98, 0, 0);
            if (state == 0) {
                fn_801F0E34(self, 0x40037, 0);
            } else if (state == 1) {
                fn_801F0E34(self, 0x4004A, 0);
            }
            break;
        case 2:
            fn_801F3604(self);
            self->unk_0x60 = lbl_8053FE74;
            self->unk_0x64 = lbl_8053FE74;
            self->unk_0x68 = lbl_8053FE84;
            self->unk_0x6C = lbl_8053FE84;
            self->unk_0x70 = self->unk_0x60;
            self->unk_0x74 = self->unk_0x64;
            self->unk_0x78 = self->unk_0x68;
            self->unk_0x7C = self->unk_0x6C;
            self->unk_0x80 = lbl_8053FE74;
            self->unk_0x84 = lbl_8053FE74;
            self->unk_0x88 = lbl_8053FE84;
            self->unk_0x8C = lbl_8053FE84;
            self->unk_0x254 = lbl_8053FE78;
            self->unk_0x258 = lbl_8053FE78;
            self->unk_0x3C = lbl_8053FE78;
            self->unk_0x40 = lbl_8053FE78;
            UnkActor_findTarget(self);
            self->unk_0x98 = self->mDirection;
            fn_801D22A0(&self->mAnim, self->unk_0x98, 0);
            break;
    }
    self->unk_0x24C = 0;
    self->mState = state;
}
