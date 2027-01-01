// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
} UnkScene;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3DC - 0x14];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x03F8 */ u8 mFrameTimer;
    /* 0x03F9 */ u8 mFrame;
    /* 0x03FA */ u8 unk_0x3FA[0x3FD - 0x3FA];
    /* 0x03FD */ u8 unk_0x3FD; // kind of walk, from the state before (see fn_802848F0)
    /* 0x03FE */ u8 unk_0x3FE; // frames in this state
    /* 0x03FF */ u8 unk_0x3FF[0x43F - 0x3FF];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440;
    /* 0x0441 */ u8 unk_0x441[0x124D - 0x441];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern s32 lbl_8053A190; /* player index */
extern const f32 lbl_80540380; /* 3.0f */
extern const f32 lbl_805403B0; /* 2.0f */
extern const f32 lbl_80540408;

void fn_80231368(void);
u8 fn_80233EDC(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
u8 fn_80248A24(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 soundId);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025F684(UnkPlayer* player);
void fn_8026152C(UnkPlayer* player, u8 isSlow);
void fn_8027E5BC(UnkPlayer* player, f32 speed);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkRect_contains(const UnkRect* rect, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom) {
        result = TRUE;
    }
    return result;
}
