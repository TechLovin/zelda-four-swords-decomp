// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor_80213AAC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x60 - 0x30];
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
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor_80213AAC;

extern const AnimFrame* lbl_804A6330[4];
extern const f32 lbl_8053FB48; /* 1.0f */
extern const f32 lbl_8053FB54;
extern const f32 lbl_8053FB58;
extern const f32 lbl_8053FB5C;
extern const f32 lbl_8053FB60;
extern const f32 lbl_8053FB78;

void fn_801D0ED0(UnkActor_80213AAC* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_80213AAC(UnkActor_80213AAC* self) {
    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053FB48;
    self->unk_0x64 = lbl_8053FB48;
    self->unk_0x68 = lbl_8053FB58;
    self->unk_0x6C = lbl_8053FB58;
    self->unk_0x70 = lbl_8053FB60;
    self->unk_0x74 = lbl_8053FB60;
    self->unk_0x78 = lbl_8053FB5C;
    self->unk_0x7C = lbl_8053FB5C;
    self->unk_0x80 = lbl_8053FB48;
    self->unk_0x84 = lbl_8053FB48;
    self->unk_0x88 = lbl_8053FB58;
    self->unk_0x8C = lbl_8053FB58;
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x80;
    self->mPos.y -= lbl_8053FB78;
    self->unk_0x24.x = self->mPos.x;
    self->unk_0x24.y = self->mPos.y;
    self->unk_0x24.z = self->mPos.z;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FB54;
    self->unk_0x258 = lbl_8053FB54;
    fn_801D2608(&self->mAnim, lbl_804A6330, 4);
    fn_801D22DC(&self->mAnim, 1, 2, 0);
}
