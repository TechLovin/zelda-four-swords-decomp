// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct GXLightObj {
    u32 dummy[16];
} GXLightObj; // size 0x40

// GX functions, names inferred from their arguments
extern void fn_8005D134(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2); // GXInitLightAttn
extern void fn_8005D150(GXLightObj* obj, f32 x, f32 y, f32 z);                            // GXInitLightPos
extern void fn_8005D160(GXLightObj* obj, GXColor color);                                  // GXInitLightColor
extern void fn_8005D16C(GXLightObj* obj, int light);                                      // GXLoadLightObjImm
extern void fn_8005D1E8(int channel, GXColor color);                                      // GXSetChanAmbColor
extern void fn_8005D2D8(int channel, GXColor color);                                      // GXSetChanMatColor

extern GXLightObj lbl_804BFB60;
extern const GXColor lbl_8053D420;
extern const GXColor lbl_8053D424;
extern const GXColor lbl_8053D428;
extern const GXColor lbl_8053D42C;
extern const f32 lbl_8053D43C;
extern const f32 lbl_8053D440;
extern const f32 lbl_8053D454;
extern const f32 lbl_8053D458;

void fn_80158E88(void) {
    fn_8005D150(&lbl_804BFB60, lbl_8053D454, lbl_8053D454, lbl_8053D458);
    fn_8005D134(&lbl_804BFB60, lbl_8053D43C, lbl_8053D440, lbl_8053D440, lbl_8053D43C, lbl_8053D440, lbl_8053D440);
    fn_8005D160(&lbl_804BFB60, lbl_8053D420);
    fn_8005D16C(&lbl_804BFB60, 1);

    fn_8005D150(&lbl_804BFB60, lbl_8053D458, lbl_8053D454, lbl_8053D458);
    fn_8005D160(&lbl_804BFB60, lbl_8053D424);
    fn_8005D16C(&lbl_804BFB60, 2);

    fn_8005D1E8(4, lbl_8053D428);
    fn_8005D2D8(4, lbl_8053D42C);
}
