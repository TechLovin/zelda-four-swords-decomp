// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
}; // size 0xC

/* Class names follow JSystem (inferred) */
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

class JAUSoundObject {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ virtual void func_0x08();
    /* 0x0C */ virtual void func_0x0C();
    /* 0x10 */ virtual void func_0x10();
    /* 0x14 */ virtual void func_0x14(JAISoundID id); // starts a sound
};

struct UnkActor_803AEF08 {
    /* 0x000 */ u8 unk_0x000[0x174];
    /* 0x174 */ JAUSoundObject* unk_0x174[17];
    /* 0x1B8 */ u8 unk_0x1B8[0x244 - 0x1B8];
    /* 0x244 */ Vec3f unk_0x244;
    /* 0x250 */ u8 unk_0x250[0x2F0 - 0x250];
    /* 0x2F0 */ Vec3f unk_0x2F0[17];
    /* 0x3BC */ u8 unk_0x3BC[0x3C0 - 0x3BC];
    /* 0x3C0 */ s32 unk_0x3C0[17]; // sprite ids
    /* 0x404 */ u8 unk_0x404[0x440 - 0x404];
    /* 0x440 */ s32 unk_0x440; // countdown while no slot is selected
    /* 0x444 */ u8 unk_0x444[0x4AC - 0x444];
    /* 0x4AC */ u8 unk_0x4AC[17]; // selected slots
    /* 0x4BD */ u8 unk_0x4BD[0x4C1 - 0x4BD];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2[0x4C4 - 0x4C2];
    /* 0x4C4 */ u8 mFrame;
    /* 0x4C5 */ u8 unk_0x4C5;
    /* 0x4C6 */ u8 mTimer;
    /* 0x4C7 */ u8 unk_0x4C7;
    /* 0x4C8 */ u8 mLastSelected; // 0xFF: none
};

extern "C" {
extern s32 lbl_804AF888[17]; // sprite of each frame, -1: hidden
extern s32 lbl_804AF8CC[];   // end time of each frame, -1: finished
extern void* lbl_8053AF80;
extern const f32 lbl_805433D4;
extern const f32 lbl_80543414;
extern const f32 lbl_80543418;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803AEF08(UnkActor_803AEF08* self);
}

static inline void createEffect(u16 id, const Vec3f& pos) {
    fn_8013CC50(0, &pos, id, 1, 0, NULL, NULL, 1, lbl_805433D4);
}

static inline void setPosition(UnkActor_803AEF08* self, const Vec3f& pos) {
    self->unk_0x244.x = pos.x;
    self->unk_0x244.y = pos.y;
    self->unk_0x244.z = pos.z;
}

static inline BOOL updateVanish(UnkActor_803AEF08* self) {
    s32 time = lbl_804AF8CC[self->mFrame];

    if (time != -1) {
        if (self->mTimer >= time) {
            self->mFrame++;
        }
        self->mTimer++;
    }
    for (s32 i = 0; i < self->mLastSelected + 1; i++) {
        s32 sprite = lbl_804AF888[self->mFrame];
        if (sprite == -1) {
            self->unk_0x3C0[i] = 0x3E;
        } else {
            self->unk_0x3C0[self->unk_0x4AC[i]] = sprite + 0xDB;
        }
    }
    if (lbl_804AF8CC[self->mFrame] == -1) {
        for (s32 i = 0; i < self->mLastSelected + 1; i++) {
            createEffect(0xCB, Vec3f(lbl_80543418 + self->unk_0x2F0[self->unk_0x4AC[i]].x,
                                     self->unk_0x2F0[self->unk_0x4AC[i]].y - lbl_80543414,
                                     self->unk_0x2F0[self->unk_0x4AC[i]].z));
            createEffect(0xCC, Vec3f(lbl_80543418 + self->unk_0x2F0[self->unk_0x4AC[i]].x,
                                     self->unk_0x2F0[self->unk_0x4AC[i]].y - lbl_80543414,
                                     self->unk_0x2F0[self->unk_0x4AC[i]].z));
            setPosition(self, self->unk_0x2F0[self->unk_0x4AC[i]]);
            self->unk_0x174[self->unk_0x4AC[i]]->func_0x14(0x2000E);
        }
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset

#pragma cplusplus on
void fn_803AEF08(UnkActor_803AEF08* self) {
    BOOL isDone = FALSE;

    if (self->mLastSelected != 0xFF) {
        if (updateVanish(self)) {
            isDone = TRUE;
        }
        if (isDone) {
            self->mLastSelected = 0xFF;
            self->mState = 0xF;
        }
    } else {
        self->unk_0x440--;
        if (self->unk_0x440 == 0) {
            fn_80458880(lbl_8053AF80, 0x2D, -1);
            self->unk_0x440 = 0x96;
            self->mState = 0xF;
        }
    }
}
#pragma cplusplus reset
