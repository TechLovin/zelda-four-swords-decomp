// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Rect {
    void set(f32 newLeft, f32 newTop, f32 newRight, f32 newBottom) {
        left = newLeft;
        top = newTop;
        right = newRight;
        bottom = newBottom;
    }

    void copy(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct TileOffset {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
}; // size 0x8

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
}; // size 0x38

/* Same actor as in text_801BA8F8.c and text_801BB1AC.c */
struct UnkActor {
    /* 0x08 */ virtual void unk_vfunc_0x08();
    /* 0x0C */ virtual void unk_vfunc_0x0C();
    /* 0x10 */ virtual void unk_vfunc_0x10();
    /* 0x14 */ virtual void unk_vfunc_0x14();
    /* 0x18 */ virtual void unk_vfunc_0x18();
    /* 0x1C */ virtual void unk_vfunc_0x1C();
    /* 0x20 */ virtual void unk_vfunc_0x20();
    /* 0x24 */ virtual void unk_vfunc_0x24();
    /* 0x28 */ virtual void unk_vfunc_0x28();
    /* 0x2C */ virtual void unk_vfunc_0x2C();
    /* 0x30 */ virtual void unk_vfunc_0x30();
    /* 0x34 */ virtual void unk_vfunc_0x34();
    /* 0x38 */ virtual void unk_vfunc_0x38();
    /* 0x3C */ virtual void unk_vfunc_0x3C();
    /* 0x40 */ virtual void unk_vfunc_0x40();
    /* 0x44 */ virtual void unk_vfunc_0x44();
    /* 0x48 */ virtual void unk_vfunc_0x48();
    /* 0x4C */ virtual void unk_vfunc_0x4C();
    /* 0x50 */ virtual void unk_vfunc_0x50();
    /* 0x54 */ virtual void unk_vfunc_0x54();
    /* 0x58 */ virtual void unk_vfunc_0x58();
    /* 0x5C */ virtual void unk_vfunc_0x5C();
    /* 0x60 */ virtual void unk_vfunc_0x60();
    /* 0x64 */ virtual void unk_vfunc_0x64();
    /* 0x68 */ virtual void unk_vfunc_0x68();
    /* 0x6C */ virtual void unk_vfunc_0x6C();
    /* 0x70 */ virtual void unk_vfunc_0x70();
    /* 0x74 */ virtual void unk_vfunc_0x74();
    /* 0x78 */ virtual void unk_vfunc_0x78();
    /* 0x7C */ virtual void unk_vfunc_0x7C();
    /* 0x80 */ virtual void unk_vfunc_0x80();
    /* 0x84 */ virtual void unk_vfunc_0x84();
    /* 0x88 */ virtual void unk_vfunc_0x88();
    /* 0x8C */ virtual void unk_vfunc_0x8C();
    /* 0x90 */ virtual void unk_vfunc_0x90();
    /* 0x94 */ virtual void unk_vfunc_0x94();
    /* 0x98 */ virtual void unk_vfunc_0x98();
    /* 0x9C */ virtual void unk_vfunc_0x9C();
    /* 0xA0 */ virtual void unk_vfunc_0xA0();
    /* 0xA4 */ virtual void unk_vfunc_0xA4();

    void setHitBox(f32 left, f32 top, f32 right, f32 bottom) {
        mHitBox.set(left, top, right, bottom);
        unk_0x070.copy(mHitBox);
    }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x018; // set together with mPos
    /* 0x024 */ Vec3f mHomePos;
    /* 0x030 */ u8 unk_0x030[0x54 - 0x30];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ Rect mHitBox;
    /* 0x070 */ Rect unk_0x070; // copy of mHitBox
    /* 0x080 */ u8 unk_0x080[0x90 - 0x80];
    /* 0x090 */ u32 mRange; // in tiles, at most 15
    /* 0x094 */ u8 unk_0x094[0x1A0 - 0x94];
    /* 0x1A0 */ u32 mActorId;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of the current state
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ void* mEmitter;
};

extern "C" {
extern const f32 lbl_8053EBAC; /* 0.0f */
extern const f32 lbl_8053EBB0; /* 1.0f */
extern const f32 lbl_8053EBC8; /* -1.0f */
extern const f32 lbl_8053EBCC; /* -12.0f */
extern const f32 lbl_8053EBD0; /* 12.0f */
extern const f32 lbl_8053EBE0; /* 16.0f */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801BB1A8(void); /* TileOffset's empty constructor */
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801EE434(void* emitter);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
}

