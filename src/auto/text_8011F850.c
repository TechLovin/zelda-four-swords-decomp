// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ s32 unk_0xD0; /* number of particles */
    /* 0xD4 */ u8 unk_0xD4[0xDC - 0xD4];
    /* 0xDC */ s32 unk_0xDC; /* number of child particles */
    /* 0xE0 */ u8 unk_0xE0[0xF4 - 0xE0];
    /* 0xF4 */ u32 mStatus;
};

/* same actor as in text_8011F5C0.c */
class Actor {
public:
    /* 0x08 */ virtual void func_0x08();
    /* 0x0C */ virtual void func_0x0C();
    /* 0x10 */ virtual void func_0x10();
    /* 0x14 */ virtual void func_0x14();
    /* 0x18 */ virtual void func_0x18();
    /* 0x1C */ virtual void func_0x1C();
    /* 0x20 */ virtual void func_0x20();
    /* 0x24 */ virtual void func_0x24();
    /* 0x28 */ virtual void func_0x28();
    /* 0x2C */ virtual void func_0x2C();
    /* 0x30 */ virtual void func_0x30();
    /* 0x34 */ virtual u8 func_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x80 - 0x18];
    /* 0x080 */ Rect unk_0x080; /* relative to mPos */
    /* 0x090 */ u8 unk_0x090[0xD8 - 0x90];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ u8 unk_0x0DC[0x114 - 0xDC];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x198 - 0x118];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mFlag;
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242[0x244 - 0x242];
    /* 0x244 */ JPABaseEmitter* mEmitters[3];
};

extern "C" {
void fn_8011F5C0(Actor* self, s32 state); /* sets the state */
void fn_801F0E34(Actor* self, u32 soundId, s32 arg2);
u8 fn_801F2B7C(Actor* self, s32 arg1, s32 arg2, s32 arg3);
/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(Actor* self, u32 id, u32 excludeId, u32* excludeIds);
void fn_801F5930(Actor* self);
void fn_80230FD0(s32 index, s32 arg1);
void fn_80239914(Rect* rect, s32 layer, s32 id);
}

static inline s32 getParticleNumber(JPABaseEmitter* emitter) {
    return emitter->unk_0xD0 + emitter->unk_0xDC;
}

static inline u8 isEnableDeleteEmitter(JPABaseEmitter* emitter) {
    u8 result = FALSE;
    if ((emitter->mStatus & 8) && getParticleNumber(emitter) == 0) {
        result = TRUE;
    }
    return result;
}

extern "C" void fn_8011F850(Actor* self) {
    fn_801F5930(self);

    Rect rect(self->unk_0x080);
    rect.move(self->mPos.x, self->mPos.y);

    switch (self->mState) {
        case 0:
            fn_801F0E34(self, 0x50010, 0);
            if (self->func_0x34()) {
                if (self->unk_0x240) {
                    fn_8011F5C0(self, 1);
                } else {
                    fn_8011F5C0(self, 3);
                }
            } else {
                if (fn_801F2DB4(self, 'NULL', 'NULL', 0)) {
                    self->unk_0x0D8 = 0;
                }
                u8 players = fn_801F2B7C(self, self->unk_0x114, -1, 10);
                if (players == 0) {
                    fn_80239914(&rect, self->mLayer, self->mId);
                } else {
                    for (s32 i = 0; i < 4; i++) {
                        if (players & (1 << i)) {
                            fn_80230FD0(i, 0x20042);
                        }
                    }
                }
            }
            break;
        case 1:
            if (!self->unk_0x241) {
                fn_8011F5C0(self, 2);
            } else {
                self->mTimer++;
                if (self->mTimer >= 55) {
                    self->mTimer = 0;
                    fn_8011F5C0(self, 2);
                }
            }
            break;
        case 2:
            if (!self->func_0x34()) {
                fn_8011F5C0(self, 0);
            }
            break;
        case 3:
            if (self->unk_0x241) {
                self->mTimer++;
                if (self->mTimer == 55) {
                    fn_801F0E34(self, 0x50011, 0);
                    fn_8011F5C0(self, 4);
                }
            } else if (isEnableDeleteEmitter(self->mEmitters[0])) {
                fn_8011F5C0(self, 4);
            }
            break;
        case 4:
            break;
    }
}
