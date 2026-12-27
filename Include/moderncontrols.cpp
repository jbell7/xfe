// This file contains FOX functions redefinitions
// These are used to implement modern controls (rounded buttons with gradients and other effects)
// Modern controls are obtained mainly by redefining the onPaint() functions for various widgets

#include "ThemeEngine.h"

static Gtk2Engine te;

// Integer UI scaling factor
extern FXfloat scalefloat;

// repaint widgets on mouseover

long FXButton::onEnter(FXObject* sender, FXSelector sel, void* ptr)
{
    FXLabel::onEnter(sender, sel, ptr);
    if (isEnabled())
    {
        if((flags&FLAG_PRESSED) && (state!=STATE_ENGAGED)) setState(STATE_DOWN);
        update();
    }
    return 1;
}

long FXButton::onLeave(FXObject* sender, FXSelector sel, void* ptr)
{
    FXLabel::onLeave(sender, sel, ptr);
    if (isEnabled())
    {
        if((flags&FLAG_PRESSED) && (state!=STATE_ENGAGED)) setState(STATE_UP);
        update();
    }
    return 1;
}

// blink the cursor
long FXTextField::onBlink(FXObject*,FXSelector,void*)
{
    drawCursor(flags);
    flags^= FLAG_CARET;
    getApp()->addTimeout(this, ID_BLINK, getApp()->getBlinkSpeed());
    return 0;
}

// redirect onPaint() functions to the theme engine

_TE_REDEF_PAINT(Window)
_TE_REDEF_PAINT(Frame)
_TE_REDEF_PAINT(Label)
_TE_REDEF_PAINT(Button)
_TE_REDEF_PAINT(ToggleButton)
_TE_REDEF_PAINT(CheckButton)
_TE_REDEF_PAINT(RadioButton)
_TE_REDEF_PAINT(MenuButton)
_TE_REDEF_PAINT(TabItem)
_TE_REDEF_PAINT(ToolBarGrip)
_TE_REDEF_PAINT(ArrowButton)
_TE_REDEF_PAINT(Separator)
_TE_REDEF_PAINT(MenuCaption)
_TE_REDEF_PAINT(MenuTitle)
_TE_REDEF_PAINT(MenuCommand)
_TE_REDEF_PAINT(MenuRadio)
_TE_REDEF_PAINT(MenuCheck)
_TE_REDEF_PAINT(MenuSeparator)
_TE_REDEF_PAINT(MenuCascade)
_TE_REDEF_PAINT(Packer)
_TE_REDEF_PAINT(GroupBox)
_TE_REDEF_PAINT(ToolTip)
_TE_REDEF_PAINT(DragCorner)
_TE_REDEF_PAINT(TextField)
_TE_REDEF_PAINT(ScrollBar)
_TE_REDEF_PAINT(Slider)
_TE_REDEF_PAINT(Option)
_TE_REDEF_PAINT(OptionMenu)
_TE_REDEF_PAINT(7Segment)
_TE_REDEF_PAINT(Dial)
_TE_REDEF_PAINT(Knob)

// repaint progress bar every frame because some gtk2 engines animate it

long FXProgressBar::onPaint(FXObject*, FXSelector, void* ptr)
{
    FXEvent* ev = (FXEvent*)ptr;
    FXDCWindow dc((FXDrawable*)this, ev);
    te.paintProgressBar( { _TE_ProgressBar_VARS } );
    update();
    return 1;
}

// same as in FXSlider.cpp, but with the rect removed from update() to avoid artifacts

