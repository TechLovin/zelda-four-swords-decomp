// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

/* An animation is a list of these, ended by a negative frame. */
struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
};

struct AnimPlayer;

struct UnkActor_80105A34 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x2F8 - 0x94];
    /* 0x2F8 */ void* mTextures[4];
    /* 0x308 */ u8 unk_0x308[0x354 - 0x308];
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ s32 unk_0x35C;
    /* 0x360 */ u8 unk_0x360[0x364 - 0x360];
    /* 0x364 */ s32 unk_0x364;
    /* 0x368 */ s32 unk_0x368;
    /* 0x36C */ s32 mType;
    /* 0x370 */ u8 unk_0x370[0x374 - 0x370];
    /* 0x374 */ u8 mAnim[1]; /* AnimPlayer, size unknown */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_8049CBB0[3][4]; /* texture names: [type][index] */
extern const AnimFrame* lbl_80539EC0[1];
extern const f32 lbl_8053C228;
extern const f32 lbl_8053C250;
extern const f32 lbl_8053C254;
extern const f32 lbl_8053C258;
extern const f32 lbl_8053C25C;
extern const f32 lbl_8053C260;
extern const f32 lbl_8053C264;
extern const f32 lbl_8053C268;
extern const f32 lbl_8053C26C;

void fn_801F5938(UnkActor_80105A34* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80105A34(UnkActor_80105A34* self) {
    int i;

    fn_801F5938(self);
    self->unk_0x354 = self->mParams & 0xFF;
    self->unk_0x358 = (self->mParams >> 12) & 0x1F;
    self->mType = (self->mParams >> 17) & 0x1F;
    self->unk_0x364 = (self->mParams >> 22) & 0x1F;
    self->unk_0x368 = (self->mParams >> 22) & 0x1F;
    self->unk_0x35C = self->mParams >> 27;
    for (i = 0; i < 4; i++) {
        self->mTextures[i] = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_8049CBB0[self->mType][i]);
    }
    switch (self->mType) {
    case 1:
        self->unk_0x060 = lbl_8053C250;
        self->unk_0x064 = lbl_8053C250;
        self->unk_0x068 = lbl_8053C254;
        self->unk_0x06C = lbl_8053C254;
        break;
    case 2:
        self->unk_0x060 = lbl_8053C258;
        self->unk_0x064 = lbl_8053C25C;
        self->unk_0x068 = lbl_8053C260;
        self->unk_0x06C = lbl_8053C264;
        break;
    case 0:
    default:
        self->unk_0x060 = lbl_8053C268;
        self->unk_0x064 = lbl_8053C268;
        self->unk_0x068 = lbl_8053C26C;
        self->unk_0x06C = lbl_8053C26C;
        break;
    }
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = self->unk_0x060;
    self->unk_0x084 = self->unk_0x064;
    self->unk_0x088 = self->unk_0x068;
    self->unk_0x08C = self->unk_0x06C;
    fn_801D2608((AnimPlayer*)self->mAnim, lbl_80539EC0, 1);
    fn_801D22DC((AnimPlayer*)self->mAnim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->mAnim, lbl_8053C228);
}
#pragma cplusplus reset
