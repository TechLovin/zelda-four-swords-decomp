// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
struct UnkBox2f {
    f32 getWidth() const { return x2 - x1; }
    f32 getHeight() const { return y2 - y1; }

    /* 0x00 */ f32 x1;
    /* 0x04 */ f32 y1;
    /* 0x08 */ f32 x2;
    /* 0x0C */ f32 y2;
};

typedef enum J2DRotateAxis {
    ROTATE_X = 'x',
    ROTATE_Y = 'y',
    ROTATE_Z = 'z'
} J2DRotateAxis;

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    f32 getWidth() const { return mBounds.getWidth(); }
    f32 getHeight() const { return mBounds.getHeight(); }

    /* 0x04 */ u8 unk_0x04[0x20 - 0x04];
    /* 0x20 */ UnkBox2f mBounds;
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x8];
    /* 0x22 */ s16 unk_0x22;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x245];
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
}; // only the start is known

struct UnkStruct_803A7280 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ UnkPaneAnm* unk_0x08;
    /* 0x0C */ UnkPaneAnm* unk_0x0C[6];
    /* 0x24 */ UnkPaneAnm* unk_0x24[2];
    /* 0x2C */ UnkPaneAnm* unk_0x2C;
    /* 0x30 */ UnkPaneAnm* unk_0x30;
    /* 0x34 */ UnkPaneAnm* unk_0x34;
    /* 0x38 */ u8 unk_0x38[0x64 - 0x38];
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ s16 unk_0x68;
    /* 0x6A */ s16 unk_0x6A; /* random, 10 to 20 */
    /* 0x6C */ s16 unk_0x6C; /* random, 10 to 20 */
    /* 0x6E */ s16 unk_0x6E;
    /* 0x70 */ s16 unk_0x70; /* angle of the first arrow */
    /* 0x72 */ s16 unk_0x72; /* angle of the second arrow */
    /* 0x74 */ s16 unk_0x74; /* added to both angles */
    /* 0x76 */ u8 unk_0x76;
    /* 0x77 */ u8 unk_0x77;
    /* 0x78 */ u8 unk_0x78;
    /* 0x79 */ u8 unk_0x79;
    /* 0x7A */ u8 unk_0x7A;
    /* 0x7B */ u8 unk_0x7B;
    /* 0x7C */ u8 unk_0x7C;
    /* 0x80 */ s32 unk_0x80;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543350; /* 11.0f */
extern const f32 lbl_80543354; /* 1.0f */
extern const f32 lbl_80543358;
extern const f32 lbl_80543370;
extern const f32 lbl_80543374;

void fn_80096094(J2DPane* self, f32 offsetX, f32 offsetY, J2DRotateAxis axis, f32 angle); /* J2DPane::rotate */
char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* text, u32 messageId, s32 number, char* text2, char* text3);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80543354;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803A7280(UnkStruct_803A7280* self) {
    self->unk_0x64 = 0;
    self->unk_0x68 = 0;
    self->unk_0x76 = 0;

    fn_80402E08(self->unk_0x08, lbl_80543370, lbl_80543374);
    self->unk_0x08->unk_0x22 = 0;
    for (int i = 0; i < 6; i++) {
        fn_80402E08(self->unk_0x0C[i], lbl_80543370, lbl_80543374);
        self->unk_0x0C[i]->unk_0x22 = 0;
    }
    for (int i = 0; i < 2; i++) {
        fn_80402E08(self->unk_0x24[i], lbl_80543370, lbl_80543374);
        self->unk_0x24[i]->unk_0x22 = 0;
    }
    fn_80402E08(self->unk_0x2C, lbl_80543370, lbl_80543374);
    self->unk_0x2C->unk_0x22 = 0;
    fn_80402E08(self->unk_0x30, lbl_80543370, lbl_80543374);
    self->unk_0x30->unk_0x22 = 0;
    fn_80402E08(self->unk_0x34, lbl_80543370, lbl_80543374);
    self->unk_0x34->unk_0x22 = 0;

    self->unk_0x77 = lbl_80529DEC.unk_0x245;
    self->unk_0x78 = lbl_80529DEC.unk_0x246;
    if (self->unk_0x77 == 1) {
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tso02')), 0x98, 0, 0, 0);
    } else {
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tso02')), 0x99, 0, 0, 0);
    }
    if (self->unk_0x78 == 1) {
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tsi02')), 0x38, 0, 0, 0);
    } else {
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tsi02')), 0x39, 0, 0, 0);
    }

    fn_80096094(self->mScreen->search('Par01'), self->mScreen->search('Par01')->getWidth() * 0.5f,
                self->mScreen->search('Par01')->getHeight() * 0.5f, ROTATE_Z, self->unk_0x70 + self->unk_0x74);
    fn_80096094(self->mScreen->search('Par02'), self->mScreen->search('Par02')->getWidth() * 0.5f,
                self->mScreen->search('Par02')->getHeight() * 0.5f, ROTATE_Z, self->unk_0x72 + self->unk_0x74);

    self->unk_0x6A = (s32)(lbl_80543350 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 10;
    self->unk_0x6C = (s32)(lbl_80543350 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 10;
    self->unk_0x6E = 0;
    self->unk_0x79 = 0;
    self->unk_0x7A = 10;
    self->unk_0x7B = 255;
    self->unk_0x7C = 192;
    self->unk_0x80 = 5;
}
#pragma cplusplus reset
