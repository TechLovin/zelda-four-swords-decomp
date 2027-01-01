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
