// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* the actor's constant tables (from 0x80474C38), same as in text_803683AC.c (probably one original file) */
const char lbl_80474C38[] = "kk_black.bti";
const s32 lbl_80474C48[8] = { 0x199, 0x1E7, 0x17F, 0x201, 0x1CD, 0x1B3, 0x21B, 0x21B };
const s32 lbl_80474C68[9] = { 0x837, 0x838, 0x839, 0x83B, 0x83C, 0x83D, 0x83E, 0x83F, 0x849 };
const s32 sAnimStartFrames[3] = { 0, 201, 401 };
const s32 sAnimEndFrames[3] = { 200, 400, 600 };
const s16 lbl_80474CA4[6] = { -0x1555, 0x1555, 0x4000, 0x6AAB, -0x6AAB, 0 }; /* angles of the parts */
const s32 lbl_80474CB0[5] = { 30, 55, 10, 45, 60 };
const s32 sModelIndices[7] = { 1, 4, 0, 5, 3, 2, 6 };
const u16 lbl_80474CE0[5] = { 0x105, 0x106, 0x107, 0x108, 0x109 }; /* effect ids */
const s32 lbl_80474CEC[5] = { 2, 0, 0, 0, 0 };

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

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct Vec3f {
    Vec3f() {}
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f& operator=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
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
    /* 0x094 */ u8 unk_0x094[0x1A0 - 0x94];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x23C - 0x1A4];
    /* 0x23C */ s32 mType;
    /* 0x240 */ s32 mState;
    /* 0x244 */ u8 unk_0x244[0x248 - 0x244];
    /* 0x248 */ s32 mFlag;
    /* 0x24C */ u8 unk_0x24C[0x268 - 0x24C];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x2A8 - 0x26C];
    /* 0x2A8 */ Vec3f mPartPos[6];
    /* 0x2F0 */ u8 unk_0x2F0[0x2F4 - 0x2F0];
    /* 0x2F4 */ Actor* unk_0x2F4; /* the 'GOL2' actor */
    /* 0x2F8 */ u8 unk_0x2F8[0x310 - 0x2F8];
    /* 0x310 */ void* unk_0x310;        /* resource lbl_8053A1C8 */
    /* 0x314 */ u8 unk_0x314[0x318 - 0x314];
    /* 0x318 */ u8 anim[0x384 - 0x318]; /* AnimPlayer, size unknown */
    /* 0x384 */ JPABaseEmitter* mEmitters[5];
};

struct ActorManager {
    s32 getCount() const { return mCount; }
    Actor* getActor(s32 index) const { return mActors[index]; }

    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Actor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_8053A1C8;
extern const AnimFrame* lbl_8053A1C0[2];
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_80542C58; /* 1.0f */
extern const f32 lbl_80542C6C; /* 0.0f */
extern const f32 lbl_80542C84;
extern const f32 lbl_80542C9C;
extern const f32 lbl_80542CBC;
extern const f32 lbl_80542CD0;
extern const f32 lbl_80542CD4;

void fn_8010DF98(Actor* self);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801F3668(Actor* self);
ActorManager* fn_801F856C(void);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_8036C3AC(Actor* self);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* the first actor with that name becomes the one in 0x2F4 */
static inline void findTarget(Actor* self, u32 name) {
    s32 i = 0;
    s32 count = fn_801F856C()->getCount();

    for (; i < count; i++) {
        Actor* actor = fn_801F856C()->getActor(i);
        if (actor != NULL && actor->mName == name) {
            self->unk_0x2F4 = actor;
            return;
        }
    }
}

static inline void createEmitters(Actor* self, const Vec3f* pos) {
    for (s32 i = 0; i < 5; i++) {
        self->mEmitters[i] = fn_8013CC50(self->mLayer, &pos[i], lbl_80474CE0[i], 0, lbl_80474CEC[i], NULL, NULL, 1, lbl_80542C58);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8036C3AC(Actor* self) {
    fn_8010DF98(self);
    self->mType = self->mParams & 0x1F;
    self->mFlag = (self->mParams >> 22) & 0x1F;
    if (self->mType != 4 && self->mType != 5) {
        fn_801F3668(self);
        return;
    }
    if (self->mType == 5) {
        self->mState = 0x13;
        self->unk_0x268 = 5;
    } else {
        self->unk_0x268 = 0;
    }
    self->unk_0x310 = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_8053A1C8);
    fn_801D2608((AnimPlayer*)self->anim, lbl_8053A1C0, 2);
    switch (self->mType) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
            break;
        case 6:
        default:
            fn_801D22DC((AnimPlayer*)self->anim, 1, 2, 0);
            break;
    }
    fn_801D1F14((AnimPlayer*)self->anim, lbl_80542C6C);
    self->mPos.y -= lbl_80542C84;

    Vec3f pos[5];
    Vec3f bottomRight;
    Vec3f bottomLeft;
    Vec3f topRight;
    Vec3f topLeft;

    topLeft.set(self->unk_0x024.x - lbl_80542CBC, self->unk_0x024.y - lbl_80542C9C, lbl_80542C6C);
    topRight.set(self->unk_0x024.x + lbl_80542CBC, self->unk_0x024.y - lbl_80542C9C, lbl_80542C6C);
    bottomLeft.set(self->unk_0x024.x - lbl_80542CBC, self->unk_0x024.y + lbl_80542C9C, lbl_80542C6C);
    bottomRight.set(self->unk_0x024.x + lbl_80542CBC, self->unk_0x024.y + lbl_80542C9C, lbl_80542C6C);
    pos[0] = self->mPos;
    pos[1] = topLeft;
    pos[2] = topRight;
    pos[3] = bottomLeft;
    pos[4] = bottomRight;
    createEmitters(self, pos);
    fn_802D7440(fn_802D6A9C(), 0);

    for (s32 i = 0; i < 5; i++) {
        self->mPartPos[i].set(self->mPos.x + lbl_80542CD4 * cosShort(lbl_80474CA4[i]),
                              lbl_80542C84 + (self->mPos.y + lbl_80542CD0 * sinShort(lbl_80474CA4[i])), lbl_80542C6C);
    }
    self->mPartPos[5] = self->mPos;

    ActorManager* manager = fn_801F856C();
    for (s32 i = 0, count = manager->getCount(); i < count; i++) {
        Actor* actor = fn_801F856C()->getActor(i);
        if (actor != NULL && actor->mName == 'GOL2') {
            self->unk_0x2F4 = actor;
            break;
        }
    }
}
#pragma cplusplus reset