long FXSlider::onMotion(FXObject*,FXSelector,void* ptr){
  FXEvent *event=(FXEvent*)ptr;
  FXint xx,yy,ww,hh,lo,hi,p,h,travel;
  if(!isEnabled()) return 0;
  if(flags&FLAG_PRESSED){
    yy=border+padtop+2;
    xx=border+padleft+2;
    hh=height-(border<<1)-padtop-padbottom-4;
    ww=width-(border<<1)-padleft-padright-4;
    if(options&SLIDER_VERTICAL){
      h=event->win_y-dragpoint;
      travel=hh-headsize;
      if(h<yy) h=yy;
      if(h>yy+travel) h=yy+travel;
      if(h!=headpos){
        FXMINMAX(lo,hi,headpos,h);
        headpos=h;
        update();
        }
      if(travel>0)
        p=range[0]+((range[1]-range[0])*(yy+travel-h)+travel/2)/travel;    // Use rounding!!
      else
        p=range[0];
      }
    else{
      h=event->win_x-dragpoint;
      travel=ww-headsize;
      if(h<xx) h=xx;
      if(h>xx+travel) h=xx+travel;
      if(h!=headpos){
        FXMINMAX(lo,hi,headpos,h);
        headpos=h;
        update();
        }
      if(travel>0)
        p=range[0]+((range[1]-range[0])*(h-xx)+travel/2)/travel;    // Use rounding!!
      else
        p=range[0];
      }
    if(p<range[0]) p=range[0];
    if(p>range[1]) p=range[1];
    if(pos!=p){
      pos=p;
      flags|=FLAG_CHANGED;
      if(target) target->tryHandle(this,FXSEL(SEL_CHANGED,message),(void*)(FXival)pos);
      }
    return 1;
    }
  return 0;
  }

// FXTreeList uses a private linked list in FXTreeItem
long FXTreeList::onPaint(FXObject*, FXSelector, void* ptr)
{
    FXEvent* ev = (FXEvent*)ptr;
    FXDCWindow dc((FXDrawable*)this,ev);

    FXTreeItem* item = firstitem;
    FXTreeItem* p;
    FXint yh,xh,x,y,w,h,xp,hh;
    x = pos_x;
    y = pos_y;

    if (options&TREELIST_ROOT_BOXES)
        x += 4 + indent;

    dc.setForeground(backColor);
    dc.fillRectangle(0, 0, width, height);

    while (item && y < ev->rect.y + ev->rect.h)
    {
        w = item->getWidth(this);
        h = item->getHeight(this);

        if (ev->rect.y <= y+h)
        {
            // paint tree item
            te.paintTreeItem( { _TE_TreeItem_VARS } );

            // dotted lines for trees
            if (options&TREELIST_SHOWS_LINES)
            {
                hh=h/2;
                yh=y+hh+1;
                xh=x-indent+(SIDE_SPACING/2);
                p=item->parent;
                xp=xh;

                dc.setForeground(lineColor);
                dc.setBackground(backColor);
                dc.setStipple(STIPPLE_GRAY,pos_x&1,pos_y&1);
                dc.setFillStyle(FILL_OPAQUESTIPPLED);
                while (p)
                {
                    xp-=(indent+p->getHeight(this)/2);
                    if(p->next) dc.fillRectangle(xp,y,1,h);
                    p=p->parent;
                }
                if ((options&TREELIST_SHOWS_BOXES) && (item->hasItems() || item->getFirst()))
                {
                    if(item->prev || item->parent) dc.fillRectangle(xh,y,1,yh-y-HALFBOX_SIZE-1);
                    if(item->next) dc.fillRectangle(xh,yh+HALFBOX_SIZE,1,y+h-yh-HALFBOX_SIZE);
                }
                else
                {
                    if (item->prev || item->parent)
                        dc.fillRectangle(xh,y,1,hh);
                    if (item->next) dc.fillRectangle(xh,yh,1,h);
                        dc.fillRectangle(xh,yh,x+(SIDE_SPACING/2)-2-xh,1);
                }
                dc.setFillStyle(FILL_SOLID);
            }
        }

        y+=h;

        // Move on to the next item
        if(item->first && ((options&TREELIST_AUTOSELECT) || item->isExpanded())){
            x += (indent+h/2);
            item = item->first;
            continue;
        }
        while(!item->next && item->parent){
            item = item->parent;
            x -= (indent+item->getHeight(this)/2);
        }
        item = item->next;
    }
    return 1;
}

