// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    Vec2f(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    UnkBox(const Vec2f& min_, const Vec2f& max_) : min(min_), max(max_) {}
    UnkBox(f32 left, f32 top, f32 right, f32 bottom) : min(left, top), max(right, bottom) {}

    bool contains(const Vec3f& pos) const {
        return pos.x >= min.x && pos.y >= min.y && pos.x < max.x && pos.y < max.y;
    }

    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

// same object as in text_80370020.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x264 - 0x244];
    /* 0x264 */ Vec3f mPlayerPos[4];
    /* 0x294 */ u8 unk_0x294[0x398 - 0x294];
    /* 0x398 */ u8 unk_0x398;
    /* 0x39C */ s32 unk_0x39C; // player index
};

extern "C" {
extern void* lbl_8053AD70;
extern void* lbl_8053AF80;
extern const f32 lbl_80542DEC; // 1624.0f
extern const f32 lbl_80542E18; // 2208.0f
extern const f32 lbl_80542E1C;
extern const f32 lbl_80542E20;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void);
void fn_8022CA6C(s32 index, s32 arg1, u8 arg2);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80230AD4(s32 player);
void fn_80230C6C(s32 player);
u8 fn_8023ED8C(s32 player);
void fn_80370020(UnkActor* self);
void fn_803703C8(UnkActor* self);
void fn_803721F4(UnkActor* self);
void fn_8037AE00(void* self);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

static inline bool isInBox(const Vec3f& pos, UnkBox box) {
    return box.contains(pos);
}

extern "C" void fn_8037100C(UnkActor* self) {
    fn_803703C8(self);
    fn_803721F4(self);
    fn_80370020(self);

    UnkBox box(Vec2f(lbl_80542E18, lbl_80542DEC), Vec2f(lbl_80542E1C, lbl_80542E20));
    if (!box.contains(self->mPlayerPos[self->unk_0x39C])) {
        return;
    }

    for (s32 i = 0; i < 4; i++) {
        if (!fn_802300EC(i)) {
            return;
        }
    }

    if (self->unk_0x398 == 1) {
        for (s32 i = 0; i < 4; i++) {
            if (fn_8023ED8C(i)) {
                fn_80230C6C(i);
            }
        }
        fn_8022CA6C(0, 0, 0);
        if (fn_80230AD4(self->unk_0x39C)) {
            for (s32 i = 0; i < 4; i++) {
                if (!fn_80230188(i) && fn_802300EC(i)) {
                    fn_80230AD4(i);
                }
            }
            self->unk_0x230 = 4;
            fn_8037AE00(lbl_8053AD70);
            fn_80119998(fn_80119DD0(), 60, 0, 2, 0, 0, 10, 0);
            self->unk_0x240 = 70;
            fn_80458FF0(lbl_8053AF80, 0x01000007, 0, 0);
        }
    }
}