/* Moves the actor to a random tile of type 13 around its home position */
static inline void UnkActor_moveToRandomTile(UnkActor* self) {
    Vec3f pos(self->mHomePos);
    u32 range = self->mRange;

    if (range != 0) {
        TileOffset tiles[31 * 31];
        s32 count = 0;

        fn_80066FFC(tiles, (void*)fn_801BB1A8, 0, sizeof(TileOffset), 31 * 31);
        for (s32 x = -(s32)range; x <= (s32)range; x++) {
            f32 offsetX = lbl_8053EBE0 * x;

            for (s32 y = -(s32)range; y <= (s32)range; y++) {
                Vec3f tilePos;

                tilePos.set(self->mHomePos.x, self->mHomePos.y, self->mHomePos.z);
                tilePos.x += offsetX;
                tilePos.y += lbl_8053EBE0 * y;
                if (fn_8022461C(&tilePos, self->mLayer) == 13) {
                    tiles[count].x = x;
                    tiles[count].y = y;
                    count++;
                }
            }
        }
        if (count > 0) {
            s32 index = fn_801CD664(count);

            pos.x += lbl_8053EBE0 * tiles[index].x;
            pos.y += lbl_8053EBE0 * tiles[index].y;
        }
    }
    self->mPos = pos;
    self->unk_0x018 = pos;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801BACE8(UnkActor* self, s32 state) {
    switch (state) {
        case 0:
            self->unk_0x250 = fn_801CD664(121) + 60;
            self->mScale.set(lbl_8053EBAC, lbl_8053EBAC, lbl_8053EBAC);
            break;
        case 1:
            self->unk_0x250 = fn_801CD664(121) + 60;
            fn_801D22DC(&self->mAnim, 0, 2, 0);
            if (self->mActorId == 'ZORA') {
                Vec3f pos(self->mHomePos);
                u32 range = self->mRange;

                if (range != 0) {
                    TileOffset tiles[31 * 31];
                    s32 count = 0;

                    fn_80066FFC(tiles, (void*)fn_801BB1A8, 0, sizeof(TileOffset), 31 * 31);
                    for (s32 x = -(s32)range; x <= (s32)range; x++) {
                        for (s32 y = -(s32)range; y <= (s32)range; y++) {
                            Vec3f tilePos;

                            tilePos.set(self->mHomePos.x, self->mHomePos.y, self->mHomePos.z);
                            tilePos.x += lbl_8053EBE0 * x;
                            tilePos.y += lbl_8053EBE0 * y;
                            if (fn_8022461C(&tilePos, self->mLayer) == 13) {
                                tiles[count].x = x;
                                tiles[count].y = y;
                                count++;
                            }
                        }
                    }
                    if (count > 0) {
                        s32 index = fn_801CD664(count);

                        pos.x += lbl_8053EBE0 * tiles[index].x;
                        pos.y += lbl_8053EBE0 * tiles[index].y;
                    }
                }
                self->mPos = pos;
                self->unk_0x018 = pos;
            }
            self->mScale.set(lbl_8053EBAC, lbl_8053EBAC, lbl_8053EBAC);
            self->mEmitter = fn_8013CC50(self->mLayer, &self->mPos, 0x555, -1, 0, 0, 0, 1, lbl_8053EBB0);
            break;
        case 2:
            self->unk_0x250 = -1;
            fn_801D22DC(&self->mAnim, 1, 0, 0);
            fn_801EE434(self->mEmitter);
            self->mEmitter = 0;
            fn_8013CC50(self->mLayer, &self->mPos, 0x15B, 0, 1, 0, 0, 1, lbl_8053EBB0);
            fn_8013CC50(self->mLayer, &self->mPos, 0x15C, -1, 0, 0, 0, 1, lbl_8053EBB0);
            fn_801F0E34(self, 0x40050, 0);
            break;
        case 3:
            self->setHitBox(lbl_8053EBCC, lbl_8053EBCC, lbl_8053EBD0, lbl_8053EBD0);
            self->unk_0x230 &= ~0x100;
            self->unk_0x250 = fn_801CD664(41) + 40;
            fn_801D22A0(&self->mAnim, 2, 2);
            break;
        case 4:
            self->unk_0x250 = -1;
            fn_801D22DC(&self->mAnim, 3, 0, 0);
            break;
        case 5:
            self->unk_vfunc_0xA4();
            self->setHitBox(lbl_8053EBB0, lbl_8053EBB0, lbl_8053EBC8, lbl_8053EBC8);
            self->unk_0x230 |= 0x100;
            self->unk_0x250 = -1;
            fn_801D22DC(&self->mAnim, 4, 0, 0);
            fn_8013CC50(self->mLayer, &self->mPos, 0x15B, 0, 1, 0, 0, 1, lbl_8053EBB0);
            fn_8013CC50(self->mLayer, &self->mPos, 0x15C, -1, 0, 0, 0, 1, lbl_8053EBB0);
            fn_801F0E34(self, 0x50032, 0);
            break;
    }
    self->mTimer = 0;
    self->mState = state;
}
#pragma cplusplus reset
