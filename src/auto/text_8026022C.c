// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0xD64 - 0x3E0];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 unk_0xD68;
    /* 0x0D6C */ u32 mActorName;
    /* 0x0D70 */ u8 unk_0xD70[0xD74 - 0xD70];
    /* 0x0D74 */ s32 unk_0xD74;
    /* 0x0D78 */ u8 unk_0xD78[0x1174 - 0xD78];
    /* 0x1174 */ u8 unk_0x1174;
    /* 0x1175 */ u8 unk_0x1175[0x1240 - 0x1175];
    /* 0x1240 */ s32 mState;
};

struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[4]; // per layer, length unknown
};

extern "C" {
extern const f32 lbl_8046B89C[4][3]; // offset in front of the player, by direction
extern const f32 lbl_8046B8CC[4][3]; // the same, second distance
extern const f32 lbl_80540150;       // 0.0f

u8 fn_802265DC(const Vec3f* pos, s32 layer, u8 arg2);
u8 fn_8022B1F8(void);
u8 fn_8022B244(void);
u8 fn_8022BF68(s32 index);
u8 fn_8022C004(s32 index);
s32 fn_802416C4(UnkPlayer* player);
f32 fn_80246F28(UnkPlayer* player); // stick magnitude
u8 fn_8024B24C(UnkPlayer* player);
u8 fn_802517F8(UnkPlayer* player, u8 arg1);
u8 fn_8025190C(UnkPlayer* player, u8 arg1);
u8 fn_8025197C(UnkPlayer* player, u8 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
u8 fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer);
u8 fn_80272B4C(UnkPlayer* player, Vec3f pos);
UnkScene* fn_802D6A9C(void);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* scene, s32 layer) {
    return scene->unk_0x131DF[layer];
}
#pragma cplusplus reset
