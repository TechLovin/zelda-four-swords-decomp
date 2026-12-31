/* Functions from 0x80028D24 to 0x8002A504, found by decomp-toolkit. */
#include "common.h"

void fn_80028D9C(void) {

}

s32 fn_80028DA0(s32 *arg0) {
    return *arg0;
}

extern s32 lbl_8053A300;
extern s32 lbl_8053A2FC;
extern s32 lbl_80539BC4;
extern f32 lbl_80539BC8;
extern s32 lbl_80539BCC;
void fn_8004F5C0(void);
void fn_80029A10(void) {
    fn_8004F5C0();
}

void fn_8004F5D8(void);
void fn_80029A30(void) {
    fn_8004F5D8();
}

void fn_80029A50(s32 outputRate) {
    lbl_8053A300 = outputRate;
    if (outputRate == 0) {
        lbl_80539BCC = 7;
        lbl_80539BC8 = 32000.0f;
    } else {
        lbl_80539BCC = 10;
        lbl_80539BC8 = 48000.0f;
    }
    lbl_80539BC8 *= 1.0008897f;
}

void fn_8002A1E4(s32 arg0, s32 arg1) {
    lbl_8053A2FC = arg0;
    lbl_80539BC4 = arg1;
}

f32 fn_8002A1F0(void) {
    return lbl_80539BC8;
}

s32 fn_8002A1F8(void) {
    return lbl_80539BCC;
}

s32 fn_8002A200(void) {
    return lbl_80539BCC * 0xA0;
}

s32 fn_8002A20C(void) {
    return lbl_80539BCC * 0x50;
}

