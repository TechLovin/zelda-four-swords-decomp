// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

#pragma cplusplus on
struct UnkActor_8034821C {
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 isSwitchOn();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mSetSwitch;  // set once the animation is done
    /* 0x23C */ s32 mHideSwitch; // type 1 isn't drawn while it is set
    /* 0x240 */ s32 mFrame;
    /* 0x244 */ s32 mDirection;  // type 2: 1 forward, -1 backward, 0 stopped
    /* 0x248 */ u8 unk_0x248;    // type 2: sound 3 was played
};
#pragma cplusplus reset

typedef struct UnkActor_8034821C UnkActor_8034821C;

typedef struct UnkModel_8034821C {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ void* mModel;
    /* 0x10 */ u8 unk_0x10[0x4];
    /* 0x14 */ f32 mRatio;
    /* 0x18 */ u8 unk_0x18[0x4];
    /* 0x1C */ u8 mIsShown;
} UnkModel_8034821C; // size 0x20

/* the object fn_8019169C resets */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x2E0];
    /* 0x2E0 */ UnkModel_8034821C unk_0x2E0;
    /* 0x300 */ UnkModel_8034821C unk_0x300;
    /* 0x320 */ UnkModel_8034821C unk_0x320;
} UnkStruct_801902C0;

extern const f32 lbl_80542470; /* 120.0f */
extern const f32 lbl_80542474;

UnkStruct_801902C0* fn_801902C0(void);
void fn_801F0D20(UnkActor_8034821C* actor, u32 soundId);
void fn_801F0E34(UnkActor_8034821C* actor, u32 soundId, s32 arg2);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 index);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
u8 fn_802DEBA0(void);

static inline void UnkModel_8034821C_show(UnkModel_8034821C* self, const Vec3f* pos, f32 ratio) {
    if (self->mModel != NULL && !self->mIsShown) {
        self->mIsShown = TRUE;
        self->mPos.x = pos->x;
        self->mPos.y = pos->y;
        self->mPos.z = pos->z;
        self->mRatio = ratio;
    }
}

#pragma cplusplus on
extern "C" void fn_8034821C(UnkActor_8034821C* self) {
    switch (self->mState) {
        case 0:
            if (self->isSwitchOn() == TRUE) {
                self->mFrame = 0;
                self->mState = 1;
                switch (self->mType) {
                    case 0:
                        if (!fn_802DEBA0()) {
                            fn_801F0E34(self, 0x30043, 0);
                        }
                        break;
                    case 1:
                        if (!fn_802DEBA0()) {
                            fn_801F0E34(self, 0x30044, 0);
                        }
                        break;
                }
            }
            break;
        case 1:
            switch (self->mType) {
                case 0:
                    if (self->mFrame >= 120) {
                        if (!fn_802D800C(fn_802D6A9C(), self->mSetSwitch)) {
                            fn_802D8050(fn_802D6A9C(), self->mSetSwitch, 1, 0xFF);
                        }
                        self->mFrame = 120;
                    }
                    if (self->mFrame < 120) {
                        self->mFrame++;
                        if (self->mFrame == 120 && !fn_802DEBA0()) {
                            fn_801F0D20(self, 3);
                        }
                    }
                    break;
                case 1:
                    if (self->mFrame >= 30) {
                        if (!fn_802D800C(fn_802D6A9C(), self->mSetSwitch)) {
                            fn_802D8050(fn_802D6A9C(), self->mSetSwitch, 1, 0xFF);
                        }
                        self->mFrame = 30;
                    }
                    if (self->mFrame < 30) {
                        self->mFrame++;
                        if (self->mFrame == 30 && !fn_802DEBA0()) {
                            fn_801F0D20(self, 3);
                        }
                    }
                    break;
                case 2:
                    if (self->isSwitchOn() == TRUE) {
                        if (self->mFrame < 120) {
                            if (self->mDirection != 1) {
                                fn_801F0E34(self, 0x30045, 0);
                                self->mDirection = 1;
                            }
                            self->mFrame++;
                            if (self->mFrame >= 60 && !self->unk_0x248) {
                                fn_801F0D20(self, 3);
                                self->unk_0x248 = TRUE;
                            }
                            if (self->mFrame >= 120) {
                                self->mFrame = 120;
                                self->mDirection = 0;
                            }
                        }
                    } else if (self->mFrame > 0) {
                        if (self->mDirection != -1) {
                            fn_801F0E34(self, 0x30046, 0);
                            self->mDirection = -1;
                        }
                        self->mFrame -= 4;
                        if (self->mFrame <= 0) {
                            self->mState = 0;
                            self->mFrame = 0;
                            self->mDirection = 0;
                        }
                    }
                    break;
            }
            break;
    }

    switch (self->mType) {
        case 0: {
            f32 ratio = self->mFrame / lbl_80542470;
            UnkModel_8034821C_show(&fn_801902C0()->unk_0x2E0, &self->mPos, ratio);
            break;
        }
        case 1:
            if (!fn_802D800C(fn_802D6A9C(), self->mHideSwitch)) {
                f32 ratio = self->mFrame / lbl_80542474;
                UnkModel_8034821C_show(&fn_801902C0()->unk_0x300, &self->mPos, ratio);
            }
            break;
        case 2: {
            f32 ratio = self->mFrame / lbl_80542470;
            UnkModel_8034821C_show(&fn_801902C0()->unk_0x320, &self->mPos, ratio);
            break;
        }
    }
}
#pragma cplusplus reset