// FXHeader uses a private linked list in FXHeaderItem
long FXHeader::onPaint(FXObject*, FXSelector, void* ptr)
{
    FXEvent *ev = (FXEvent*)ptr;
    FXDCWindow dc((FXDrawable*)this, ev);
    FXint x,y,w,h,i,ilo,ihi;

    // Set font
    dc.setFont(font);

    // Paint background
    dc.setForeground(backColor);
    dc.fillRectangle(ev->rect.x, ev->rect.y, ev->rect.w, ev->rect.h);

    // Vertical
    if(options&HEADER_VERTICAL){

        // Determine affected items
        ilo = getItemAt(ev->rect.y);
        ihi = getItemAt(ev->rect.y+ev->rect.h);

        // Fragment below first item
        if (ilo < 0) {
            y=pos;
            if (0 < items.no()) {
                y=pos+items[0]->getPos();
            }
            if (0 < y) {
                if (options&FRAME_THICK)
                    te.drawDoubleRaisedRectangle({ _TE_Frame_VARS },0,0,width,y);
                else if (options&FRAME_RAISED)
                    te.drawRaisedRectangle({ _TE_Frame_VARS },0,0,width,y);
            }
            ilo=0;
        }

        // Fragment above last item
        if (ihi >= items.no()) {
            y=pos;
            if (0 < items.no()) {
                y=pos+items[items.no()-1]->getPos()+items[items.no()-1]->getSize();
            }
            if (y < height) {
                if (options&FRAME_THICK)
                    te.drawDoubleRaisedRectangle({ _TE_Frame_VARS },x,y,width,height-y);
                else if (options&FRAME_RAISED)
                    te.drawRaisedRectangle({ _TE_Frame_VARS },x,y,width,height-y);
            }
            ihi=items.no()-1;
        }

        // Draw only affected items
        x = 0, w = width;
        for (i=ilo; i<=ihi; i++) {
            y=pos+items[i]->getPos();
            h=items[i]->getSize();
            te.paintHeaderItem({ _TE_HeaderItem_VARS });
        }
    } else { // Horizontal

        // Determine affected items
        ilo = getItemAt(ev->rect.x);
        ihi = getItemAt(ev->rect.x+ev->rect.w);

        // Fragment below first item
        if (ilo < 0) {
            x=pos;
            if (0 < items.no()) {
                x=pos+items[0]->getPos();
            }
            if (0 < x) {
                if (options&FRAME_THICK)
                    te.drawDoubleRaisedRectangle({ _TE_Frame_VARS },0,0,x,height);
                else if (options&FRAME_RAISED)
                    te.drawRaisedRectangle({ _TE_Frame_VARS },0,0,x,height);
            }
            ilo=0;
        }

        // Fragment above last item
        if (ihi >= items.no()) {
            x=pos;
            if (0 < items.no()) {
                x=pos+items[items.no()-1]->getPos()+items[items.no()-1]->getSize();
            }
            if (x < width) {
                if (options&FRAME_THICK)
                    te.drawDoubleRaisedRectangle({ _TE_Frame_VARS },x,y,width-x,height);
                else if (options&FRAME_RAISED)
                    te.drawRaisedRectangle({ _TE_Frame_VARS },x,y,width-x,height);
            }
            ihi=items.no()-1;
        }

        // Draw only the affected items
        y = 0, h = height;
        for (i=ilo; i<=ihi; i++) {
            x=pos+items[i]->getPos();
            w=items[i]->getSize();
            te.paintHeaderItem({ _TE_HeaderItem_VARS });
        }
    }
    return 1;
}

