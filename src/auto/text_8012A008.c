// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkEffect;

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* Built by fn_8012A364, vtable lbl_8049E610. */
class UnkClass_8012A364 {
public:
    /* 0x08 */ virtual void unk_vt_0x08();
    /* 0x0C */ virtual void unk_vt_0x0C();
    /* 0x10 */ virtual void unk_vt_0x10();
    /* 0x14 */ virtual void unk_vt_0x14();
    /* 0x18 */ virtual void unk_vt_0x18();
    /* 0x1C */ virtual void unk_vt_0x1C();
    /* 0x20 */ virtual void unk_vt_0x20();
    /* 0x24 */ virtual void unk_vt_0x24();
    /* 0x28 */ virtual void unk_vt_0x28();
    /* 0x2C */ virtual void unk_vt_0x2C();
    /* 0x30 */ virtual void unk_vt_0x30();
    /* 0x34 */ virtual u8 unk_vt_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230; /* flag number, from mParams */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mState;
    /* 0x23C */ UnkEffect* mEffects[5]; /* released by fn_801EE434 */
};

extern "C" {
extern const u16 lbl_80465098[5]; /* effect ids while the flag isn't set */
extern const u16 lbl_804650A4[5]; /* effect ids once the flag is set */
extern const f32 lbl_8053CB48; /* 1.0f */
extern const f32 lbl_8053CB4C; /* -40.0f */
extern const f32 lbl_8053CB50; /* -64.0f */
extern const f32 lbl_8053CB54; /* 40.0f */
extern const f32 lbl_8053CB58; /* 64.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkClass_8012A364* self, u32 soundId, s32 arg2);
void fn_801F5938(UnkClass_8012A364* self);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_8012A008(UnkClass_8012A364* self);
}

static inline void UnkClass_8012A364_setState(UnkClass_8012A364* self, s32 state) {
    s32 i;

    self->mState = state;
    switch (self->mState) {
        case 0:
            break;
        case 1:
            if (!fn_802D800C(fn_802D6A9C(), self->unk_0x230)) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x39F, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                for (i = 0; i < 5; i++) {
                    if (self->mEffects[i] == NULL) {
                        self->mEffects[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_80465098[i], 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    }
                }
                fn_8013CC50(self->mLayer, &self->mPos, 0x3A0, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                fn_8013CC50(self->mLayer, &self->mPos, 0x39B, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                fn_8013CC50(self->mLayer, &self->mPos, 0x39C, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                fn_8013CC50(self->mLayer, &self->mPos, 0x39D, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                fn_8013CC50(self->mLayer, &self->mPos, 0x39E, 0, -1, NULL, NULL, 1, lbl_8053CB48);
            } else {
                for (i = 0; i < 5; i++) {
                    if (self->mEffects[i] == NULL) {
                        self->mEffects[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_804650A4[i], 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    }
                }
            }
            if (!fn_802D800C(fn_802D6A9C(), self->unk_0x230)) {
                fn_801F0E34(self, 0x5004D, 0);
                self->unk_0x234 = 0;
            }
            break;
    }
}

void fn_8012A008(UnkClass_8012A364* self) {
    fn_801F5938(self);
    self->unk_0x230 = (self->mParams >> 22) & 0x1F;
    if (self->unk_vt_0x34()) {
        self->mState = 1;
        switch (self->mState) {
            case 0:
                break;
            case 1:
                if (!fn_802D800C(fn_802D6A9C(), self->unk_0x230)) {
                    fn_8013CC50(self->mLayer, &self->mPos, 0x39F, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    for (s32 i = 0; i < 5; i++) {
                        if (self->mEffects[i] == NULL) {
                            self->mEffects[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_80465098[i], 0, -1, NULL, NULL, 1, lbl_8053CB48);
                        }
                    }
                    fn_8013CC50(self->mLayer, &self->mPos, 0x3A0, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    fn_8013CC50(self->mLayer, &self->mPos, 0x39B, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    fn_8013CC50(self->mLayer, &self->mPos, 0x39C, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    fn_8013CC50(self->mLayer, &self->mPos, 0x39D, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                    fn_8013CC50(self->mLayer, &self->mPos, 0x39E, 0, -1, NULL, NULL, 1, lbl_8053CB48);
                } else {
                    for (s32 i = 0; i < 5; i++) {
                        if (self->mEffects[i] == NULL) {
                            self->mEffects[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_804650A4[i], 0, -1, NULL, NULL, 1, lbl_8053CB48);
                        }
                    }
                }
                if (!fn_802D800C(fn_802D6A9C(), self->unk_0x230)) {
                    fn_801F0E34(self, 0x5004D, 0);
                    self->unk_0x234 = 0;
                }
                break;
        }
    }
    self->unk_0x060 = lbl_8053CB4C;
    self->unk_0x064 = lbl_8053CB50;
    self->unk_0x068 = lbl_8053CB54;
    self->unk_0x06C = lbl_8053CB58;
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = self->unk_0x060;
    self->unk_0x084 = self->unk_0x064;
    self->unk_0x088 = self->unk_0x068;
    self->unk_0x08C = self->unk_0x06C;
}
