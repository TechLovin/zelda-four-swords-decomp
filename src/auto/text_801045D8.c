// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* textures of the buildings, their covers and their doors */
const char lbl_80463C40[] = "tenkuunotou.bti";
const char lbl_80463C50[] = "koorinoshinden.bti";
const char lbl_80463C64[] = "yaminosinden.bti";
const char lbl_80463C78[] = "honounotou.bti";
const char lbl_80463C88[] = "pyramid.bti";
const char lbl_80463C94[] = "sabaku_sinden_l.bti";
const char lbl_80463CA8[] = "higasi_sinden.bti";
const char lbl_80463CBC[] = "bg_tenkuu_ue.bti";
const char lbl_80463CD0[] = "tenkuunotou_ue.bti";
const char lbl_80463CE4[] = "koorinoshinden_kabuse.bti";
const char lbl_80463D00[] = "yaminosinden_ue.bti";
const char lbl_80463D14[] = "honounotou_ue.bti";
const char lbl_80463D28[] = "pyramid_kabuse.bti";
const char lbl_80463D3C[] = "sabaku_sinden_l_ue.bti";
const char lbl_80463D54[] = "ana_ue.bti";
const char lbl_80463D60[] = "higasi_sinden_ue.bti";
const char lbl_80463D78[] = "bg_tenkuu_tobira.bti";
const char lbl_80463D90[] = "tenkuunotou_tobira.bti";
const char lbl_80463DA8[] = "koorinoshinden_tobira.bti";
const char lbl_80463DC4[] = "yaminosinden_tobira.bti";
const char lbl_80463DDC[] = "honounotou_tobira.bti";
const char lbl_80463DF4[] = "pyramid_tobira.bti";
const char lbl_80463E08[] = "sabaku_sinden_l_tobira.bti";
const char lbl_80463E24[] = "ana_tobira.bti";
const char lbl_80463E34[] = "higasi_sinden_tobira.bti";

/* by building: y offsets, then the sound of its door */
const s32 lbl_80463E50[9] = { -4, -3, 4, -2, -1, 3, 0, -1, -6 };
const f32 lbl_80463E74[9] = { -5.0f, 0.0f, 2.0f, -3.0f, 0.0f, 2.0f, -3.5f, -2.0f, -6.0f };
const f32 lbl_80463E98[9] = { 0.0f, 4.0f, -24.0f, 0.0f, 0.0f, -12.0f, 0.0f, 0.0f, 0.0f };
const u32 lbl_80463EBC[9] = {
    0x01000016, 0x01000015, 0x01000015, 0x01000011, 0x01000011, 0x01000012, 0x01000012, 0x01000000, 0x0100000E,
};

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

/* same actor as in text_80104934.c */
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234; /* kind: 0 shown, 1 hidden, 2 opened by a player */
    /* 0x238 */ s32 unk_0x238; /* index in the tables */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244; /* in the way? */
    /* 0x245 */ u8 unk_0x245; /* step */
    /* 0x246 */ u8 unk_0x246; /* sound to start: 0 none */
};

struct UnkStruct_8049C3B8 {
    /* 0x0 */ s16 unk_0x0;
    /* 0x2 */ s16 unk_0x2;
    /* 0x4 */ s16 unk_0x4;
    /* 0x6 */ u8 unk_0x6[0x28 - 0x6];
}; // size 0x28

/* the .rodata of the original file, addressed from its start */
struct UnkStruct_80463C30 {
    /* 0x000 */ u8 unk_0x000[0x220];
    /* 0x220 */ s32 unk_0x220[9];
    /* 0x244 */ u8 unk_0x244[0x268 - 0x244];
    /* 0x268 */ f32 unk_0x268[9];
    /* 0x28C */ u32 unk_0x28C[9]; /* sound ids */
};

extern "C" {
extern void* lbl_8053AAF8;
extern void* lbl_8053AF80; /* sound manager */
extern UnkStruct_8049C3B8 lbl_8049C3B8;
extern const UnkStruct_80463C30 lbl_80463C30;
extern const f32 lbl_8053C1F8; /* 0.0f */
extern const f32 lbl_8053C1FC;
extern const f32 lbl_8053C210;
extern const f32 lbl_8053C214;
extern const f32 lbl_8053C218;
extern const f32 lbl_8053C21C;
extern const f32 lbl_8053C220;
extern const f32 lbl_8053C224;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801045D8(UnkActor* self) {
    f32 y = lbl_8049C3B8.unk_0x4 +
            (self->mPos.y + lbl_8053C1FC * (lbl_8049C3B8.unk_0x0 + lbl_80463C30.unk_0x220[self->unk_0x238]) +
             lbl_80463C30.unk_0x268[self->unk_0x238]);

    switch (self->unk_0x234) {
    case 0:
        self->unk_0x244 = 1;
        break;
    case 1:
        self->unk_0x244 = 0;
        break;
    case 2:
        if (self->unk_0x245 == 0) {
            f32 distance;
            s32 direction;
            s32 player;
            u16 angle;

            angle = 0;
            distance = lbl_8053C1F8;
            direction = 0;
            player = 0;
            fn_801EEC98(self, self->mId, &angle, &direction, &distance, &player, 0, 0);
            if (player >= 0 && fn_8023E724(player)->y - y < lbl_8053C210) {
                self->unkVirtual_0x30(0xFF, 1);
                self->unk_0x245 = 1;
            }
        } else if (self->unk_0x245 == 1) {
            self->unk_0x240 -= lbl_8053C214;
            if (self->unk_0x240 < lbl_8053C218) {
                self->unk_0x244 = 0;
            }
            if (self->unk_0x240 < lbl_8053C21C) {
                self->unk_0x240 = lbl_8053C21C;
                self->unk_0x245 = 2;
            }
            fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053C220, lbl_8053C1F8);
            fn_80134DE4(lbl_8053AAF8, 1, 0);
        } else {
            self->unk_0x240 = lbl_8053C21C;
            self->unk_0x244 = 0;
        }
        break;
    }

    if (self->unk_0x244 != 0) {
        UnkRect rect;

        rect.left = self->mPos.x - lbl_8053C224;
        rect.top = y - lbl_8053C224;
        rect.right = lbl_8053C224 + self->mPos.x;
        rect.bottom = lbl_8053C224 + y;
        fn_80239914(&rect, self->mLayer, self->mId);
    }

    if (self->unk_0x246 != 0) {
        if (self->unk_0x246 == 1) {
            fn_80458FF0(lbl_8053AF80, lbl_80463C30.unk_0x28C[self->unk_0x238], 0, 0);
        } else if (self->unk_0x246 == 2) {
            fn_80458FF0(lbl_8053AF80, lbl_80463C30.unk_0x28C[self->unk_0x238], 1, 0);
        }
        self->unk_0x246 = 0;
    }
}
#pragma cplusplus reset
