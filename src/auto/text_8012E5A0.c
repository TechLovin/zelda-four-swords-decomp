// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEffect UnkEffect;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Built by fn_8012E780. */
typedef struct UnkActor_8012E5A0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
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
    /* 0x090 */ u8 unk_0x090[0xB0 - 0x90];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0xF8 - 0xC0];
    /* 0x0F8 */ s32 unk_0x0F8;
    /* 0x0FC */ u8 unk_0x0FC[0x108 - 0xFC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x1A4 - 0x10C];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x23C - 0x1A8];
    /* 0x23C */ void* mTimg;
    /* 0x240 */ UnkEffect* unk_0x240;
    /* 0x244 */ UnkEffect* unk_0x244;
} UnkActor_8012E5A0;

extern const char* lbl_80539F40; /* texture name */
extern const f32 lbl_8053CC3C; /* 1.0f */
extern const f32 lbl_8053CC50;
extern const f32 lbl_8053CC58;
extern const f32 lbl_8053CC5C;
extern const f32 lbl_8053CC60;

void fn_801F5938(UnkActor_8012E5A0* self);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_8012E5A0(UnkActor_8012E5A0* self) {
    fn_801F5938(self);
    self->unk_0x060 = lbl_8053CC58;
    self->unk_0x064 = lbl_8053CC5C;
    self->unk_0x068 = lbl_8053CC60;
    self->unk_0x06C = lbl_8053CC50;
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = self->unk_0x060;
    self->unk_0x084 = self->unk_0x064;
    self->unk_0x088 = self->unk_0x068;
    self->unk_0x08C = self->unk_0x06C;
    self->unk_0x108 = 1000;
    self->unk_0x0B8 = 1;
    self->unk_0x0F8 = 2;
    self->unk_0x0BC = 3;
    self->unk_0x1A4 = 1;
    self->unk_0x0B0 = 0x0A040304;
    if (self->mTimg == NULL) {
        self->mTimg = fn_804032E8('TIMG', lbl_80539F40);
    }
    if (self->unk_0x240 == NULL) {
        self->unk_0x240 = fn_8013CC50(self->mLayer, &self->mPos, 0x452, 0, 0, NULL, NULL, 1, lbl_8053CC3C);
    }
    if (self->unk_0x244 == NULL) {
        self->unk_0x244 = fn_8013CC50(self->mLayer, &self->mPos, 0x453, 0, 0, NULL, NULL, 1, lbl_8053CC3C);
    }
}