// !!! Small hack to set the minimum length of the scrollbar button to barsize*2 instead of barsize/2 !!!
void FXScrollBar::setPosition(int p)
{
    int total, travel, lo, hi, l, h;

    pos = p;
    if (pos < 0)
    {
        pos = 0;
    }
    if (pos > (range - page))
    {
        pos = range - page;
    }
    lo = thumbpos;
    hi = thumbpos + thumbsize;
    if (options & SCROLLBAR_HORIZONTAL)
    {
        total = width - height - height;
        thumbsize = (total * page) / range;
        // !!! Hack to change the minimum button size !!!
        if (thumbsize < (barsize << 1))
        {
            thumbsize = (barsize << 1);
        }
        // !!! End of hack !!!
        travel = total - thumbsize;
        if (range > page)
        {
            thumbpos = height + (int)((((double)pos) * travel) / (range - page));
        }
        else
        {
            thumbpos = height;
        }
        l = thumbpos;
        h = thumbpos + thumbsize;
        if ((l != lo) || (h != hi))
        {
            update(FXMIN(l, lo), 0, FXMAX(h, hi) - FXMIN(l, lo), height);
        }
    }
    else
    {
        total = height - width - width;
        thumbsize = (total * page) / range;
        // !!! Hack to change the minimum button size !!!
        if (thumbsize < (barsize << 1))
        {
            thumbsize = (barsize << 1);
        }
        // !!! End of hack !!!
        travel = total - thumbsize;
        if (range > page)
        {
            thumbpos = width + (int)((((double)pos) * travel) / (range - page));
        }
        else
        {
            thumbpos = width;
        }
        l = thumbpos;
        h = thumbpos + thumbsize;
        if ((l != lo) || (h != hi))
        {
            update(0, FXMIN(l, lo), width, FXMAX(h, hi) - FXMIN(l, lo));
        }
    }
}

// Paint icon as gray instead of sunken and support dark theme
void FXDCWindow::drawIconSunken(const FXIcon* icon, FXint dx, FXint dy)
{
    if (!surface)
    {
        fxerror("FXDCWindow::drawIconSunken: DC not connected to drawable.\n");
    }
    if (!icon || !icon->id() || !icon->etch)
    {
        fxerror("FXDCWindow::drawIconSunken: illegal icon specified.\n");
    }
    XGCValues gcv;

    FXColor basecolor = getApp()->getBaseColor();

    // !!! Hack here !!!
    FXColor backcolor = getApp()->getBackColor();
    FXuint rk = FXREDVAL(backcolor);
    FXuint gk = FXREDVAL(backcolor);
    FXuint bk = FXREDVAL(backcolor);

    FXuint r = FXREDVAL(basecolor);
    FXuint g = FXGREENVAL(basecolor);
    FXuint b = FXBLUEVAL(basecolor);

    FXColor clr;
    if ((rk + gk + bk) / 3 < 125)
    {
        clr = FXRGB(FXMIN(1.5 * r, 255), FXMIN(1.5 * g, 255), FXMIN(1.5 * b, 255));
    }
    else
    {
        clr = FXRGB(0.8 * r, 0.8 * g, 0.8 * b);
    }

    // Erase to black
    gcv.background = 0;
    gcv.foreground = 0xffffffff;
    gcv.function = BLT_NOT_SRC_AND_DST;
    XChangeGC(DISPLAY(getApp()), (GC)ctx, GCForeground | GCBackground | GCFunction, &gcv);
    XCopyPlane(DISPLAY(getApp()), icon->etch, surface->id(), (GC)ctx, 0, 0, icon->width,
               icon->height, dx + 1, dy + 1, 1);

    // Paint gray part
    gcv.function = BLT_SRC_OR_DST;
    gcv.foreground = visual->getPixel(clr);
    XChangeGC(DISPLAY(getApp()), (GC)ctx, GCForeground | GCFunction, &gcv);
    XCopyPlane(DISPLAY(getApp()), icon->etch, surface->id(), (GC)ctx, 0, 0, icon->width,
               icon->height, dx + 1, dy + 1, 1);

    // Restore stuff
    gcv.foreground = devfg;
    gcv.background = devbg;
    gcv.function = rop;
    XChangeGC(DISPLAY(getApp()), (GC)ctx, GCForeground | GCBackground | GCFunction, &gcv);
}

// override draw functions

void FXFrame::drawBorderRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawBorderRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawRaisedRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawRaisedRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawSunkenRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawSunkenRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawRidgeRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawRidgeRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawGrooveRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawGrooveRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawDoubleRaisedRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawGrooveRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawDoubleSunkenRectangle(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawGrooveRectangle({ _TE_Frame_VARS }, x, y, w, h);
}

