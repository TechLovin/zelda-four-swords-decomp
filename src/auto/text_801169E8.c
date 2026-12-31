// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

struct AnimPlayer;

/* An animation is a list of these, ended by a negative frame. */
struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Actor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x11D - 0x48];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x238 - 0x11E];
    /* 0x238 */ u8 anim[0x270 - 0x238];  /* AnimPlayer */
    /* 0x270 */ u8 anim2[0x308 - 0x270]; /* AnimPlayer, size unknown */
    /* 0x308 */ Vec3f unk_0x308;         /* starting position */
    /* 0x314 */ u8 unk_0x314[0x31C - 0x314];
    /* 0x31C */ void* unk_0x31C[4]; /* textures lbl_8049D930 */
    /* 0x32C */ void* unk_0x32C;    /* texture lbl_80464A14 */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_8049D930[4];
extern const char lbl_80464A14[]; /* "kk_black.bti" */
extern const AnimFrame* lbl_80539F08[1];
extern const f32 lbl_8053C6D0;
extern const f32 lbl_8053C704;

void fn_8010DF98(Actor* self);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801169E8(Actor* self) {
    s32 i;

    fn_8010DF98(self);
    for (i = 0; i < 4; i++) {
        self->unk_0x31C[i] = fn_804032E8('TIMG', lbl_8049D930[i]);
    }
    self->unk_0x32C = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80464A14);
    self->mPos.z = lbl_8053C704;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053C6D0;
    self->unk_0x11D = 0;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539F08, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C6D0);
    fn_801D2608((AnimPlayer*)self->anim2, lbl_80539F08, 1);
    fn_801D22DC((AnimPlayer*)self->anim2, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim2, lbl_8053C6D0);
    Vec3f_copy(&self->unk_0x308, &self->mPos);
}
#pragma cplusplus reset
