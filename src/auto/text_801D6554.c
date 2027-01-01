// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct AnimFrame AnimFrame;

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
}; // size 0x38

struct Vec2f {
    void set(f32 _x, f32 _y) {
        x = _x;
        y = _y;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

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
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0xA4 - 0x7F];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkStruct_801EBA14;
struct UnkStruct_801EB950;
struct UnkActor;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const AnimFrame* lbl_8053A138[2];
extern const char lbl_804694C0[]; /* "gb_ch_obj_tr_sch5.szs" */
extern const f32 lbl_8053F0C8;    /* 0.0f */
extern const f32 lbl_8053F0D0;    /* 32.0f */
extern const f32 lbl_8053F108;    /* 500.0f */
extern const f32 lbl_8053F13C;    /* 8.0f */
extern const f32 lbl_8053F140;    /* 1.7f */
extern const f32 lbl_8053F144;    /* -32.0f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801E4758(UnkActor* self);
void fn_801E4790(UnkActor* self, u8 unscaled);
void fn_801EB710(UnkStruct_801EB950* self, s32 layer, const Vec3f* pos);
void fn_801EBA14(UnkStruct_801EBA14* self);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_802F9714(void* self, void* src, s32 offset, s32 index, s32 dstOffset, u32 size);
BOOL fn_80304C10(s32 index, const char* fileName, u32 gbaAddress, u8 arg3, s32 id);
}

/* parameters of the effect ring */
struct UnkStruct_801EBA14 {
    UnkStruct_801EBA14() { fn_801EBA14(this); }

    void set(const UnkStruct_801EBA14& other) {
        unk_0x00 = other.unk_0x00;
        unk_0x04 = other.unk_0x04;
        unk_0x08 = other.unk_0x08;
        unk_0x0C = other.unk_0x0C;
        unk_0x10 = other.unk_0x10;
        unk_0x14 = other.unk_0x14;
        unk_0x18 = other.unk_0x18;
        unk_0x1C = other.unk_0x1C;
        unk_0x20 = other.unk_0x20;
        unk_0x24 = other.unk_0x24;
    }

    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ s16 unk_0x24;
}; // size 0x28

/* ring of seven effects around a center one, constructed by fn_801EB950 */
struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ UnkStruct_801EBA14 mParams;
    /* 0x34 */ u8 unk_0x34[0x60 - 0x34];
}; // size 0x60

/* Same object as the one constructed in text_801D686C.c. */
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ u8 unk_0x060[0x90 - 0x60];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x196 - 0x118];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x230 - 0x197];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x464 - 0x2A8];
    /* 0x464 */ UnkStruct_801EB950 mEffectRing;
    /* 0x4C4 */ u8 unk_0x4C4[0x5B8 - 0x4C4];
    /* 0x5B8 */ s32 unk_0x5B8;
    /* 0x5BC */ Vec2f unk_0x5BC;
    /* 0x5C4 */ u8 unk_0x5C4[0x5CC - 0x5C4];
    /* 0x5CC */ u8 unk_0x5CC; /* bombs needed for state 6 */
    /* 0x5CD */ u8 unk_0x5CD[0x5D8 - 0x5CD];
    /* 0x5D8 */ s32 unk_0x5D8; /* layer */
    /* 0x5DC */ s32 unk_0x5DC;
    /* 0x5E0 */ Vec2f unk_0x5E0; /* left, top */
    /* 0x5E8 */ u8 unk_0x5E8;    /* width, in units of 16 */
    /* 0x5E9 */ u8 unk_0x5E9;    /* height, in units of 16 */
    /* 0x5EC */ Vec2f unk_0x5EC;
    /* 0x5F4 */ Vec2f unk_0x5F4;
    /* 0x5FC */ u8 unk_0x5FC[0x60C - 0x5FC];
    /* 0x60C */ Vec3f unk_0x60C; /* spawn position */
}; // size 0x618
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801D6554(UnkActor* self) {
    fn_801D0ED0(self);

    self->unk_0x5DC = self->unk_0x90 & 0xF;
    if (self->unk_0x5DC != 0) {
        self->unk_0x5DC += 7;
    }
    self->unk_0x5E0.set(lbl_8053F13C + ((self->unk_0x90 >> 24) & 0x3F) * 8,
                        lbl_8053F13C + ((self->unk_0x90 >> 16) & 0x3F) * 8);
    self->unk_0x5E8 = (self->unk_0x90 >> 10) & 0x3F;
    self->unk_0x5E9 = (self->unk_0x90 >> 4) & 0x3F;
    fn_801E4790(self, FALSE);
    fn_801E4758(self);

    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x320;
    self->unk_0x114 = 2;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x196 = 1;
    self->mScale.x = lbl_8053F140;
    self->mScale.y = lbl_8053F140;
    self->mScale.z = lbl_8053F140;
    self->unk_0x60C.x = self->mPos.x;
    self->unk_0x60C.y = self->mPos.y;
    self->unk_0x60C.z = self->mPos.z;
    self->mPos.z = lbl_8053F108;

    UnkStruct_801EBA14 params;
    params.unk_0x00 = 1;
    params.unk_0x04 = 1;
    self->mEffectRing.mParams.set(params);
    fn_801EB710(&self->mEffectRing, self->mLayer, &self->mPos);

    self->unk_0x5D8 = self->mLayer;
    self->unk_0x5B8 = fn_801CD664(4);
    self->unk_0x5BC.x = self->mPos.x;
    self->unk_0x5BC.y = self->mPos.y;
    self->unk_0x5EC.set(lbl_8053F0D0 + (self->unk_0x5E0.x + lbl_8053F13C * self->unk_0x5E8), self->unk_0x5E0.y);
    self->unk_0x5F4.set(self->unk_0x5EC.x, lbl_8053F144 + self->unk_0x5E0.y);
    if (lbl_8053AAF8->unk_0x7E != 0) {
        self->unk_0x5CC = 6;
    } else {
        self->unk_0x5CC = 3;
    }

    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F0C8;
    self->unk_0x258 = lbl_8053F0C8;
    fn_801D2608(&self->mAnim, lbl_8053A138, 2);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    fn_801D1D60(&self->mAnim);
    fn_802D7440(fn_802D6A9C(), 0);

    for (s32 i = 0; i < 4; i++) {
        fn_80304C10(i, lbl_804694C0, 0x06017000, 1, 0);
    }
    void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_804694C0);
    fn_802F9714(lbl_8053AB10->unk_0x20, sch, 0, 0, 0x7000, 0);
}
#pragma cplusplus reset
