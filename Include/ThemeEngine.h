#pragma once

#include "fxdefs.h"

#define SIDE_SPACING        4
#define HALFBOX_SIZE        4
#define ICON_SPACING        4
#define TICKSIZE            4
#define MINOVERHANG         3

#define _TE_REDEF_PAINT(control) \
    long FX##control::onPaint(FXObject*, FXSelector, void* ptr) \
    { \
        FXEvent* ev = (FXEvent*)ptr; \
        FXDCWindow dc((FXDrawable*)this, ev); \
        te.paint##control( { _TE_##control##_VARS } ); \
        return 1; \
    }

class ThemeEngine {
public:
    // structs for passing relevant data to drawing functions
    #define _TE_Window_VARS dc, ev, isEnabled(), isActive(), isDefault(), hasFocus(), hasSelection(), underCursor(), options, flags, width, height, scalefloat, backColor
    struct CW_s { // window
        FXDCWindow &dc; FXEvent* ev; FXbool enabled; FXbool active; FXbool isDefault; FXbool focused; FXbool hasSelection; FXbool underCursor; FXuint &options; FXuint flags; FXint &width; FXint &height; FXfloat &scalefloat; FXColor &backColor;
    };
    virtual void paintWindow(CW_s);
    
        #define _TE_Frame_VARS { _TE_Window_VARS }, border, padtop, padbottom, padleft, padright, baseColor, hiliteColor, shadowColor, borderColor
        struct CF_s : CW_s { // frame
            FXint &border;
            FXint &padtop; FXint &padbottom; FXint &padleft; FXint &padright;
            FXColor &baseColor; FXColor &hiliteColor; FXColor &shadowColor; FXColor &borderColor;
        };
        virtual void paintFrame(CF_s c);
        virtual void drawBorderRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawRaisedRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawSunkenRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawRidgeRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawGrooveRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawDoubleRaisedRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawDoubleSunkenRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h);
        virtual void drawFrame(CF_s c, FXint x, FXint y, FXint w, FXint h);
        
            #define _TE_7Segment_VARS { _TE_Frame_VARS }, label, textColor, thickness, cellwidth, cellheight
            struct C7_s : CF_s { // 7segment digital display 
                FXString &label; FXColor &textColor; FXint &thickness; FXint &cellwidth; FXint &cellheight;
            };
            virtual void paint7Segment(C7_s c);
            virtual void drawCells(C7_s c,FXint x,FXint y,FXint cw,FXint ch);
            virtual void drawSegments(C7_s c,FXint x,FXint y,FXint w,FXint h,FXuint segments);

            #define _TE_Label_VARS { _TE_Frame_VARS }, labelWidth(label), labelHeight(label), label, icon, font, hotoff, textColor
            struct CL_s : CF_s { // label
                FXint lw; FXint lh; FXString &label; FXIcon* &icon; FXFont* &font; FXint &hotoff; FXColor &textColor;
            };
            virtual void paintLabel(CL_s c);
            virtual void drawLabel(CL_s c, FXint tx, FXint ty, FXint tw, FXint th);
            virtual void just_x(CL_s &c, FXint& tx,FXint& ix,FXint tw,FXint iw);
            virtual void just_y(CL_s &c, FXint& tx,FXint& ix,FXint tw,FXint iw);
            
                #define _TE_Button_VARS { _TE_Label_VARS }, state
                struct CB_s : CL_s { // button
                    FXuchar &state;
                };
                virtual void paintButton(CB_s c);

                #define _TE_ToggleButton_VARS { _TE_Label_VARS }, altlabel, alticon, althotoff, alttip, state, down
                struct CTB_s : CL_s { // toggle button
                    FXString &altlabel; FXIcon* &alticon; FXint &althotoff; FXString &alttip; FXbool &state; FXbool &down;
                };
                virtual void paintToggleButton(CTB_s c);
                virtual void drawLabelAlt(CTB_s c, FXint tx, FXint ty, FXint tw, FXint th);
                
                #define _TE_CheckButton_VARS { _TE_Label_VARS }, checkColor, boxColor, check, oldcheck
                struct CCB_s : CL_s { // check button
                    FXColor &checkColor; FXColor &boxColor; FXbool &check; FXbool &oldcheck;
                };
                virtual void paintCheckButton(CCB_s c);
                
                #define _TE_RadioButton_VARS { _TE_Label_VARS }, radioColor, diskColor, check, oldcheck
                struct CRB_s : CL_s { // radio button
                    FXColor &radioColor; FXColor &diskColor; FXbool &check; FXbool &oldcheck;
                };
                virtual void paintRadioButton(CRB_s c);
                
                #define _TE_MenuButton_VARS { _TE_Label_VARS }, state
                struct CMB_s : CL_s { // menu button
                    FXbool &state;
                };
                virtual void paintMenuButton(CMB_s c);
                
                #define _TE_TabItem_VARS { _TE_Label_VARS }
                struct CTI_s : CL_s { // tab item
                };
                virtual void paintTabItem(CTI_s c);

                #define _TE_Option_VARS { _TE_Label_VARS }, selbackColor, seltextColor
                struct CO_s : CL_s {
                    FXColor &selbackColor; FXColor &seltextColor;
                };
                virtual void paintOption(CO_s c);

                #define _TE_OptionMenu_VARS { _TE_Label_VARS }
                struct COM_s : CL_s {
                };
                virtual void paintOptionMenu(COM_s c);
                
            #define _TE_TextField_VARS { _TE_Frame_VARS }, contents, delimiters, font, textColor, selbackColor, seltextColor, cursorColor, cursor, anchor, columns, shift, clipped
            struct CTF_s : CF_s {
                FXString &contents; const FXchar* &delimiters; FXFont* &font; FXColor &textColor; FXColor &selbackColor; FXColor &seltextColor; FXColor &cursorColor; FXint &cursor; FXint &anchor; FXint &columns; FXint &shift; FXString &clipped;
            };
            virtual void paintTextField(CTF_s c);
            virtual void drawTextRange(CTF_s c,FXint fm,FXint to);
            virtual void drawTextFragment(CTF_s c,FXint x,FXint y,FXint fm,FXint to);
            virtual void drawPWDTextFragment(CTF_s c,FXint x,FXint y,FXint fm,FXint to);
            virtual void drawCursor(CTF_s c,FXuint _state);
            virtual FXint coord(CTF_s &c, FXint i);

            #define _TE_DockHandler_VARS { _TE_Frame_VARS }
            struct CDH_s : CF_s { // dock handler
            };
            
                #define _TE_ToolBarGrip_VARS { _TE_DockHandler_VARS }, activeColor
                struct CTBG_s : CDH_s { // tool bar grip
                    FXColor &activeColor;
                };
                virtual void paintToolBarGrip(CTBG_s c);
                
            #define _TE_Header_VARS { _TE_Frame_VARS }, textColor, font, active, activepos, activesize, offset
            struct CH_s : CF_s {
                FXColor &textColor; FXFont* &font; FXint &active; FXint &activepos; FXint &activesize; FXint &offset;
            };

                #define _TE_HeaderItem_VARS { _TE_Header_VARS }, items[i]->label, items[i]->icon, items[i]->state, items[i]->isPressed(), items[i]->pos, x, y, w, h
                struct CHI_s : CH_s {
                    FXString label; FXIcon* icon; FXuint state; FXbool pressed; FXint &pos; FXint x; FXint y; FXint w; FXint h;
                };
                virtual void paintHeaderItem(CHI_s c);

            #define _TE_ArrowButton_VARS { _TE_Frame_VARS }, arrowColor, arrowSize, state
            struct CAB_s : CF_s { // arrow button
                FXColor &arrowColor; FXint &arrowSize; FXbool &state;
            };
            virtual void paintArrowButton(CAB_s c);

            #define _TE_ProgressBar_VARS { _TE_Frame_VARS }, progress, total, barsize, font, barBGColor, barColor, textNumColor, textAltColor
            struct CPB_s : CF_s { // progress bar
                FXuint &progress; FXuint &total; FXint &barsize; FXFont* &font; FXColor &barBGColor; FXColor &barColor; FXColor &textNumColor; FXColor &textAltColor;
            };
            virtual void paintProgressBar(CPB_s c);
            virtual void drawProgressBarInterior(CPB_s c);
            
            #define _TE_Separator_VARS { _TE_Frame_VARS }
            struct CS_s : CF_s { // separator
            };
            virtual void paintSeparator(CS_s c);

            #define _TE_Slider_VARS { _TE_Frame_VARS }, { range[0], range[1] }, pos, incr, delta, headpos, headsize, slotsize, slotColor, dragpoint
            struct CSl_s : CF_s {
                FXint range[2]; FXint &pos; FXint &incr; FXint &delta; FXint &headpos; FXint &headsize; FXint &slotsize; FXColor &slotColor; FXint &dragpoint;
            };
            virtual void paintSlider(CSl_s c);
            virtual void drawSliderHead(CSl_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawHorzTicks(CSl_s c, FXint, FXint y, FXint, FXint);
            virtual void drawVertTicks(CSl_s c, FXint x, FXint, FXint, FXint);

            #define _TE_Dial_VARS { _TE_Frame_VARS }, { range[0], range[1] }, notchColor, notchangle, notchspacing, notchoffset, dragpoint, dragpos, incr
            struct CD_s : CF_s {
                FXint range[2]; FXColor &notchColor; FXint &notchangle; FXint &notchspacing; FXint &notchoffset; FXint &dragpoint; FXint &dragpos; FXint &incr;
            };
            virtual void paintDial(CD_s c);

            #define _TE_Knob_VARS { _TE_Frame_VARS }, { range[0], range[1] }, { limits[0], limits[1] }, lineColor, pos, delta
            struct CK_s : CF_s {
                FXint range[2]; FXdouble limits[2]; FXColor lineColor; FXint pos; FXint delta;
            };
            virtual void paintKnob(CK_s c);
            
        #define _TE_MenuCaption_VARS { _TE_Window_VARS }, label, icon, font, hotoff, textColor, selbackColor, seltextColor, hiliteColor, shadowColor
        struct CMC_s : CW_s { // menu caption
            FXString &label; FXIcon* &icon; FXFont* &font; FXint &hotoff; FXColor &textColor; FXColor &selbackColor; FXColor &seltextColor; FXColor &hiliteColor; FXColor &shadowColor;
        };
        virtual void paintMenuCaption(CMC_s c);
        
            #define _TE_MenuTitle_VARS { _TE_MenuCaption_VARS }, backColor
            struct CMT_s : CMC_s { // menu title
                FXColor &baseColor;
            };
            virtual void paintMenuTitle(CMT_s c);
            
            #define _TE_MenuCascade_VARS { _TE_MenuCaption_VARS }, getApp()->getBorderColor()
            struct CMCa_s : CMC_s { // menu caption
                FXColor borderColor;
            };
            virtual void paintMenuCascade(CMCa_s c);
            virtual void drawMenuCascadeTriangle(CMCa_s c, FXint l, FXint t, FXint, FXint b);

            #define _TE_MenuCommand_VARS { _TE_MenuCaption_VARS }, accel, getApp()->getBorderColor()
            struct CMCo_s : CMC_s { // menu command
                FXString &accel; FXColor borderColor;
            };
            virtual void paintMenuCommand(CMCo_s c);
            
                #define _TE_MenuRadio_VARS { _TE_MenuCommand_VARS }, check, radioColor, getApp()->getBorderColor()
                struct CMR_s : CMCo_s { // menu radio
                    FXuchar &check; FXColor &radioColor; FXColor borderColor;
                };
                virtual void paintMenuRadio(CMR_s c);
                
                #define _TE_MenuCheck_VARS { _TE_MenuCommand_VARS }, check, boxColor, getApp()->getBorderColor()
                struct CMCh_s : CMCo_s { // menu check
                    FXuchar &check; FXColor &boxColor; FXColor borderColor;
                };
                virtual void paintMenuCheck(CMCh_s c);
                
        #define _TE_MenuSeparator_VARS { _TE_Window_VARS }, hiliteColor, shadowColor, getApp()->getBorderColor()
        struct CMS_s : CW_s { // menu separator
            FXColor &hiliteColor; FXColor &shadowColor; FXColor borderColor;
        };
        virtual void paintMenuSeparator(CMS_s c);
        
        #define _TE_Composite_VARS { _TE_Window_VARS }
        struct CC_s : CW_s { // composite
        };
        
            #define _TE_Packer_VARS { _TE_Composite_VARS }, baseColor, hiliteColor, shadowColor, borderColor, padtop, padbottom, padleft, padright, hspacing, vspacing, border
            struct CP_s : CC_s { // packer
                FXColor &baseColor; FXColor &hiliteColor; FXColor &shadowColor; FXColor &borderColor; FXint &padtop; FXint &padbottom; FXint &padleft; FXint &padright; FXint &hspacing; FXint &vspacing; FXint &border;
            };
            virtual void paintPacker(CP_s c);
            virtual void drawBorderRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawRaisedRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawSunkenRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawRidgeRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawGrooveRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawDoubleRaisedRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawDoubleSunkenRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h);
            virtual void drawFrame(CP_s c, FXint x, FXint y, FXint w, FXint h);
            
                #define _TE_GroupBox_VARS { _TE_Packer_VARS }, label, font, textColor
                struct CGB_s : CP_s { // group box
                    FXString &label; FXFont* &font; FXColor &textColor;
                };
                virtual void paintGroupBox(CGB_s c);
        
            #define _TE_ScrollArea_VARS { _TE_Composite_VARS }, viewport_w, viewport_h, pos_x, pos_y
            struct CSA_s : CC_s {
                FXint &viewport_w; FXint &viewport_h; FXint &pos_x; FXint &pos_y;
            };

                #define _TE_TreeList_VARS { _TE_ScrollArea_VARS }, font, textColor, selbackColor, seltextColor, lineColor, indent, x, y, w, h
                struct CTL_s : CSA_s {
                    FXFont* &font; FXColor &textColor; FXColor &selbackColor; FXColor &seltextColor; FXColor &lineColor; FXint &indent; FXint xx; FXint yy; FXint ww; FXint hh;
                };

                    #define _TE_TreeItem_VARS { _TE_TreeList_VARS }, NULL!=item->parent, item->hasItems() || item->getFirst(), item->hasFocus(), item->isSelected(), item->isExpanded(), item->label, item->openIcon, item->closedIcon, item->state, item->x, item->y
                    struct CTrI_s : CTL_s {
                        FXbool hasParent; FXbool hasItems; FXbool iFocused; FXbool selected; FXbool expanded; FXString &label; FXIcon* &openIcon; FXIcon* &closedIcon; FXuint &state; FXint &x; FXint &y;
                    };
                    virtual void paintTreeItem(CTrI_s c);

            #define _TE_ToolTip_VARS { _TE_Composite_VARS }, label, font, textColor
            struct CT_s : CC_s {
                FXString &label; FXFont* &font; FXColor &textColor;
            };
            virtual void paintToolTip(CT_s c);

        #define _TE_ScrollBar_VARS { _TE_Window_VARS }, range, page, line, pos, barsize, thumbsize, thumbpos, hiliteColor, shadowColor, borderColor, arrowColor, getApp()->reg().readColorEntry("SETTINGS", "scrollbarcolor", FXRGB(237, 233, 227)), dragpoint, mode
        struct CSB_s : CW_s { // scrollbar
            FXint &range; FXint &page; FXint &line; FXint &pos; FXint &barsize; FXint &thumbsize; FXint &thumbpos; FXColor &hiliteColor; FXColor &shadowColor; FXColor &borderColor; FXColor &arrowColor; FXColor scrollbarcolor; FXint &dragpoint; FXuchar &mode;
        };
        virtual void paintScrollBar(CSB_s c);
        virtual void drawScrollBarButton(CSB_s c,FXint x,FXint y,FXint w,FXint h, FXbool down);
        virtual void drawScrollBarLeftArrow(CSB_s c,FXint x,FXint y,FXint w,FXint h, FXbool down);
        virtual void drawScrollBarRightArrow(CSB_s c,FXint x,FXint y,FXint w,FXint h, FXbool down);
        virtual void drawScrollBarUpArrow(CSB_s c,FXint x,FXint y,FXint w,FXint h, FXbool down);
        virtual void drawScrollBarDownArrow(CSB_s c,FXint x,FXint y,FXint w,FXint h, FXbool down);

        #define _TE_DragCorner_VARS { _TE_Window_VARS }, hiliteColor, shadowColor, oldw, oldh, xoff, yoff, getApp()->getBorderColor()
        struct CDC_s : CW_s { // drag corner
             FXColor &hiliteColor; FXColor &shadowColor; FXint &oldw; FXint &oldh; FXint &xoff; FXint &yoff; FXColor borderColor;
        };
        virtual void paintDragCorner(CDC_s c);

    // copied from FXWindow.h
    enum {
        FLAG_SHOWN        = 0x00000001,
        FLAG_ENABLED      = 0x00000002,
        FLAG_UPDATE       = 0x00000004,
        FLAG_DROPTARGET   = 0x00000008,
        FLAG_FOCUSED      = 0x00000010,
        FLAG_DIRTY        = 0x00000020,
        FLAG_RECALC       = 0x00000040,
        FLAG_TIP          = 0x00000080,
        FLAG_HELP         = 0x00000100,
        FLAG_DEFAULT      = 0x00000200,
        FLAG_INITIAL      = 0x00000400,
        FLAG_SHELL        = 0x00000800,
        FLAG_ACTIVE       = 0x00001000,
        FLAG_PRESSED      = 0x00002000,
        FLAG_KEY          = 0x00004000,
        FLAG_CARET        = 0x00008000,
        FLAG_CHANGED      = 0x00010000,
        FLAG_LASSO        = 0x00020000,
        FLAG_TRYDRAG      = 0x00040000,
        FLAG_DODRAG       = 0x00080000,
        FLAG_SCROLLINSIDE = 0x00100000,
        FLAG_SCROLLING    = 0x00200000,
        FLAG_OWNED        = 0x00400000
    };

    // copied from FXScrollBar.h
    enum {
        MODE_NONE,
        MODE_INC,
        MODE_DEC,
        MODE_PAGE_INC,
        MODE_PAGE_DEC,
        MODE_DRAG,
        MODE_FINE_DRAG
    };

    // copied from FXTreeList.h
    enum {
        SELECTED        = 1,        /// Selected
        FOCUS           = 2,        /// Focus
        DISABLED        = 4,        /// Disabled
        OPENED          = 8,        /// Opened
        EXPANDED        = 16,       /// Expanded
        HASITEMS        = 32,       /// Has virtual subitems
        DRAGGABLE       = 64,       /// Draggable
        OPENICONOWNED   = 128,      /// Open icon owned by item
        CLOSEDICONOWNED = 256       /// Close icon owned by item
    };

    // copied from FXHeader.h
    enum {
        HEADER_ARROW_NONE = 0,     /// No arrow
        HEADER_ARROW_UP   = 1,     /// Arrow pointing up
        HEADER_ARROW_DOWN = 2,     /// Arrow pointing down
        PRESSED    = 4,     /// Pressed down
        RIGHT      = 8,     /// Align on right
        LEFT       = 16,    /// Align on left
        CENTER_X   = 0,     /// Aling centered horizontally (default)
        TOP        = 32,    /// Align on top
        BOTTOM     = 64,    /// Align on bottom
        CENTER_Y   = 0,     /// Aling centered vertically (default)
        BEFORE     = 128,   /// Icon before the text
        AFTER      = 256,   /// Icon after the text
        ABOVE      = 512,   /// Icon above the text
        BELOW      = 1024   /// Icon below the text
    };

    // copied from FXArrowButton.h
    enum {
        ARROW_NONE     = 0,       // No arrow
        ARROW_UP       = 0x00080000,  // Arrow points up
        ARROW_DOWN     = 0x00100000,  // Arrow points down
        ARROW_LEFT     = 0x00200000,  // Arrow points left
        ARROW_RIGHT    = 0x00400000,  // Arrow points right
        ARROW_AUTO     = 0x00800000,  // Automatically fire when hovering mouse over button
        ARROW_REPEAT   = 0x01000000,  // Button repeats if held down
        ARROW_AUTOGRAY = 0x02000000,  // Automatically gray out when not updated
        ARROW_AUTOHIDE = 0x04000000,  // Automatically hide when not updated
        ARROW_TOOLBAR  = 0x08000000,  // Button is toolbar-style
        ARROW_NORMAL   = FRAME_RAISED|FRAME_THICK|ARROW_UP
    };
};

