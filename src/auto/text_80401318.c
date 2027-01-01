// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }

    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderMode;
};

class JFWDisplay {
public:
    /* 0x08 */ virtual void beginRender();
    /* 0x0C */ virtual void endRender();
    /* 0x10 */ virtual void endFrame();

    void setClearColor(JUTColor color) { mClearColor.set(color.r, color.g, color.b, color.a); }

    /* 0x04 */ void* mFader;
    /* 0x08 */ JUTColor mClearColor;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x251];
    /* 0x251 */ u8 unk_0x251;
    /* 0x252 */ u8 pad_0x252[0x102];
}; // size 0x354

struct UnkStruct_804429B4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04;
};

struct J3DSys;
struct UnkStruct_804595E4;

extern "C" {
extern JFWDisplay* lbl_8053AA48; /* JFWDisplay::sManager */
extern JUTVideo* lbl_8053A980;   /* JUTVideo::sManager */
extern UnkStruct_80529DEC lbl_80529DEC;
extern J3DSys lbl_80536C50; /* j3dSys */
extern UnkStruct_804429B4* lbl_8053ADD8;
extern UnkStruct_804595E4* lbl_8053AF80;
extern u8 lbl_80499520[]; /* J2DOrthoGraph vtable */
extern u8 lbl_80499548[]; /* J2DGrafContext vtable */

void fn_800BA6A4(J3DSys* self);
void* fn_800937B0(void* self, f32 x, f32 y, f32 width, f32 height, f32 far, f32 near); /* J2DOrthoGraph::J2DOrthoGraph */
void fn_80093894(void* self);                                                          /* J2DOrthoGraph::setPort */
void fn_80400DC4(void* self, s32 message);
void fn_804595E4(UnkStruct_804595E4* self, u8 stopThread);
}

/* A J2DOrthoGraph on the stack: its constructor and inline destructor, with the vtables by address */
struct J2DStackOrthoGraph {
    J2DStackOrthoGraph(f32 x, f32 y, f32 width, f32 height, f32 far, f32 near) {
        fn_800937B0(this, x, y, width, height, far, near);
    }
    ~J2DStackOrthoGraph() {
        vtable = lbl_80499520;
        vtable = lbl_80499548;
    }

    void setPort() { fn_80093894(this); }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xD0];
}; // size 0xD4

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

extern "C" void fn_80401318(void* self, s32 status) {
    lbl_8053AA48->beginRender();
    if (lbl_80529DEC.unk_0x251 == 0 || lbl_80529DEC.unk_0x251 > 90) {
        fn_800BA6A4(&lbl_80536C50);
        J2DStackOrthoGraph graph(0.0f, 0.0f, getFbWidth(lbl_8053A980), getEfbHeight(lbl_8053A980), -1.0f, 1.0f);
        lbl_8053AA48->setClearColor(JUTColor(0, 0, 0, 0));
        graph.setPort();
        if (status == 4) {
            fn_80400DC4(self, 2);
        } else if (status == 5) {
            fn_80400DC4(self, 1);
        } else if (status == 6) {
            fn_80400DC4(self, 3);
        } else if (status == 11) {
            fn_80400DC4(self, 4);
        } else if (status == 1) {
            fn_80400DC4(self, 0);
        } else if (status == -1) {
            fn_80400DC4(self, 5);
        }
    }
    lbl_8053AA48->endRender();
    lbl_8053AA48->endFrame();
    if (status == -1 && lbl_8053ADD8->unk_0x04 != 0) {
        fn_804595E4(lbl_8053AF80, 1);
    }
}