void FXFrame::drawFrame(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawFrame({ _TE_Frame_VARS }, x, y, w, h);
}

void FX7Segment::drawCells(FXDCWindow &dc,FXint x,FXint y,FXint cw,FXint ch)
{
    FXEvent* ev = NULL;
    te.drawCells({ _TE_7Segment_VARS }, x, y, cw, ch);
}

void FX7Segment::drawSegments(FXDCWindow &dc,FXint x,FXint y,FXint w,FXint h,FXuint segments)
{
    FXEvent* ev = NULL;
    te.drawSegments({ _TE_7Segment_VARS }, x, y, w, h, segments);
}

void FXTextField::drawTextRange(FXDCWindow& dc,FXint fm,FXint to)
{
    FXEvent* ev = NULL;
    te.drawTextRange({ _TE_TextField_VARS }, fm, to);
}

void FXTextField::drawTextFragment(FXDCWindow& dc,FXint x,FXint y,FXint fm,FXint to)
{
    FXEvent* ev = NULL;
    te.drawTextFragment({ _TE_TextField_VARS }, x, y, fm, to);
}

void FXTextField::drawPWDTextFragment(FXDCWindow& dc,FXint x,FXint y,FXint fm,FXint to)
{
    FXEvent* ev = NULL;
    te.drawPWDTextFragment({ _TE_TextField_VARS }, x, y, fm, to);
}

void FXTextField::drawCursor(FXuint state)
{
    FXDCWindow dc(this);
    FXEvent* ev = NULL;
    te.drawCursor({ _TE_TextField_VARS }, state);
}

void FXProgressBar::drawInterior(FXDCWindow& dc)
{
    FXEvent* ev = NULL;
    te.drawProgressBarInterior({ _TE_ProgressBar_VARS });
}

void FXSlider::drawSliderHead(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawSliderHead({ _TE_Slider_VARS }, x, y, w, h);
}

void FXSlider::drawVertTicks(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawVertTicks({ _TE_Slider_VARS }, x, y, w, h);
}

void FXSlider::drawHorzTicks(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h)
{
    FXEvent* ev = NULL;
    te.drawHorzTicks({ _TE_Slider_VARS }, x, y, w, h);
}

void FXMenuCascade::drawTriangle(FXDCWindow& dc,FXint l,FXint t,FXint x,FXint b)
{
    FXEvent* ev = NULL;
    te.drawMenuCascadeTriangle({ _TE_MenuCascade_VARS }, l, t, x, b);
}

void FXScrollBar::drawButton(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h,FXbool down)
{
    FXEvent* ev = NULL;
    te.drawScrollBarButton({ _TE_ScrollBar_VARS }, x, y, w, h, down);
}

void FXScrollBar::drawRightArrow(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h,FXbool down)
{
    FXEvent* ev = NULL;
    te.drawScrollBarRightArrow({ _TE_ScrollBar_VARS }, x, y, w, h, down);
}

void FXScrollBar::drawUpArrow(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h,FXbool down)
{
    FXEvent* ev = NULL;
    te.drawScrollBarUpArrow({ _TE_ScrollBar_VARS }, x, y, w, h, down);
}

void FXScrollBar::drawDownArrow(FXDCWindow& dc,FXint x,FXint y,FXint w,FXint h,FXbool down)
{
    FXEvent* ev = NULL;
    te.drawScrollBarDownArrow({ _TE_ScrollBar_VARS }, x, y, w, h, down);
}

// factore scalefloat in getDefaultWidth/getDefaultHeight functions

FXint FXCheckButton::getDefaultWidth()
{
    FXint tw=0,s=0,w;
    if (!label.empty())
    {
        tw=labelWidth(label);
    }
    w = options & (ICON_AFTER_TEXT|ICON_BEFORE_TEXT) ? tw+32+s : FXMAX(tw,32);
    w*= scalefloat;
    return padleft + padright + w + (border<<1);
}

