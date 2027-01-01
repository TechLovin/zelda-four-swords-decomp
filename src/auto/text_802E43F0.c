// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

class UnkSoundObject {
public:
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void startSound(const JAISoundID& id);
};

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkModel_801902C0 {
    void show(const Vec3f& pos) {
        if (mModel != 0 && !mIsShown) {
            mIsShown = 1;
            mPos.set(pos);
        }
    }

    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ void* mModel;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ u8 mIsShown;
}; // size 0x1C

struct UnkEntry_801902C0 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C[0x8];
}; // size 0x14

/* the object fn_8019169C resets */
struct UnkStruct_801902C0 {
    void addEntry(const Vec3f& pos) {
        if (mEntryCount < 2) {
            mEntries[mEntryCount].mPos.set(pos);
            mEntryCount++;
        }
    }

    /* 0x000 */ u8 unk_0x000[0x2A8];
    /* 0x2A8 */ UnkModel_801902C0 unk_0x2A8;
    /* 0x2C4 */ UnkModel_801902C0 unk_0x2C4;
    /* 0x2E0 */ u8 unk_0x2E0[0x310];
    /* 0x5F0 */ UnkEntry_801902C0 mEntries[2];
    /* 0x618 */ s32 mEntryCount;
};

struct UnkStruct_8016A3AC {
    /* 0x000 */ u8 unk_0x000[0x1CA];
    /* 0x1CA */ u8 unk_0x1CA;
    /* 0x1CB */ u8 unk_0x1CB[0x4];
    /* 0x1CF */ u8 unk_0x1CF;
    /* 0x1D0 */ u8 unk_0x1D0;
    /* 0x1D1 */ u8 unk_0x1D1;
    /* 0x1D2 */ u8 unk_0x1D2;
    /* 0x1D3 */ u8 unk_0x1D3;
    /* 0x1D4 */ u8 unk_0x1D4[0x4];
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC;
    /* 0x1DD */ u8 unk_0x1DD;
    /* 0x1DE */ u8 unk_0x1DE[0x11];
    /* 0x1EF */ u8 unk_0x1EF;
    /* 0x1F0 */ u8 unk_0x1F0[0x2];
    /* 0x1F2 */ u8 unk_0x1F2;
    /* 0x1F3 */ u8 unk_0x1F3;
    /* 0x1F4 */ u8 unk_0x1F4;
    /* 0x1F5 */ u8 unk_0x1F5;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
};

/* the actor fn_802E484C sets up */
struct UnkClass_802E484C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ UnkSoundObject* mSoundObject;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285;
    /* 0x286 */ u8 unk_0x286;
    /* 0x287 */ u8 unk_0x287;
    /* 0x288 */ u8 unk_0x288;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541200; /* 512.0f */
extern const f32 lbl_80541204; /* 384.0f */

UnkStruct_8016A3AC* fn_8016A3AC(void);
UnkStruct_801902C0* fn_801902C0(void);
}
#pragma cplusplus reset
