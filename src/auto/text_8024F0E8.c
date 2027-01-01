// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; /* size = 0xC */

class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; /* size = 0x4 */

class UnkSoundObject {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unk_vt_0x08();
    /* 0x0C */ virtual void unk_vt_0x0C();
    /* 0x10 */ virtual void unk_vt_0x10();
    /* 0x14 */ virtual void startSound(JAISoundID id);
    /* 0x0C */ u8 unk_0x0C[0x44 - 0xC];
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 unk_0x45;
};

struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x11EC - 0x3B8];
    /* 0x11EC */ s32 unk_0x11EC; /* controller index */
    /* 0x11F0 */ u8 unk_0x11F0[0x1250 - 0x11F0];
    /* 0x1250 */ UnkSoundObject* unk_0x1250;
    /* 0x1254 */ UnkSoundObject* unk_0x1254;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x82 - 0x50];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
};

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ s32 unk_0x54;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30; /* global instance */

u8 fn_8022B244(void);
u8 fn_8022BC38(s32 index, s32 layer, const Vec3f* pos);
UnkScene* fn_802D6A9C(void);
u8 fn_802D7804(UnkScene* scene, s32 layer, u16 mask);
s32 fn_802D7948(UnkScene* scene);
void fn_803037D4(s32 index, u32 value);
u8 fn_8030381C(s32 index);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
}

static inline BOOL isBelowSceneLimit(UnkPlayer* self) {
    UnkScene* scene = fn_802D6A9C();

    return self->mLayer < scene->unk_0x54;
}