FXint FXCheckButton::getDefaultHeight()
{
    FXint th=0,h;
    if (!label.empty())
    {
        th=labelHeight(label);
    }
    h = options & (ICON_ABOVE_TEXT|ICON_BELOW_TEXT) ? th+13 : FXMAX(th,13);
    h*= scalefloat;
    return padtop + padbottom + h + (border<<1);
}

FXint FXRadioButton::getDefaultWidth()
{
    FXint tw=0,s=0,w;
    if (!label.empty())
    {
        tw=labelWidth(label);
    }
    w = options & (ICON_AFTER_TEXT|ICON_BEFORE_TEXT) ? tw+32+s : FXMAX(tw,32);
    return (padleft + padright + w + (border<<1)) * scalefloat;
}

FXint FXRadioButton::getDefaultHeight()
{
    FXint th=0,h;
    if (!label.empty())
    {
        th=labelHeight(label);
    }
    h = options & (ICON_ABOVE_TEXT|ICON_BELOW_TEXT) ? th+13 : FXMAX(th,13);
    return (padtop + padbottom + h + (border<<1)) * scalefloat;
}

FXint FXLabel::getDefaultWidth(){
  FXint tw=0,iw=0,s=0,w;
  if(!label.empty()){
    tw=labelWidth(label);
    }
  if(icon){
    iw=icon->getWidth();
    }
  if(iw && tw) s=4;
  if(!(options&(ICON_AFTER_TEXT|ICON_BEFORE_TEXT))) w=FXMAX(tw,iw); else w=tw+iw+s;
  return (w+padleft+padright+(border<<1)) * scalefloat;
  }

FXint FXLabel::getDefaultHeight(){
  FXint th=0,ih=0,h;
  if(!label.empty()){
    th=labelHeight(label);
    }
  if(icon){
    ih=icon->getHeight();
    }
  if(!(options&(ICON_ABOVE_TEXT|ICON_BELOW_TEXT))) h=FXMAX(th,ih); else h=th+ih;
  return (h+padtop+padbottom+(border<<1)) * scalefloat;
  }

FXint FXComposite::getDefaultWidth(){
  FXWindow *child;
  FXint t,w=0;
  for(child=getFirst(); child; child=child->getNext()){
    if(child->shown()){
      t=child->getX()+child->getWidth();
      if(w<t) w=t;
      }
    }
  return w * scalefloat;
  }

FXint FXComposite::getDefaultHeight(){
  FXWindow *child;
  FXint t,h=0;
  for(child=getFirst(); child; child=child->getNext()){
    if(child->shown()){
      t=child->getY()+child->getHeight();
      if(h<t) h=t;
      }
    }
  return h * scalefloat;
  }

FXint FXSlider::getDefaultWidth(){
  FXint w;
  if(options&SLIDER_VERTICAL){
    if(options&SLIDER_INSIDE_BAR) w=4+headsize/2;
    else if(options&(SLIDER_ARROW_LEFT|SLIDER_ARROW_RIGHT)) w=slotsize+MINOVERHANG*2+headsize/2;
    else w=slotsize+MINOVERHANG*2;
    if(options&SLIDER_TICKS_LEFT) w+=TICKSIZE;
    if(options&SLIDER_TICKS_RIGHT) w+=TICKSIZE;
    }
  else{
    w=headsize+4;
    }
  return (w+padleft+padright+(border<<1)) * scalefloat;
  }

FXint FXSlider::getDefaultHeight(){
  FXint h;
  if(options&SLIDER_VERTICAL){
    h=headsize+4;
    }
  else{
    if(options&SLIDER_INSIDE_BAR) h=4+headsize/2;
    else if(options&(SLIDER_ARROW_UP|SLIDER_ARROW_DOWN)) h=slotsize+2*MINOVERHANG+headsize/2;
    else h=slotsize+MINOVERHANG*2;
    if(options&SLIDER_TICKS_TOP) h+=TICKSIZE;
    if(options&SLIDER_TICKS_BOTTOM) h+=TICKSIZE;
    }
  return (h+padtop+padbottom+(border<<1)) * scalefloat;
  }
