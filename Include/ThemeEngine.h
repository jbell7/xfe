#pragma once

class ThemeEngine {
public:
    // structs for passing relevant data to drawing functions
#define _TE_WINDOW_VARS dc, ev, isEnabled(), isActive(), hasFocus(), underCursor(), options, width, height, scaleint, backColor
    struct CW_s { // window
        FXDCWindow &dc; FXEvent* ev; FXbool enabled; FXbool active; FXbool focused; FXbool underCursor; FXuint &options; FXint &width; FXint &height; FXint &scaleint; FXColor &backColor;
    };
#define _TE_FRAME_VARS _TE_WINDOW_VARS, border, padtop, padbottom, padleft, padright, baseColor, hiliteColor, shadowColor, borderColor
    struct CF_s : CW_s { // frame
        FXint &border;
        FXint &padtop; FXint &padbottom; FXint &padleft; FXint &padright;
        FXColor &baseColor; FXColor &hiliteColor; FXColor &shadowColor; FXColor &borderColor;
    };
#define _TE_LABEL_VARS _TE_FRAME_VARS, labelWidth(label), labelHeight(label), label, icon, font, hotoff, textColor
    struct CL_s : CF_s { // label
        FXint lw; FXint lh; FXString &label; FXIcon* &icon; FXFont* &font; FXint &hotoff; FXColor &textColor;
    };
#define _TE_BUTTON_VARS _TE_LABEL_VARS, state
    struct CB_s : CL_s { // button
        FXuchar &state;
    };
#define _TE_CHECK_BUTTON_VARS _TE_LABEL_VARS, checkColor, boxColor, check, oldcheck
    struct CCB_s : CL_s { // check button
        FXColor &checkColor; FXColor &boxColor; FXbool &check; FXbool &oldcheck;
    };
#define _TE_RADIO_BUTTON_VARS _TE_LABEL_VARS, radioColor, diskColor, check, oldcheck
    struct CRB_s : CL_s { // radio button
        FXColor &radioColor; FXColor &diskColor; FXbool &check; FXbool &oldcheck;
    };
#define _TE_MENU_BUTTON_VARS _TE_LABEL_VARS, state
    struct CMB_s : CL_s { // menu button
        FXbool &state;
    };
#define _TE_ARROW_BUTTON_VARS _TE_FRAME_VARS, arrowColor, arrowSize, state
    struct CAB_s : CF_s { // arrow button
        FXColor &arrowColor; FXint &arrowSize; FXbool &state;
    };
#define _TE_PROGRESS_BAR_VARS _TE_FRAME_VARS, progress, total, barsize, font, barBGColor, barColor, textNumColor, textAltColor
    struct CPB_s : CF_s { // progress bar
        FXuint &progress; FXuint &total; FXint &barsize; FXFont* &font; FXColor &barBGColor; FXColor &barColor; FXColor &textNumColor; FXColor &textAltColor;
    };
#define _TE_MENU_CAPTION_VARS _TE_WINDOW_VARS, label, icon, font, hotoff, textColor, selbackColor, seltextColor, hiliteColor, shadowColor
    struct CMC_s : CW_s { // menu caption
        FXString &label; FXIcon* &icon; FXFont* &font; FXint &hotoff; FXColor &textColor; FXColor &selbackColor; FXColor &seltextColor; FXColor &hiliteColor; FXColor &shadowColor;
    };
#define _TE_MENU_TITLE_VARS _TE_MENU_CAPTION_VARS, backColor
    struct CMT_s : CMC_s { // menu title
        FXColor &baseColor;
    };
#define _TE_MENU_COMMAND_VARS _TE_MENU_CAPTION_VARS, accel
    struct CMCo_s : CMC_s { // menu command
        FXString &accel;
    };
#define _TE_MENU_RADIO_VARS _TE_MENU_COMMAND_VARS, check, radioColor
    struct CMR_s : CMCo_s { // menu radio
        FXuchar &check; FXColor &radioColor;
    };
#define _TE_MENU_CHECK_VARS _TE_MENU_COMMAND_VARS, check, boxColor
    struct CMCh_s : CMCo_s { // menu check
        FXuchar &check; FXColor &boxColor;
    };
#define _TE_MENU_SEPARATOR_VARS _TE_WINDOW_VARS, hiliteColor, shadowColor, getApp()->getBorderColor()
    struct CMS_s : CW_s { // menu separator
        FXColor &hiliteColor; FXColor &shadowColor; FXColor borderColor;
    };
#define _TE_TAB_ITEM_VARS _TE_LABEL_VARS
    struct CTI_s : CL_s { // tab item
    };
#define _TE_DOCK_HANDLER_VARS _TE_FRAME_VARS
    struct CDH_s : CF_s { // dock handler
    };
#define _TE_TOOL_BAR_GRIP_VARS _TE_DOCK_HANDLER_VARS, activeColor
    struct CTBG_s : CDH_s { // tool bar grip
        FXColor &activeColor;
    };
#define _TE_SEPARATOR_VARS _TE_FRAME_VARS
    struct CS_s : CF_s { // separator
    };
#define _TE_COMPOSITE_VARS _TE_WINDOW_VARS
    struct CC_s : CW_s { // composite
    };
#define _TE_PACKER_VARS _TE_COMPOSITE_VARS, baseColor, hiliteColor, shadowColor, borderColor, padtop, padbottom, padleft, padright, hspacing, vspacing, border
    struct CP_s : CC_s { // packer
        FXColor &baseColor; FXColor &hiliteColor; FXColor &shadowColor; FXColor &borderColor; FXint &padtop; FXint &padbottom; FXint &padleft; FXint &padright; FXint &hspacing; FXint &vspacing; FXint &border;
    };
#define _TE_GROUP_BOX_VARS _TE_PACKER_VARS, label, font, textColor
    struct CGB_s : CP_s { // group box
        FXString &label; FXFont* &font; FXColor &textColor;
    };
#define _TE_DRAG_CORNER_VARS _TE_WINDOW_VARS, hiliteColor, shadowColor, oldw, oldh, xoff, yoff
    struct CDC_s : CW_s { // drag corner
         FXColor &hiliteColor; FXColor &shadowColor; FXint &oldw; FXint &oldh; FXint &xoff; FXint &yoff;
    };
    virtual void paintFrame(CF_s c);
    virtual void paintLabel(CL_s c);
	virtual void paintButton(CB_s c);
	virtual void paintCheckButton(CCB_s c);
	virtual void paintRadioButton(CRB_s c);
	virtual void paintMenuButton(CMB_s c);
	virtual void paintArrowButton(CAB_s c);
	virtual void paintProgressBar(CPB_s c);
	virtual void paintMenuTitle(CMT_s c);
	virtual void paintMenuRadio(CMR_s c);
	virtual void paintMenuCheck(CMCh_s c);
	virtual void paintMenuSeparator(CMS_s c);
	virtual void paintTabItem(CTI_s c);
	virtual void paintToolBarGrip(CTBG_s c);
	virtual void paintSeparator(CS_s c);
	virtual void paintMenuCommand(CMCo_s c);
	virtual void paintGroupBox(CGB_s c);
	virtual void paintDragCorner(CDC_s c);
    virtual void drawGradientRectangle(CW_s c, FXColor upper, FXColor lower, FXint x, FXint y, FXint w, FXint h, FXbool vert = true);
    virtual void drawBorderRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawRaisedRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawSunkenRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawRidgeRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawGrooveRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawDoubleRaisedRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawDoubleSunkenRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawFrame(CF_s c, FXint x, FXint y, FXint w, FXint h);
    virtual void drawLabel(CL_s c, FXint tx, FXint ty, FXint tw, FXint th);
    virtual void drawProgressBarInterior(CPB_s c);
private:
    void just_x(CL_s* c, FXint& tx,FXint& ix,FXint tw,FXint iw);
    void just_y(CL_s* c, FXint& tx,FXint& ix,FXint tw,FXint iw);
};
