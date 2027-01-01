// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkEffect;
struct UnkStruct_8053AAF8;

/* same actor as in text_80103F9C.c */
class UnkActor_80103F9C {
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
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234; /* type */
    /* 0x238 */ Vec3f unk_0x238;
    /* 0x244 */ Vec3f unk_0x244;
    /* 0x250 */ Vec3f unk_0x250;
    /* 0x25C */ u32 unk_0x25C; /* flag index, 0 for none */
    /* 0x260 */ UnkEffect* mEffect;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0x288 - 0x270];
    /* 0x288 */ s32 unk_0x288; /* timer */
    /* 0x28C */ Vec3f unk_0x28C;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053C1D8; /* 1.0f */
extern const f32 lbl_8053C1E8;

void fn_80134DE4(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_80103F9C* actor, u32 soundId, s32 arg2);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
void fn_80103A90(UnkActor_80103F9C* self);
}
#pragma cplusplus reset

#pragma cplusplus on
void fn_80103A90(UnkActor_80103F9C* self) {
    switch (self->unk_0x234) {
        case 2:
            break;
        case 0:
            switch (self->unk_0x230) {
                case 0:
                    if (self->unkVirtual_0x34()) {
                        self->unk_0x230 = 1;
                        self->unk_0x288 = 0;
                        fn_8013CC50(self->mLayer, &self->mPos, 0x499, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x49A, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                    }
                    break;
                case 1:
                    self->unk_0x288++;
                    fn_801F0E34(self, 0x3006F, 0);
                    if (self->unk_0x288 >= 180) {
                        self->unk_0x230 = 2;
                        self->unk_0x288 = 0;
                    }
                    break;
                case 2:
                    fn_801F0E34(self, 0x3006F, 0);
                    self->unk_0x288++;
                    if (self->unk_0x288 > 1) {
                        self->unk_0x28C.y += lbl_8053C1E8;
                        self->unk_0x268 += 0x20;
                    }
                    if (self->unk_0x288 > 30) {
                        self->unk_0x28C.x += lbl_8053C1E8;
                        self->unk_0x264 -= 0x40;
                        self->unk_0x238.x += lbl_8053C1D8;
                    }
                    if (self->unk_0x288 > 60) {
                        self->unk_0x28C.z += lbl_8053C1E8;
                        self->unk_0x26C -= 0x40;
                    }

                    if (self->unk_0x288 == 1) {
                        fn_801F0E34(self, 0x30071, 0);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x49D, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x49E, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_80134DE4(lbl_8053AAF8, 1, 0);
                    } else if (self->unk_0x288 == 30) {
                        fn_801F0E34(self, 0x30071, 0);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x49B, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x49C, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_80134DE4(lbl_8053AAF8, 1, 0);
                    } else if (self->unk_0x288 == 60) {
                        fn_801F0E34(self, 0x30070, 0);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x49F, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x4A0, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_80134DE4(lbl_8053AAF8, 3, 0);
                    }

                    if (self->unk_0x288 == 70) {
                        u32 flag = self->unk_0x25C;
                        if (flag != 0) {
                            fn_802D8050(fn_802D6A9C(), flag, TRUE, 0xFF);
                            self->unkVirtual_0x30(0xFF, 0);
                        }
                    }
                    if (self->unk_0x288 > 300) {
                        self->unk_0x11C = FALSE;
                    }
                    self->unk_0x238.y += self->unk_0x28C.x;
                    self->unk_0x244.y += self->unk_0x28C.y;
                    self->unk_0x250.y += self->unk_0x28C.z;
                    break;
            }
            break;
        case 1:
            switch (self->unk_0x230) {
                case 2:
                    break;
                case 0:
                    if (self->unkVirtual_0x34()) {
                        self->unk_0x230 = 2;
                        fn_8013CC50(self->mLayer, &self->mPos, 0xD3, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_8013CC50(self->mLayer, &self->mPos, 0xD4, 2, 2, NULL, NULL, 1, lbl_8053C1D8);
                        fn_80134DE4(lbl_8053AAF8, 1, 0);
                        fn_801F0E34(self, 0x30001, 0);
                    }
                    break;
                case 1:
                    return;
            }
            break;
    }
}
#pragma cplusplus reset
