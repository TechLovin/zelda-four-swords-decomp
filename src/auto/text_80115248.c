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
struct JPABaseEmitter;

/* An animation is a list of these, ended by a negative frame. */
struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
};

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x90 - 0x30];
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x238 - 0x94];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mFlag;
    /* 0x248 */ u8 unk_0x248[0x260 - 0x248];
    /* 0x260 */ void* unk_0x260;        /* resource lbl_80539F00 */
    /* 0x264 */ u8 anim[0x2D0 - 0x264]; /* AnimPlayer, size unknown */
    /* 0x2D0 */ JPABaseEmitter* mEmitters[5];
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_80539F00;
extern const AnimFrame* lbl_8049D820[7];
extern const u16 lbl_804648E8[5]; /* effect ids */
extern const s32 lbl_804648F4[5];
extern const f32 lbl_8053C67C; /* 32.0f */
extern const f32 lbl_8053C684; /* 48.0f */
extern const f32 lbl_8053C690; /* 1.0f */
extern const f32 lbl_8053C698; /* 80.0f */
extern const f32 lbl_8053C69C; /* 0.0f */

void fn_8010DF98(Actor* self);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80115248(Actor* self) {
    s32 i;

    fn_8010DF98(self);
    self->unk_0x238 = self->mParams & 0xFF;
    self->mFlag = (self->mParams >> 22) & 0x1F;
    self->unk_0x260 = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80539F00);
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049D820, 7);
    switch (self->unk_0x238) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            fn_801D22DC((AnimPlayer*)self->anim, 4, 2, 0);
            break;
        case 6:
        default:
            fn_801D22DC((AnimPlayer*)self->anim, 6, 2, 0);
            break;
    }
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C69C);
    self->mPos.y -= lbl_8053C67C;

    Vec3f topLeft(self->unk_0x024.x - lbl_8053C698, self->unk_0x024.y - lbl_8053C684, lbl_8053C69C);
    Vec3f topRight(self->unk_0x024.x + lbl_8053C698, self->unk_0x024.y - lbl_8053C684, lbl_8053C69C);
    Vec3f bottomLeft(self->unk_0x024.x - lbl_8053C698, self->unk_0x024.y + lbl_8053C684, lbl_8053C69C);
    Vec3f bottomRight(self->unk_0x024.x + lbl_8053C698, self->unk_0x024.y + lbl_8053C684, lbl_8053C69C);
    Vec3f pos[5] = { self->mPos, topLeft, topRight, bottomLeft, bottomRight };

    for (i = 0; i < 5; i++) {
        self->mEmitters[i] = fn_8013CC50(self->mLayer, &pos[i], lbl_804648E8[i], 0, lbl_804648F4[i], NULL, NULL, 1, lbl_8053C690);
    }
    fn_802D7440(fn_802D6A9C(), 0);
}
#pragma cplusplus reset
