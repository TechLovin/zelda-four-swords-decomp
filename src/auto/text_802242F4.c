// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x17E];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x11];
    /* 0x1A8 */ u8 unk_0x1A8;
} UnkActor;

extern const f32 lbl_8053FF40;
extern const f32 lbl_8053FF44;

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

void fn_801A3C50(UnkActor* self, s32 player);
void fn_801F31C4(UnkActor* actor, Rect* rect);
s32 fn_8023A7BC(Rect* rect, s32 layer, Vec2f* outPos);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);

s32 fn_802242F4(UnkActor* self) {
    s32 layer;
    s32 result = 0;
    s32 player;
    Rect rect;
    Vec2f pos;

    if (self->unk_0x1A8 != 0 && self->unk_0x196 == 0) {
        fn_801F31C4(self, &rect);
        if (rect.right - rect.left > lbl_8053FF40 && rect.bottom - rect.top > lbl_8053FF40) {
            player = fn_8023A7BC(&rect, self->mLayer, &pos);
            if (player >= 0 && player < 4) {
                layer = self->mLayer;
                if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 ||
                    !(fabsf(self->mPos.z - fn_8023E724(player)->z) > lbl_8053FF44)) {
                    fn_801A3C50(self, player);
                    result = 1;
                }
            }
        }
    }
    return result;
}
