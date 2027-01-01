// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_804CE640 {
    /* 0x00 */ u16 unk_0x00; // flags
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x118];
} UnkStruct_804CE640; // size 0x120

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; // set by fn_8021DFAC
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of state 8
    /* 0x254 */ u8 unk_0x254[0x2A8 - 0x254];
    /* 0x2A8 */ s32 mMessage;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 mRange; // in units of 16
    /* 0x2AE */ u8 unk_0x2AE[0x2B0 - 0x2AE];
    /* 0x2B0 */ s32 mSwitchId;
    /* 0x2B4 */ s32 mPlayerIndex; // negative = none
} UnkActor;

extern const f32 lbl_8053FD58; /* 0.0f */
extern const f32 lbl_8053FD64; /* 350.0f */
extern const f32 lbl_8053FD8C; /* 16.0f */
extern const f32 lbl_8053FD90; /* -10.0f */

s32 fn_801CCE3C(const Vec3f* pos, s32 layer);
s32 fn_801D05F8(UnkActor* self, const Vec3f* pos, f32 range); /* closest player, -1 if none */
void fn_8021DFAC(UnkActor* self, s32 state);
void fn_8021E4F8(UnkActor* self);
UnkStruct_804CE640* fn_8021F064(void); /* returns the single instance */
u8 fn_8021F094(UnkStruct_804CE640* self);
s32 fn_8022FD8C(s32 id);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
u8 fn_80384C58(s32 player, s32 id);
u8 fn_803865B8(s32 player);
u8 fn_8038C678(s32 player, s32 message, s32 id, s32 layer, Vec3f* pos, s32 flags);

static inline u8 isSwitchOn(s32 switchId) {
    u8 result = FALSE;

    if (switchId != 0) {
        if (fn_802D800C(fn_802D6A9C(), switchId)) {
            result = TRUE;
        }
    } else {
        result = TRUE;
    }
    return result;
}

void fn_8021DC44(UnkActor* self) {
    Vec3f pos;

    switch (self->mState) {
        case 0:
            if (self->mTimer >= 5) {
                fn_8021DFAC(self, 1);
            }
            break;
        case 1:
            if (self->mTimer >= 45) {
                fn_8021DFAC(self, 2);
            }
            break;
        case 2:
            if (self->mTimer >= 45) {
                self->mPlayerIndex = fn_801CCE3C(&self->mPos, self->mLayer);
                if (self->mPlayerIndex < 0) {
                    self->mPlayerIndex = 0;
                }
                fn_8021DFAC(self, 5);
            }
            break;
        case 3:
            self->mPlayerIndex = fn_801D05F8(self, &self->mPos, lbl_8053FD8C * self->mRange);
            if (self->mPlayerIndex >= 0 && isSwitchOn(self->mSwitchId) && fn_8023077C()) {
                fn_8021DFAC(self, 4);
            }
            break;
        case 4:
            if (self->mTimer >= 120) {
                fn_8021DFAC(self, 5);
            } else {
                fn_8021E4F8(self);
            }
            break;
        case 5:
            if (self->mFlags & 0x2000) {
                if (!(self->mFlags & 0x4000) || fn_8021F094(fn_8021F064())) {
                    fn_8022FE80(self->mPlayerIndex, self->mLayer, self->mId, 0, 0);
                    if (self->mPlayerIndex == fn_8022FD8C(self->mId)) {
                        pos.x = lbl_8053FD58;
                        pos.y = lbl_8053FD90;
                        pos.z = lbl_8053FD58;
                        if (fn_8038C678(self->mPlayerIndex, self->mMessage, self->mId, self->mLayer, &pos, 0x4002)) {
                            if (self->mFlags & 0x4000) {
                                fn_8021F064()->unk_0x00 |= 1;
                            } else {
                                fn_8021DFAC(self, 6);
                            }
                        }
                    }
                }
            }
            break;
        case 6:
            if (self->mFlags & 0x2000) {
                fn_8022FE80(self->mPlayerIndex, self->mLayer, self->mId, 0, 0);
                if (fn_803865B8(self->mPlayerIndex) && fn_80384C58(self->mPlayerIndex, self->mId)) {
                    if (self->mFlags & 0x4000) {
                        fn_8021F064()->unk_0x00 |= 2;
                    } else if (self->mFlags & 0x8000) {
                        fn_8021DFAC(self, 10);
                    } else {
                        fn_8021DFAC(self, 7);
                    }
                }
            }
            break;
        case 7:
            if (self->mTimer >= 120) {
                fn_8021DFAC(self, 3);
            } else {
                fn_8021E4F8(self);
            }
            break;
        case 10:
            if (self->mTimer >= 240) {
                fn_8021DFAC(self, 3);
            } else if (self->mTimer == 120) {
                if (!(self->mFlags & 0x40000) && (self->mFlags & 0x2000)) {
                    fn_80230534(0);
                    self->mFlags |= 0x40000;
                }
            }
            break;
        case 8:
            if (self->mTimer >= self->unk_0x250) {
                fn_8021DFAC(self, 9);
            }
            break;
        case 9:
            if (self->mPos.z >= lbl_8053FD64) {
                fn_8021DFAC(self, 3);
            }
            break;
    }
}