class ModernEngine : public ThemeEngine {
public:
    void paintButton(CB_s c) override;
    void paintLabel(CL_s c) override;
    void paintCheckButton(CCB_s c) override;
    void paintTextField(CTF_s c) override;
    void paintToggleButton(CTB_s c) override;
    void paintScrollBar(CSB_s c) override;
    void paintMenuTitle(CMT_s c) override;
    void paintRadioButton(CRB_s c) override;
    void paintMenuButton(CMB_s c) override;
    void paintArrowButton(CAB_s c) override;
    void drawProgressBarInterior(CPB_s c) override;
    void paintProgressBar(CPB_s c) override;
    void paintMenuRadio(CMR_s c) override;
    void paintMenuCheck(CMCh_s c) override;
    void paintHeaderItem(CHI_s c) override;
    void paintMenuSeparator(CMS_s c) override;
    void paintTabItem(CTI_s c) override;
    void paintToolBarGrip(CTBG_s c) override;
    void paintSeparator(CS_s c) override;
    void paintMenuCommand(CMCo_s c) override;
    void paintGroupBox(CGB_s c) override;
    void drawGrooveRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h) override;
    void drawGrooveRectangle(CP_s c, FXint x, FXint y, FXint w, FXint h) override;
    void paintDragCorner(CDC_s c) override;
    void drawSliderHead(CSl_s c, FXint x, FXint y, FXint w, FXint h) override;
    void paintSlider(CSl_s c) override;
    void paintOptionMenu(COM_s c) override;
};

class Gtk2Engine : public ModernEngine {
public:
    void paintWindow(CW_s c) override;
    void paintButton(CB_s c) override;
    void paintToggleButton(CTB_s c) override;
    void paintArrowButton(CAB_s c) override;
    void paintMenuButton(CMB_s c) override;
    void paintTextField(CTF_s c) override;
    void drawCursor(CTF_s c, FXuint state) override;
    void paintCheckButton(CCB_s c) override;
    void paintRadioButton(CRB_s c) override;
    void paintOptionMenu(COM_s c) override;
    void paintMenuCommand(CMCo_s c) override;
    void paintMenuCheck(CMCh_s c) override;
    void paintMenuRadio(CMR_s c) override;
    void paintMenuCascade(CMCa_s c) override;
    void paintMenuSeparator(CMS_s c) override;
    void paintMenuTitle(CMT_s c) override;
    void paintTreeItem(CTrI_s c) override;
    void paintScrollBar(CSB_s c) override;
    void paintTabItem(CTI_s c) override;
    void paintDragCorner(CDC_s c) override;
    void paintSlider(CSl_s c) override;
    void paintProgressBar(CPB_s c) override;
    void drawProgressBarInterior(CPB_s c) override;
    void paintHeaderItem(CHI_s c) override;
};
