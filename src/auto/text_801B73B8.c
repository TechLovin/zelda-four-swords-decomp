// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_801B73B8 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ Vec3f unk_0x264[4]; /* the players' positions */
    /* 0x294 */ void* unk_0x294[4];
} UnkActor_801B73B8;

extern u8 lbl_8053AC00;
extern const f32 lbl_8053EAE0;
extern const f32 lbl_8053EAE4;
extern const f32 lbl_8053EAE8;
extern const f32 lbl_8053EAEC;

void* fn_80119DD0(void);
void fn_80119468(void* self, s32 arg1, s32 arg2);
u8 fn_801B7550(void);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8023EE28(s32 index);

void fn_801B73B8(UnkActor_801B73B8* self) {
    s32 i;

    self->unk_0x60 = lbl_8053EAE0;
    self->unk_0x64 = lbl_8053EAE0;
    self->unk_0x68 = lbl_8053EAE4;
    self->unk_0x6C = lbl_8053EAE4;
    self->unk_0x25C = fn_801B7550();
    self->unk_0x260 = self->unk_0x25C;
    self->unk_0x60 = lbl_8053EAE8;
    self->unk_0x64 = lbl_8053EAE8;
    self->unk_0x68 = lbl_8053EAEC;
    self->unk_0x6C = lbl_8053EAEC;
    self->unk_0x80 = lbl_8053EAE8;
    self->unk_0x84 = lbl_8053EAE8;
    self->unk_0x88 = lbl_8053EAEC;
    self->unk_0x8C = lbl_8053EAEC;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    for (i = 0; i < 4; i++) {
        Vec3f* pos = fn_8023E724(i);
        self->unk_0x264[i].x = pos->x;
        self->unk_0x264[i].y = pos->y;
        self->unk_0x264[i].z = pos->z;
    }
    self->unk_0x250 = self->mParams & 0xF;
    self->unk_0x254 = (self->mParams >> 4) & 0xF;
    self->unk_0x24C = (self->mParams >> 8) & 0xF;
    self->unk_0x258 = (self->mParams >> 12) & 0xF;
    if (self->unk_0x258 > 10) {
        self->unk_0x258 = 0;
    }
    lbl_8053AC00 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x294[i] = NULL;
    }
    if (self->unk_0x24C == 0) {
        self->unk_0x230 = 0;
    } else {
        fn_80119468(fn_80119DD0(), 0, 0);
        for (i = 0; i < 4; i++) {
            fn_8023EE28(i);
        }
        self->unk_0x230 = 6;
    }
}
