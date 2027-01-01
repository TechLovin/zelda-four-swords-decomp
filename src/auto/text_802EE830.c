// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_802EE830 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ s16 unk_0x10;
    /* 0x12 */ u8 unk_0x12;
} UnkStruct_802EE830;

#pragma cplusplus on

struct UnkActor {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x2];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ void* mEffect;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254; /* index of the texture */
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ Vec3f unk_0x268;
    /* 0x274 */ u8 unk_0x274;
    /* 0x275 */ u8 unk_0x275;
    /* 0x276 */ u8 unk_0x276;
    /* 0x277 */ u8 unk_0x277;
    /* 0x278 */ u8 unk_0x278;
    /* 0x279 */ u8 unk_0x279;
    /* 0x27C */ UnkStruct_802EE830 unk_0x27C[4];
    /* 0x2CC */ void* mTimg;
};

extern const char* lbl_804AA330[4]; /* texture names */
extern const f32 lbl_80541400;
extern const f32 lbl_80541404;
extern const f32 lbl_80541418;

extern "C" {
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_802EE830(UnkActor* self);
}

static inline void UnkStruct_802EE830_init(UnkStruct_802EE830* self) {
    self->unk_0x00 = lbl_80541400;
    self->unk_0x04 = lbl_80541400;
    self->unk_0x08 = lbl_80541400;
    self->unk_0x0C = lbl_80541400;
    self->unk_0x10 = 0;
    self->unk_0x12 = 0;
}

void fn_802EE830(UnkActor* self) {
    self->mEffect = NULL;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->mPos.x = (s32)self->mPos.x / 16 * 16 + 8;
    self->unk_0x24C = 0;
    self->unk_0x254 = (self->unk_0x90 >> 17) & 3;
    self->unk_0x250 = 0;
    self->unk_0x258 = (self->unk_0x90 >> 12) & 0x1F;
    self->unk_0x25C = (self->unk_0x90 >> 7) & 0x1F;
    self->unk_0x276 = 0;
    self->unk_0x277 = 0;
    self->unk_0x278 = 0;
    self->unk_0x268.x = self->mPos.x;
    self->unk_0x268.y = self->mPos.y;
    self->unk_0x268.z = self->mPos.z;
    self->unk_0x268.y -= lbl_80541404;
    self->unk_0x260 = -1;
    self->unk_0x264 = -1;
    self->unk_0x275 = 0xFF;
    self->unk_0x279 = 0;
    if (self->unkVirtual_0x34() == TRUE) {
        self->unk_0x11C = 0;
        self->mTimg = NULL;
        self->unk_0x24C = 16;
    } else {
        self->mTimg = fn_804032E8('TIMG', lbl_804AA330[self->unk_0x254]);
        self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x4E, 0, 0, NULL, NULL, 1, lbl_80541418);
    }
    UnkStruct_802EE830_init(&self->unk_0x27C[0]);
    UnkStruct_802EE830_init(&self->unk_0x27C[1]);
    UnkStruct_802EE830_init(&self->unk_0x27C[2]);
    UnkStruct_802EE830_init(&self->unk_0x27C[3]);
    self->unk_0x11F = 1;
}
