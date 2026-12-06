
#include <fx.h>
#include "i18n.h"
#include "xfedefs.h"
#include "ThemeEngine.h"

// Xfe's theme

// Threshold used to check if dark theme
#define DARK_COLOR_THRESHOLD    125

// Lightness factor for disabled text in dark theme
#define DARK_DISABLED_TEXT_LIGHTNESS 1.3


//
// Specific functions and macros
//


// These macros are used to simplify the code
// They draw a button with gradient effect in up or down state

#define DRAW_MODERN_BUTTON_UP                                                                              \
        c.dc.setForeground(c.backColor);                                                                       \
        c.dc.drawPoints(basebackground, 4);                                                                  \
                                                                                                           \
        c.dc.setForeground(bordercolor);                                                                     \
        c.dc.drawRectangle(2, 0, c.width - 5, 0);                                                              \
        c.dc.drawRectangle(2, c.height - 1, c.width - 5, c.height - 1);                                            \
        c.dc.drawRectangle(0, 2, 0, c.height - 5);                                                             \
        c.dc.drawRectangle(c.width - 1, 2, 0, c.height - 5);                                                     \
        c.dc.drawPoints(bordercorners, 4);                                                                   \
        c.dc.setForeground(shadecolor);                                                                      \
        c.dc.drawPoints(bordershade, 16);                                                                    \
                                                                                                           \
        drawGradientRectangle(c, topcolor, bottomcolor, 2, 1, c.width - 4, c.height - 2);                     \
        c.dc.setForeground(topcolor);                                                                        \
        c.dc.drawRectangle(1, 3, 0, c.height - 7);                                                             \
        c.dc.setForeground(bottomcolor);                                                                     \
        c.dc.drawRectangle(c.width - 2, 3, 0, c.height - 7);


#define DRAW_MODERN_BUTTON_DOWN                                                                            \
        c.dc.setForeground(shadecolor);                                                                      \
        c.dc.fillRectangle(0, 0, c.width, c.height);                                                             \
                                                                                                           \
        c.dc.setForeground(c.backColor);                                                                       \
        c.dc.drawPoints(basebackground, 4);                                                                  \
                                                                                                           \
        c.dc.setForeground(bordercolor);                                                                     \
        c.dc.drawRectangle(2, 0, c.width - 5, 0);                                                              \
        c.dc.drawRectangle(2, c.height - 1, c.width - 5, c.height - 1);                                            \
        c.dc.drawRectangle(0, 2, 0, c.height - 5);                                                             \
        c.dc.drawRectangle(c.width - 1, 2, 0, c.height - 5);                                                     \
        c.dc.drawPoints(bordercorners, 4);                                                                   \
        c.dc.setForeground(shadecolor);                                                                      \
        c.dc.drawPoints(bordershade, 16);


#define DRAW_MODERN_BUTTON_DOWN_NO_BORDER                                                                  \
        FXuint rk = FXREDVAL(c.backColor);                                                                   \
        FXuint gk = FXGREENVAL(c.backColor);                                                                 \
        FXuint bk = FXBLUEVAL(c.backColor);                                                                  \
                                                                                                           \
        if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)                                                     \
        {                                                                                                  \
            shadecolor = FXRGB(FXMIN(1.3 * rk, 255), FXMIN(1.3 * gk, 255), FXMIN(1.3 * bk, 255));          \
        }                                                                                                  \
        c.dc.setForeground(shadecolor);                                                                      \
        c.dc.fillRectangle(0, 0, c.width, c.height);


#define INIT_MODERN                                                                                        \
        static FXbool init = true;                                                                         \
        static FXColor topcolor, bottomcolor, shadecolor, bordercolor;                                     \
                                                                                                           \
        FXPoint basebackground[4] = { FXPoint(0, 0), FXPoint(c.width - 1, 0), FXPoint(0, c.height - 1),        \
                                      FXPoint(c.width - 1, c.height - 1) };                                    \
        FXPoint bordershade[16] = { FXPoint(0, 1), FXPoint(1, 0), FXPoint(1, 2), FXPoint(2, 1),            \
                                    FXPoint(c.width - 2, 0), FXPoint(c.width - 1, 1), FXPoint(c.width - 3, 1),   \
                                    FXPoint(c.width - 2, 2), FXPoint(0, c.height - 2), FXPoint(1, c.height - 1), \
                                    FXPoint(1, c.height - 3), FXPoint(2, c.height - 2),                        \
                                    FXPoint(c.width - 1, c.height - 2), FXPoint(c.width - 2, c.height - 1),        \
                                    FXPoint(c.width - 2, c.height - 3), FXPoint(c.width - 3, c.height - 2)         \
        };                                                                                                 \
        FXPoint bordercorners[4] = { FXPoint(1, 1), FXPoint(1, c.height - 2), FXPoint(c.width - 2, 1),         \
                                     FXPoint(c.width - 2, c.height - 2) };                                     \
                                                                                                           \
        if (init)                                                                                          \
        {                                                                                                  \
            FXuint r = FXREDVAL(c.baseColor);                                                                \
            FXuint g = FXGREENVAL(c.baseColor);                                                              \
            FXuint b = FXBLUEVAL(c.baseColor);                                                               \
                                                                                                           \
            topcolor = FXRGB(FXMIN(1.1 * r, 255), FXMIN(1.1 * g, 255), FXMIN(1.1 * b, 255));               \
            (void)topcolor;             /* Trick to avoid unused variable compiler warning */              \
            bottomcolor = FXRGB(0.9 * r, 0.9 * g, 0.9 * b);                                                \
            (void)bottomcolor;          /* Trick to avoid unused variable compiler warning */              \
            shadecolor = FXRGB(0.9 * r, 0.9 * g, 0.9 * b);                                                 \
            bordercolor = FXRGB(0.5 * r, 0.5 * g, 0.5 * b);                                                \
                                                                                                           \
            init = false;                                                                                  \
        }

#define FRAME_MASK (FRAME_SUNKEN|FRAME_RAISED|FRAME_THICK)

void ThemeEngine::paintFrame(CF_s c)
{
	c.dc.setForeground(c.backColor);
	c.dc.fillRectangle(c.border, c.border, c.width-(c.border<<1), c.height-(c.border<<1));
	drawFrame(c, 0, 0, c.width, c.height);
}

void ThemeEngine::paintLabel(CL_s c)
{
    FXint tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;

    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(0, 0, c.width, c.height);
    if (!c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }
    if (c.icon)
    {
        iw = c.icon->getWidth();
        ih = c.icon->getHeight();
    }
    just_x(&c, tx, ix, tw, iw);
    just_y(&c, ty, iy, th, ih);
    if (c.icon)
    {
        if (c.enabled)
        {
            c.dc.drawIcon(c.icon, ix, iy);
        }
        else
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
    }
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        if (c.enabled)
        {
            c.dc.setForeground(c.textColor);
            drawLabel(c, tx + 1, ty + 1, tw, th);
        }
        else
        {
            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXuint r = FXREDVAL(c.borderColor);
            FXuint g = FXGREENVAL(c.borderColor);
            FXuint b = FXBLUEVAL(c.borderColor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * r, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * g, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * b, 255));
            }
            else
            {
                color = c.borderColor;
            }

            c.dc.setForeground(color);
            drawLabel(c, tx + 1, ty + 1, tw, th);
        }
    }
    drawFrame(static_cast<CF_s>(c), 0, 0, c.width, c.height);
}

void ThemeEngine::paintButton(CB_s c)
{
    // Initialize modern controls
    INIT_MODERN
    CL_s l = static_cast<CL_s>(c);

    int tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;

    // Button with nice gradient effect and rounded corners
    // Toolbar style
    if (c.options & BUTTON_TOOLBAR)
    {
        // Enabled and cursor inside, and up
        if (c.enabled && c.underCursor && (c.state == STATE_UP))
        {
            DRAW_MODERN_BUTTON_UP
        }
        // Enabled and cursor inside and down
        else if (c.enabled && c.underCursor && (c.state == STATE_DOWN))
        {
            DRAW_MODERN_BUTTON_DOWN
        }
        // Enabled and checked
        else if (c.enabled && (c.state == STATE_ENGAGED))
        {
            DRAW_MODERN_BUTTON_UP
        }
        // Disabled or unchecked or not under cursor
        else
        {
            // Down
            if (c.state == STATE_DOWN)
            {
                DRAW_MODERN_BUTTON_DOWN_NO_BORDER
            }
            else
            {
                c.dc.setForeground(c.backColor);
                c.dc.fillRectangle(0, 0, c.width, c.height);
            }
        }
    }
    // Normal style
    else
    {
        // Draw in up state if disabled or up
        if (!c.enabled || (c.state == STATE_UP))
        {
            DRAW_MODERN_BUTTON_UP
        }
        // Draw in down state if enabled and either checked or pressed
        else
        {
            DRAW_MODERN_BUTTON_DOWN
        }
    }

    // Place text & icon
    if (!c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }
    if (c.icon)
    {
        iw = c.icon->getWidth();
        ih = c.icon->getHeight();
    }

    just_x(&l, tx, ix, tw, iw);
    just_y(&l, ty, iy, th, ih);

    // Shift a bit when pressed
    if (c.state && (c.options & (FRAME_RAISED | FRAME_SUNKEN)))
    {
        ++tx;
        ++ty;
        ++ix;
        ++iy;
    }

    // Draw enabled state
    if (c.enabled)
    {
        if (c.icon)
        {
            c.dc.drawIcon(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            drawLabel(l, tx, ty, tw, th);
        }
        if (c.focused)
        {
            c.dc.drawFocusRectangle(c.border + 1, c.border + 1, c.width - 2 * c.border - 2, c.height - 2 * c.border - 2);
        }
    }
    // Draw grayed-out state
    else
    {
        if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);

            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXuint r = FXREDVAL(c.borderColor);
            FXuint g = FXGREENVAL(c.borderColor);
            FXuint b = FXBLUEVAL(c.borderColor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * r, 255), 
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * g, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * b, 255));
            }
            else
            {
                color = c.borderColor;
            }

            c.dc.setForeground(color);
            paintLabel(l);
        }
    }
}

void ThemeEngine::paintCheckButton(CCB_s c)
{
    // Initialize modern controls (here we don't use the macro)
    static FXbool init = true;
    static FXColor shadecolor, bordercolor;
    CL_s l = static_cast<CL_s>(c);

    if (init)
    {
        FXuint r = FXREDVAL(c.baseColor);
        FXuint g = FXGREENVAL(c.baseColor);
        FXuint b = FXBLUEVAL(c.baseColor);

        shadecolor = FXRGB(0.9 * r, 0.9 * g, 0.9 * b);
        bordercolor = FXRGB(0.5 * r, 0.5 * g, 0.5 * b);

        init = false;
    }

    FXint tw = 0, th = 0, tx, ty, ix, iy;

    // Figure text size
    if (!c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }

    // Placement
    just_x(&l, tx, ix, tw, c.scaleint * 13);
    just_y(&l, ty, iy, th, c.scaleint * 13);
    ix = FXMAX(ix, 0);
    iy = FXMAX(iy, 0);

    // Button with nice gradient effect and rounded corners
    // Widget background
    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.scaleint * c.ev->rect.w, c.scaleint * c.ev->rect.h);

    FXRectangle recs[4];

    // Check background
    recs[0].x = ix + 2 * c.scaleint;
    recs[0].y = iy + 2 * c.scaleint;
    recs[0].w = 9 * c.scaleint;
    recs[0].h = 9 * c.scaleint;
    if ((c.check == MAYBE) || !c.enabled)
    {
        c.dc.setForeground(c.baseColor);
    }
    else
    {
        c.dc.setForeground(c.boxColor);
    }
    c.dc.fillRectangles(recs, 1);

    // Check border
    recs[0].x = ix + 2 * c.scaleint;
    recs[0].y = iy + 1 * c.scaleint;
    recs[0].w = 9 * c.scaleint;
    recs[0].h = 1 * c.scaleint;
    recs[1].x = ix + 2 * c.scaleint;
    recs[1].y = iy + 11 * c.scaleint;
    recs[1].w = 9 * c.scaleint;
    recs[1].h = 1 * c.scaleint;
    recs[2].x = ix + 1 * c.scaleint;
    recs[2].y = iy + 2 * c.scaleint;
    recs[2].w = 1 * c.scaleint;
    recs[2].h = 9 * c.scaleint;
    recs[3].x = ix + 11 * c.scaleint;
    recs[3].y = iy + 2 * c.scaleint;
    recs[3].w = 1 * c.scaleint;
    recs[3].h = 9 * c.scaleint;
    c.dc.setForeground(bordercolor);
    c.dc.fillRectangles(recs, 4);

    // Check border corners
    recs[0].x = ix + 1 * c.scaleint;
    recs[0].y = iy + 1 * c.scaleint;
    recs[0].w = 1 * c.scaleint;
    recs[0].h = 1 * c.scaleint;
    recs[1].x = ix + 11 * c.scaleint;
    recs[1].y = iy + 1 * c.scaleint;
    recs[1].w = 1 * c.scaleint;
    recs[1].h = 1 * c.scaleint;
    recs[2].x = ix + 1 * c.scaleint;
    recs[2].y = iy + 11 * c.scaleint;
    recs[2].w = 1 * c.scaleint;
    recs[2].h = 1 * c.scaleint;
    recs[3].x = ix + 11 * c.scaleint;
    recs[3].y = iy + 11 * c.scaleint;
    recs[3].w = 1 * c.scaleint;
    recs[3].h = 1 * c.scaleint;
    c.dc.setForeground(shadecolor);
    c.dc.fillRectangles(recs, 4);

    // Check color
    if ((c.check == MAYBE) || !c.enabled)
    {
        c.dc.setForeground(c.shadowColor);
    }
    else
    {
        c.dc.setForeground(c.checkColor);
    }

    // Show as +
    if (c.options & CHECKBUTTON_PLUS)
    {
        if (c.check != true)
        {
            c.dc.fillRectangle(ix + c.scaleint * 6, iy + c.scaleint * 4, 1 * c.scaleint, 5 * c.scaleint);
        }
        c.dc.fillRectangle(ix + c.scaleint * 4, iy + c.scaleint * 6, 5 * c.scaleint, 1 * c.scaleint);
    }
    // Show as v
    else
    {
        if (c.check != false)
        {
            FXRectangle recs[7];
            recs[0].x = ix + 3 * c.scaleint;
            recs[0].y = iy + 5 * c.scaleint;
            recs[0].w = 1 * c.scaleint;
            recs[0].h = 3 * c.scaleint;
            recs[1].x = ix + 4 * c.scaleint;
            recs[1].y = iy + 6 * c.scaleint;
            recs[1].w = 1 * c.scaleint;
            recs[1].h = 3 * c.scaleint;
            recs[2].x = ix + 5 * c.scaleint;
            recs[2].y = iy + 7 * c.scaleint;
            recs[2].w = 1 * c.scaleint;
            recs[2].h = 3 * c.scaleint;
            recs[3].x = ix + 6 * c.scaleint;
            recs[3].y = iy + 6 * c.scaleint;
            recs[3].w = 1 * c.scaleint;
            recs[3].h = 3 * c.scaleint;
            recs[4].x = ix + 7 * c.scaleint;
            recs[4].y = iy + 5 * c.scaleint;
            recs[4].w = 1 * c.scaleint;
            recs[4].h = 3 * c.scaleint;
            recs[5].x = ix + 8 * c.scaleint;
            recs[5].y = iy + 4 * c.scaleint;
            recs[5].w = 1 * c.scaleint;
            recs[5].h = 3 * c.scaleint;
            recs[6].x = ix + 9 * c.scaleint;
            recs[6].y = iy + 3 * c.scaleint;
            recs[6].w = 1 * c.scaleint;
            recs[6].h = 3 * c.scaleint;
            c.dc.fillRectangles(recs, 7);
        }
    }

    // Text
    if (!c.label.empty() && (c.label != " "))
    {
        c.dc.setFont(c.font);
        if (c.enabled)
        {
            c.dc.setForeground(c.textColor);
            drawLabel(l, tx, ty, tw, th);
            if (c.focused)
            {
                c.dc.drawFocusRectangle(tx - 1, ty - 1, tw + 2, th + 2);
            }
        }
        else
        {
            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXuint r = FXREDVAL(c.borderColor);
            FXuint g = FXGREENVAL(c.borderColor);
            FXuint b = FXBLUEVAL(c.borderColor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * r, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * g, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * b, 255));
            }
            else
            {
                color = c.borderColor;
            }

            c.dc.setForeground(color);
            drawLabel(l, tx, ty, tw, th);
        }
    }

    // Frame
    drawFrame(static_cast<CF_s>(c), 0, 0, c.width, c.height);
}

void ThemeEngine::paintRadioButton(CRB_s c)
{
    FXint tw = 0, th = 0, tx, ty, ix, iy;
    FXRectangle recs[6];
    CL_s l = static_cast<CL_s>(c);

    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    if (!c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }

    // Placement
    just_x(&l, tx, ix, tw, c.scaleint * 13);
    just_y(&l, ty, iy, th, c.scaleint * 13);
    ix = FXMAX(ix, 0);
    iy = FXMAX(iy, 0);

    // Inside
    recs[0].x = ix + 4 * c.scaleint;
    recs[0].y = iy + 2 * c.scaleint;
    recs[0].w = 4 * c.scaleint;
    recs[0].h = 1 * c.scaleint;
    recs[1].x = ix + 3 * c.scaleint;
    recs[1].y = iy + 3 * c.scaleint;
    recs[1].w = 6 * c.scaleint;
    recs[1].h = 1 * c.scaleint;
    recs[2].x = ix + 2 * c.scaleint;
    recs[2].y = iy + 4 * c.scaleint;
    recs[2].w = 8 * c.scaleint;
    recs[2].h = 4 * c.scaleint;
    recs[3].x = ix + 3 * c.scaleint;
    recs[3].y = iy + 8 * c.scaleint;
    recs[3].w = 6 * c.scaleint;
    recs[3].h = 1 * c.scaleint;
    recs[4].x = ix + 4 * c.scaleint;
    recs[4].y = iy + 9 * c.scaleint;
    recs[4].w = 4 * c.scaleint;
    recs[4].h = 1 * c.scaleint;

    if (!c.enabled) // fix by Daniel Gehriger (gehriger@linkcad.com)
    {
        c.dc.setForeground(c.baseColor);
    }
    else
    {
        c.dc.setForeground(c.diskColor);
    }
    c.dc.fillRectangles(recs, 5);

    // Radio button with modern appearance
    // Top left inside
    recs[0].x = ix + 4 * c.scaleint;
    recs[0].y = iy + 1 * c.scaleint;
    recs[0].w = 4 * c.scaleint;
    recs[0].h = 1 * c.scaleint;
    recs[1].x = ix + 2 * c.scaleint;
    recs[1].y = iy + 2 * c.scaleint;
    recs[1].w = 2 * c.scaleint;
    recs[1].h = 1 * c.scaleint;
    recs[2].x = ix + 8 * c.scaleint;
    recs[2].y = iy + 2 * c.scaleint;
    recs[2].w = 2 * c.scaleint;
    recs[2].h = 1 * c.scaleint;
    recs[3].x = ix + 2 * c.scaleint;
    recs[3].y = iy + 3 * c.scaleint;
    recs[3].w = 1 * c.scaleint;
    recs[3].h = 1 * c.scaleint;
    recs[4].x = ix + 1 * c.scaleint;
    recs[4].y = iy + 4 * c.scaleint;
    recs[4].w = 1 * c.scaleint;
    recs[4].h = 4 * c.scaleint;
    recs[5].x = ix + 2 * c.scaleint;
    recs[5].y = iy + 8 * c.scaleint;
    recs[5].w = 1 * c.scaleint;
    recs[5].h = 2 * c.scaleint;
    c.dc.setForeground(c.borderColor);
    c.dc.fillRectangles(recs, 6);

    // Bottom right inside
    recs[0].x = ix + 9 * c.scaleint;
    recs[0].y = iy + 3 * c.scaleint;
    recs[0].w = 1 * c.scaleint;
    recs[0].h = 1 * c.scaleint;
    recs[1].x = ix + 10 * c.scaleint;
    recs[1].y = iy + 4 * c.scaleint;
    recs[1].w = 1 * c.scaleint;
    recs[1].h = 4 * c.scaleint;
    recs[2].x = ix + 9 * c.scaleint;
    recs[2].y = iy + 8 * c.scaleint;
    recs[2].w = 1 * c.scaleint;
    recs[2].h = 1 * c.scaleint;
    recs[3].x = ix + 8 * c.scaleint;
    recs[3].y = iy + 9 * c.scaleint;
    recs[3].w = 2 * c.scaleint;
    recs[3].h = 1 * c.scaleint;
    recs[4].x = ix + 3 * c.scaleint;
    recs[4].y = iy + 9 * c.scaleint;
    recs[4].w = 1 * c.scaleint;
    recs[4].h = 1 * c.scaleint;
    recs[5].x = ix + 4 * c.scaleint;
    recs[5].y = iy + 10 * c.scaleint;
    recs[5].w = 4 * c.scaleint;
    recs[5].h = 1 * c.scaleint;
    c.dc.setForeground(c.borderColor);
    c.dc.fillRectangles(recs, 6);

    // Ball inside
    if (c.check != false)
    {
        recs[0].x = ix + 5 * c.scaleint;
        recs[0].y = iy + 4 * c.scaleint;
        recs[0].w = 2 * c.scaleint;
        recs[0].h = 1 * c.scaleint;
        recs[1].x = ix + 4 * c.scaleint;
        recs[1].y = iy + 5 * c.scaleint;
        recs[1].w = 4 * c.scaleint;
        recs[1].h = 2 * c.scaleint;
        recs[2].x = ix + 5 * c.scaleint;
        recs[2].y = iy + 7 * c.scaleint;
        recs[2].w = 2 * c.scaleint;
        recs[2].h = 1 * c.scaleint;
        if (c.enabled)
        {
            c.dc.setForeground(c.radioColor);
        }
        else
        {
            c.dc.setForeground(c.shadowColor);
        }
        c.dc.fillRectangles(recs, 3);
    }

    // Label
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        if (c.enabled)
        {
            c.dc.setForeground(c.textColor);
            drawLabel(l, tx, ty, tw, th);
            if (c.focused)
            {
                c.dc.drawFocusRectangle(tx - 1, ty - 1, tw + 2 * c.scaleint, th + 2);
            }
        }
        else
        {
            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXuint r = FXREDVAL(c.borderColor);
            FXuint g = FXGREENVAL(c.borderColor);
            FXuint b = FXBLUEVAL(c.borderColor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * r, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * g, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * b, 255));
            }
            else
            {
                color = c.borderColor;
            }

            c.dc.setForeground(color);
            drawLabel(l, tx, ty, tw, th);
        }
    }
    drawFrame(static_cast<CF_s>(c), 0, 0, c.width, c.height);
}

#define MENUBUTTONARROW_WIDTH     11
#define MENUBUTTONARROW_HEIGHT    5

void ThemeEngine::paintMenuButton(CMB_s c)
{
    // Initialize modern controls
    INIT_MODERN

    int tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;
    FXPoint points[3];
    CL_s l = static_cast<CL_s>(c);

    // Button with nice gradient effect and rounded corners
    // Toolbar style
    if (c.options & MENUBUTTON_TOOLBAR)
    {
        // Enabled and cursor inside, and not popped up
        if (c.enabled && c.underCursor && !c.state)
        {
            DRAW_MODERN_BUTTON_DOWN
        }
        // Enabled and popped up
        else if (c.enabled && c.state)
        {
            DRAW_MODERN_BUTTON_UP
        }
        // Disabled or unchecked or not under cursor
        else
        {
            c.dc.setForeground(c.backColor);
            c.dc.fillRectangle(0, 0, c.width, c.height);
        }
    }
    // Normal style
    else
    {
        // Draw in up state if disabled or up
        if (!c.enabled || !c.state)
        {
            DRAW_MODERN_BUTTON_UP
        }
        // If enabled and either checked or pressed
        else
        {
            DRAW_MODERN_BUTTON_DOWN
        }
    }

    // Position text & icon
    if (!c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }

    // Icon?
    if (c.icon)
    {
        iw = c.icon->getWidth();
        ih = c.icon->getHeight();
    }
    // Arrows?
    else if (!(c.options & MENUBUTTON_NOARROWS))
    {
        if (c.options & MENUBUTTON_LEFT)
        {
            ih = MENUBUTTONARROW_WIDTH;
            iw = MENUBUTTONARROW_HEIGHT;
        }
        else
        {
            iw = MENUBUTTONARROW_WIDTH;
            ih = MENUBUTTONARROW_HEIGHT;
        }
    }

    // Keep some room for the arrow!
    just_x(&l, tx, ix, tw, iw);
    just_y(&l, ty, iy, th, ih);

    // Move a bit when pressed
    if (c.state)
    {
        ++tx;
        ++ty;
        ++ix;
        ++iy;
    }

    // Draw icon
    if (c.icon)
    {
        if (c.enabled)
        {
            c.dc.drawIcon(c.icon, ix, iy);
        }
        else
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
    }
    // Draw arrows
    else if (!(c.options & MENUBUTTON_NOARROWS))
    {
        // Right arrow
        if ((c.options & MENUBUTTON_RIGHT) == MENUBUTTON_RIGHT)
        {
            if (c.enabled)
            {
                c.dc.setForeground(c.textColor);
            }
            else
            {
                c.dc.setForeground(c.shadowColor);
            }
            points[0].x = ix;
            points[0].y = iy;
            points[1].x = ix;
            points[1].y = iy + MENUBUTTONARROW_WIDTH - 1;
            points[2].x = ix + MENUBUTTONARROW_HEIGHT;
            points[2].y = (short)(iy + (MENUBUTTONARROW_WIDTH >> 1));
            c.dc.fillPolygon(points, 3);
        }
        // Left arrow
        else if (c.options & MENUBUTTON_LEFT)
        {
            if (c.enabled)
            {
                c.dc.setForeground(c.textColor);
            }
            else
            {
                c.dc.setForeground(c.shadowColor);
            }
            points[0].x = ix + MENUBUTTONARROW_HEIGHT;
            points[0].y = iy;
            points[1].x = ix + MENUBUTTONARROW_HEIGHT;
            points[1].y = iy + MENUBUTTONARROW_WIDTH - 1;
            points[2].x = ix;
            points[2].y = (short)(iy + (MENUBUTTONARROW_WIDTH >> 1));
            c.dc.fillPolygon(points, 3);
        }
        // Up arrow
        else if (c.options & MENUBUTTON_UP)
        {
            if (c.enabled)
            {
                c.dc.setForeground(c.textColor);
            }
            else
            {
                c.dc.setForeground(c.shadowColor);
            }
            points[0].x = (short)(ix + (MENUBUTTONARROW_WIDTH >> 1));
            points[0].y = iy - 1;
            points[1].x = ix;
            points[1].y = iy + MENUBUTTONARROW_HEIGHT;
            points[2].x = ix + MENUBUTTONARROW_WIDTH;
            points[2].y = iy + MENUBUTTONARROW_HEIGHT;
            c.dc.fillPolygon(points, 3);
        }
        // Down arrow
        else
        {
            if (c.enabled)
            {
                c.dc.setForeground(c.textColor);
            }
            else
            {
                c.dc.setForeground(c.shadowColor);
            }
            points[0].x = ix + 1;
            points[0].y = iy;
            points[2].x = ix + MENUBUTTONARROW_WIDTH - 1;
            points[2].y = iy;
            points[1].x = (short)(ix + (MENUBUTTONARROW_WIDTH >> 1));
            points[1].y = iy + MENUBUTTONARROW_HEIGHT;
            c.dc.fillPolygon(points, 3);
        }
    }

    // Draw text
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        if (c.enabled)
        {
            c.dc.setForeground(c.textColor);
            drawLabel(l, tx, ty, tw, th);
        }
        else
        {
            c.dc.setForeground(c.hiliteColor);
            drawLabel(l, tx + 1, ty + 1, tw, th);
            c.dc.setForeground(c.shadowColor);
            drawLabel(l, tx, ty, tw, th);
        }
    }

    // Draw focus
    if (c.focused)
    {
        if (c.enabled)
        {
            c.dc.drawFocusRectangle(c.border + 1, c.border + 1, c.width - 2 * c.border - 2, c.height - 2 * c.border - 2);
        }
    }
}

void ThemeEngine::paintArrowButton(CAB_s c) {
    // Initialize modern controls
    INIT_MODERN

    FXPoint points[3];
    int xx, yy, ww, hh, q;

    // Button with nice gradient effect and rounded corners
    // Toolbar style
    if (c.options & ARROW_TOOLBAR)
    {
        // Enabled and cursor inside, and up
        if (c.enabled && c.underCursor && !c.state)
        {
            DRAW_MODERN_BUTTON_UP
        }
        // Enabled and cursor inside and down
        else if (c.enabled && c.state)
        {
            DRAW_MODERN_BUTTON_DOWN
        }
        // Disabled or unchecked or not under cursor
        else
        {
            c.dc.setForeground(c.backColor);
            c.dc.fillRectangle(0, 0, c.width, c.height);
        }
    }
    // Normal style
    else
    {
        // Draw sunken if enabled and pressed
        if (c.enabled && c.state)
        {
            DRAW_MODERN_BUTTON_DOWN
        }
        // Draw in up state if disabled or up
        else
        {
            DRAW_MODERN_BUTTON_UP
        }
    }

    // Compute size of the arrows
    ww = c.width - c.padleft - c.padright - (c.border << 1);
    hh = c.height - c.padtop - c.padbottom - (c.border << 1);
    if (c.options & (ARROW_UP | ARROW_DOWN))
    {
        q = ww | 1;
        if (q > (hh << 1))
        {
            q = (hh << 1) - 1;
        }
        ww = q;
        hh = q >> 1;
    }
    else
    {
        q = hh | 1;
        if (q > (ww << 1))
        {
            q = (ww << 1) - 1;
        }
        ww = q >> 1;
        hh = q;
    }

    if (c.options & JUSTIFY_LEFT)
    {
        xx = c.padleft + c.border;
    }
    else if (c.options & JUSTIFY_RIGHT)
    {
        xx = c.width - ww - c.padright - c.border;
    }
    else
    {
        xx = (c.width - ww) / 2;
    }

    if (c.options & JUSTIFY_TOP)
    {
        yy = c.padtop + c.border;
    }
    else if (c.options & JUSTIFY_BOTTOM)
    {
        yy = c.height - hh - c.padbottom - c.border;
    }
    else
    {
        yy = (c.height - hh) / 2;
    }

    if (c.state)
    {
        ++xx;
        ++yy;
    }

    if (c.enabled)
    {
        c.dc.setForeground(c.arrowColor);
    }
    else
    {
        c.dc.setForeground(c.shadowColor);
    }

    // NB Size of arrow should stretch
    if (c.options & ARROW_UP)
    {
        points[0].x = xx + (ww >> 1);
        points[0].y = yy - 1;
        points[1].x = xx;
        points[1].y = yy + hh;
        points[2].x = xx + ww;
        points[2].y = yy + hh;
        c.dc.fillPolygon(points, 3);
    }
    else if (c.options & ARROW_DOWN)
    {
        points[0].x = xx + 1;
        points[0].y = yy;
        points[1].x = xx + ww - 1;
        points[1].y = yy;
        points[2].x = xx + (ww >> 1);
        points[2].y = yy + hh;
        c.dc.fillPolygon(points, 3);
    }
    else if (c.options & ARROW_LEFT)
    {
        points[0].x = xx + ww;
        points[0].y = yy;
        points[1].x = xx + ww;
        points[1].y = yy + hh - 1;
        points[2].x = xx;
        points[2].y = yy + (hh >> 1);
        c.dc.fillPolygon(points, 3);
    }
    else if (c.options & ARROW_RIGHT)
    {
        points[0].x = xx;
        points[0].y = yy;
        points[1].x = xx;
        points[1].y = yy + hh - 1;
        points[2].x = xx + ww;
        points[2].y = yy + (hh >> 1);
        c.dc.fillPolygon(points, 3);
    }
}

void ThemeEngine::paintProgressBar(CPB_s c)
{
    // Initialize modern controls
    INIT_MODERN

    // Draw borders if any
    drawFrame(c, 0, 0, c.width, c.height);

    // Background
    c.dc.setForeground(c.baseColor);
    c.dc.fillRectangle(c.border, c.border, c.width - (c.border << 1), c.height - (c.border << 1));

    // !!! Hack to get a rounded rectangle shape only if _TEXTFIELD_NOFRAME is not specified !!!
    if (!(c.options & _TEXTFIELD_NOFRAME))
    {
        // Outside Background
        c.dc.setForeground(c.baseColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        c.dc.drawPoints(basebackground, 4);

        // Border
        c.dc.setForeground(bordercolor);
        c.dc.drawRectangle(2, 0, c.width - 5, 0);
        c.dc.drawRectangle(2, c.height - 1, c.width - 5, c.height - 1);
        c.dc.drawRectangle(0, 2, 0, c.height - 5);
        c.dc.drawRectangle(c.width - 1, 2, 0, c.height - 5);
        c.dc.drawPoints(bordercorners, 4);
        c.dc.setForeground(shadecolor);
        c.dc.drawPoints(bordershade, 16);
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(2, 1, c.width - 4, c.height - 2);
    }
    // !!! End of hack

    // Interior
    drawProgressBarInterior(c);
}

#define LEADSPACE   22
#define TRAILSPACE  16

void ThemeEngine::paintMenuTitle(CMT_s c)
{
    // Initialize modern controls
    FXColor baseColor = c.backColor;
    INIT_MODERN

    FXint xx, yy;

    c.dc.setFont(c.font);
    xx = 6;
    yy = 0;

    if (c.enabled)
    {
        if (c.active)
        {
            // Button with nice gradient effect and rounded corners
            c.dc.setForeground(c.selbackColor);
            c.dc.fillRectangle(0, 0, c.width, c.height);
            c.dc.setForeground(c.backColor);
            c.dc.drawPoints(basebackground, 4);
            c.dc.setForeground(bordercolor);
            c.dc.drawRectangle(2, 0, c.width - 5, 0);
            c.dc.drawRectangle(2, c.height - 1, c.width - 5, c.height - 1);
            c.dc.drawRectangle(0, 2, 0, c.height - 5);
            c.dc.drawRectangle(c.width - 1, 2, 0, c.height - 5);
            c.dc.drawPoints(bordercorners, 4);
            c.dc.setForeground(c.selbackColor);
            c.dc.drawPoints(bordershade, 16);

            xx++;
            yy++;
        }
        else if (c.underCursor)
        {
            // Button with nice gradient effect and rounded corners
            DRAW_MODERN_BUTTON_UP
        }
        else
        {
            c.dc.setForeground(c.backColor);
            c.dc.fillRectangle(0, 0, c.width, c.height);
        }

        if (c.icon)
        {
            c.dc.drawIcon(c.icon, xx, yy + (c.height - c.icon->getHeight()) / 2);
            xx += 5 + c.icon->getWidth();
        }

        if (!c.label.empty())
        {
            yy += c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setForeground(c.active ? c.seltextColor : c.textColor);
            c.dc.drawText(xx, yy, c.label);
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    else
    {
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, xx, yy + (c.height - c.icon->getHeight()) / 2);
            xx += 5 + c.icon->getWidth();
        }
        if (!c.label.empty())
        {
            yy += c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setForeground(c.hiliteColor);
            c.dc.drawText(xx + 1, yy + 1, c.label);
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
            c.dc.setForeground(c.shadowColor);
            c.dc.drawText(xx, yy, c.label);
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
}

void ThemeEngine::paintMenuRadio(CMR_s c)
{
    FXint xx, yy;

    xx = LEADSPACE;

    // Grayed out
    if (!c.enabled)
    {
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);

            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * rk, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * gk, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * bk, 255));
            }

            c.dc.setForeground(color);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    // Active
    else if (c.active)
    {
        c.dc.setForeground(c.selbackColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);
            c.dc.setForeground(c.enabled ? c.seltextColor : c.shadowColor);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    // Normal
    else
    {
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }

    // Draw the radio
    xx = 5 / c.scaleint;
    yy = (c.height - 9 * c.scaleint) / 2;

    if (!c.enabled)
    {
        c.dc.setForeground(c.backColor);
    }
    else
    {
        c.dc.setForeground(c.radioColor);
    }
    c.dc.fillArc(xx, yy, 9 * c.scaleint, 9 * c.scaleint, 0, 360 * 64);
    c.dc.setForeground(c.shadowColor);
    c.dc.drawArc(xx, yy, 9 * c.scaleint, 9 * c.scaleint, 0, 360 * 64);

    // Draw the bullit
    if (c.check != FALSE)
    {
        FXRectangle recs[3];
        recs[0].x = xx + 4 * c.scaleint;
        recs[0].y = yy + 3 * c.scaleint;
        recs[0].w = 2 * c.scaleint;
        recs[0].h = 1 * c.scaleint;
        recs[1].x = xx + 3 * c.scaleint;
        recs[1].y = yy + 4 * c.scaleint;
        recs[1].w = 4 * c.scaleint;
        recs[1].h = 2 * c.scaleint;
        recs[2].x = xx + 4 * c.scaleint;
        recs[2].y = yy + 6 * c.scaleint;
        recs[2].w = 2 * c.scaleint;
        recs[2].h = 1 * c.scaleint;
        if (c.enabled)
        {
            if (c.check == MAYBE)
            {
                c.dc.setForeground(c.shadowColor);
            }
            else
            {
                c.dc.setForeground(c.textColor);
            }
        }
        else
        {
            c.dc.setForeground(c.shadowColor);
        }
        c.dc.fillRectangles(recs, 3);
    }
}

void ThemeEngine::paintMenuCheck(CMCh_s c)
{
    FXint xx, yy;

    xx = LEADSPACE;

    // Grayed out
    if (!c.enabled)
    {
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);

            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * rk, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * gk, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * bk, 255));
            }

            c.dc.setForeground(color);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    // Active
    else if (c.active)
    {
        c.dc.setForeground(c.selbackColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);
            c.dc.setForeground(c.enabled ? c.seltextColor : c.shadowColor);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    // Normal
    else
    {
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }

    // Draw the box
    xx = 5 / c.scaleint;
    yy = (c.height - 9 * c.scaleint) / 2;
    if (!c.enabled)
    {
        c.dc.setForeground(c.backColor);
    }
    else
    {
        c.dc.setForeground(c.boxColor);
    }
    c.dc.fillRectangle(xx + 1, yy + 1, 8 * c.scaleint, 8 * c.scaleint);
    c.dc.setForeground(c.shadowColor);
    c.dc.drawRectangle(xx, yy, 9 * c.scaleint, 9 * c.scaleint);

    // Draw the check
    if (c.check != FALSE)
    {
        FXRectangle recs[7];
        recs[0].x = xx + 2 * c.scaleint;
        recs[0].y = yy + 4 * c.scaleint;
        recs[0].w = 1 * c.scaleint;
        recs[0].h = 3 * c.scaleint;
        recs[1].x = xx + 3 * c.scaleint;
        recs[1].y = yy + 5 * c.scaleint;
        recs[1].w = 1 * c.scaleint;
        recs[1].h = 3 * c.scaleint;
        recs[2].x = xx + 4 * c.scaleint;
        recs[2].y = yy + 6 * c.scaleint;
        recs[2].w = 1 * c.scaleint;
        recs[2].h = 3 * c.scaleint;
        recs[3].x = xx + 5 * c.scaleint;
        recs[3].y = yy + 5 * c.scaleint;
        recs[3].w = 1 * c.scaleint;
        recs[3].h = 3 * c.scaleint;
        recs[4].x = xx + 6 * c.scaleint;
        recs[4].y = yy + 4 * c.scaleint;
        recs[4].w = 1 * c.scaleint;
        recs[4].h = 3 * c.scaleint;
        recs[5].x = xx + 7 * c.scaleint;
        recs[5].y = yy + 3 * c.scaleint;
        recs[5].w = 1 * c.scaleint;
        recs[5].h = 3 * c.scaleint;
        recs[6].x = xx + 8 * c.scaleint;
        recs[6].y = yy + 2 * c.scaleint;
        recs[6].w = 1 * c.scaleint;
        recs[6].h = 3 * c.scaleint;

        if (c.enabled)
        {
            if (c.check == MAYBE)
            {
                c.dc.setForeground(c.shadowColor);
            }
            else
            {
                c.dc.setForeground(c.textColor);
            }
        }
        else
        {
            c.dc.setForeground(c.shadowColor);
        }
        c.dc.fillRectangles(recs, 7);
    }
}

void ThemeEngine::paintMenuSeparator(CMS_s c)
{
    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    // !!! Change color !!!
    c.dc.setForeground(c.borderColor);
    c.dc.fillRectangle(1, 0, c.width, 1);
}


#define TAB_ORIENT_MASK    (TAB_TOP | TAB_LEFT | TAB_RIGHT | TAB_BOTTOM)
#define TABBOOK_MASK       (TABBOOK_SIDEWAYS | TABBOOK_BOTTOMTABS)

void ThemeEngine::paintTabItem(CTI_s c)
{
    FXint tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;

    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    switch (c.options & TAB_ORIENT_MASK)
    {
    case TAB_LEFT:
        c.dc.setForeground(c.hiliteColor);
        c.dc.drawLine(2, 0, c.width - 1, 0);
        c.dc.drawLine(0, 2, 1, 1);
        c.dc.drawLine(0, c.height - 4, 0, 2);
        c.dc.setForeground(c.shadowColor);
        c.dc.fillRectangle(1, c.height - 3, 1, 1);
        c.dc.fillRectangle(2, c.height - 2, c.width - 3, 1);
        c.dc.setForeground(c.borderColor);
        c.dc.drawLine(3, c.height - 1, c.width - 1, c.height - 1);
        break;

    case TAB_RIGHT:
        c.dc.setForeground(c.hiliteColor);
        c.dc.drawLine(0, 0, c.width - 3, 0);
        c.dc.drawLine(c.width - 3, 0, c.width - 1, 3);
        c.dc.setForeground(c.shadowColor);
        c.dc.drawLine(c.width - 2, 2, c.width - 2, c.height - 2);
        c.dc.drawLine(0, c.height - 2, c.width - 2, c.height - 2);
        c.dc.setForeground(c.borderColor);
        c.dc.drawLine(0, c.height - 1, c.width - 3, c.height - 1);
        c.dc.drawLine(c.width - 1, 3, c.width - 1, c.height - 4);
        c.dc.drawLine(c.width - 3, c.height - 1, c.width - 1, c.height - 4);
        break;

    case TAB_BOTTOM:
        c.dc.setForeground(c.hiliteColor);
        c.dc.drawLine(0, 0, 0, c.height - 4);
        c.dc.drawLine(0, c.height - 4, 1, c.height - 2);
        c.dc.setForeground(c.shadowColor);
        c.dc.fillRectangle(2, c.height - 2, c.width - 4, 1);
        c.dc.drawLine(c.width - 2, 0, c.width - 2, c.height - 3);
        c.dc.fillRectangle(c.width - 2, 0, 2, 1);
        c.dc.setForeground(c.borderColor);
        c.dc.drawLine(3, c.height - 1, c.width - 4, c.height - 1);
        c.dc.drawLine(c.width - 4, c.height - 1, c.width - 1, c.height - 4);
        c.dc.fillRectangle(c.width - 1, 1, 1, c.height - 4);
        break;

    // !!! Change color and remove shadow !!!
    case TAB_TOP:

        // Don't display anything if label is empty
        if (!c.label.empty())
        {
            c.dc.setForeground(c.borderColor);
            c.dc.fillRectangle(0, 2, 1, c.height - 2);
            c.dc.drawLine(0, 2, 2, 0);
            c.dc.fillRectangle(2, 0, c.width - 5, 1);
            c.dc.fillRectangle(c.width - 2, 2, 1, c.height - 1);
            c.dc.fillRectangle(c.width - 3, 1, 1, 1);
        }

        break;
    }
    if (!c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }
    if (c.icon)
    {
        iw = c.icon->getWidth();
        ih = c.icon->getHeight();
    }
    just_x(&c, tx, ix, tw, iw);
    just_y(&c, ty, iy, th, ih);

    if (c.icon)
    {
        if (c.enabled)
        {
            c.dc.drawIcon(c.icon, ix, iy);
        }
        else
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
    }
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        if (c.enabled)
        {
            c.dc.setForeground(c.textColor);
            drawLabel(c, tx, ty, tw, th);

            if (c.focused)
            {
                c.dc.drawFocusRectangle(c.border + 1, c.border + 1, c.width - 2 * c.border - 2, c.height - 2 * c.border - 2);
            }
        }
        else
        {
            c.dc.setForeground(c.hiliteColor);
            drawLabel(c, tx + 1, ty + 1, tw, th);
            c.dc.setForeground(c.shadowColor);
            drawLabel(c, tx, ty, tw, th);
        }
    }
}

void ThemeEngine::paintToolBarGrip(CTBG_s c)
{
    FXint xx, yy, ww, hh;

    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.border, c.border, c.width - (c.border << 1), c.height - (c.border << 1));
    ww = c.width - c.padleft - c.padright - (c.border << 1);
    hh = c.height - c.padtop - c.padbottom - (c.border << 1);
    if (c.width > c.height)
    {
        xx = c.border + c.padleft;
        if (c.options & TOOLBARGRIP_DOUBLE)
        { // =
            yy = c.border + c.padtop + hh / 2;
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(xx, yy, 1, 2);
            c.dc.fillRectangle(xx, yy + 4, 1, 2);
            c.dc.fillRectangle(xx, yy, ww - 1, 1);
            c.dc.fillRectangle(xx, yy + 4, ww - 1, 1);
            c.dc.setForeground(c.shadowColor);
            c.dc.fillRectangle(xx + ww - 1, yy, 1, 3);
            c.dc.fillRectangle(xx + ww - 1, yy + 4, 1, 3);
            c.dc.fillRectangle(xx, yy + 2, ww - 1, 1);
            c.dc.fillRectangle(xx, yy + 6, ww - 1, 1);
            if (c.active)
            {
                c.dc.setForeground(c.activeColor);
                c.dc.fillRectangle(xx + 1, yy + 1, ww - 2, 1);
                c.dc.fillRectangle(xx + 1, yy + 5, ww - 2, 1);
            }
        }
        else
        { // -
            yy = c.border + c.padtop + hh / 2;
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(xx, yy, 1, 2);
            c.dc.fillRectangle(xx, yy, ww - 1, 1);
            c.dc.setForeground(c.shadowColor);
            c.dc.fillRectangle(xx + ww - 1, yy, 1, 3);
            c.dc.fillRectangle(xx, yy + 2, ww - 1, 1);
            if (c.active)
            {
                c.dc.setForeground(c.activeColor);
                c.dc.fillRectangle(xx + 1, yy + 1, ww - 2, 1);
            }
        }
    }
    else
    {
        yy = c.border + c.padtop;
        if (c.options & TOOLBARGRIP_DOUBLE)
        { // ||
            xx = c.border + c.padleft + ww / 2;

            // !!! Change color and remove shadow !!!
            c.dc.setForeground(c.borderColor);
            c.dc.fillRectangle(xx, yy, 1, 1);
            c.dc.fillRectangle(xx + 4, yy, 1, 1);
            c.dc.fillRectangle(xx, yy, 1, hh - 1);
            c.dc.fillRectangle(xx + 4, yy, 1, hh - 1);

            if (c.active)
            {
                c.dc.setForeground(c.activeColor);
                c.dc.fillRectangle(xx + 1, yy + 1, 1, hh - 2);
                c.dc.fillRectangle(xx + 5, yy + 1, 1, hh - 2);
            }
        }
        else
        { // |
            xx = c.border + c.padleft + ww / 2;
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(xx, yy, 2, 1);
            c.dc.fillRectangle(xx, yy, 1, hh - 1);
            c.dc.setForeground(c.shadowColor);
            c.dc.fillRectangle(xx, yy + hh - 1, 3, 1);
            c.dc.fillRectangle(xx + 2, yy, 1, hh - 1);
            if (c.active)
            {
                c.dc.setForeground(c.activeColor);
                c.dc.fillRectangle(xx + 1, yy + 1, 1, hh - 2);
            }
        }
    }
    drawFrame(c, 0, 0, c.width, c.height);
}

void ThemeEngine::paintSeparator(CS_s c)
{
    FXint kk, ll;

    // Draw background
    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    // Draw frame
    drawFrame(c, 0, 0, c.width, c.height);

    // !!! Hack here !!!
    FXColor backcolor = c.backColor;
    FXuint rk = FXREDVAL(backcolor);
    FXuint gk = FXREDVAL(backcolor);
    FXuint bk = FXREDVAL(backcolor);

    FXuint r = FXREDVAL(c.borderColor);
    FXuint g = FXGREENVAL(c.borderColor);
    FXuint b = FXBLUEVAL(c.borderColor);

    FXColor color;
    if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
    {
        color = FXRGB(FXMIN(1.1 * r, 255), FXMIN(1.1 * g, 255), FXMIN(1.1 * b, 255));
    }
    else
    {
        color = c.borderColor;
    }

    // Horizonal orientation
    if ((c.height - c.padbottom - c.padtop) < (c.width - c.padleft - c.padright))
    {
        kk = (c.options & (SEPARATOR_GROOVE | SEPARATOR_RIDGE)) ? 2 : 1;
        ll = c.border + c.padtop + (c.height - c.padbottom - c.padtop - (c.border << 1) - kk) / 2;
        if (c.options & SEPARATOR_GROOVE)
        {
            // !!! Hack here !!!
            c.dc.setForeground(color);
            c.dc.fillRectangle(c.border + c.padleft, ll, c.width - c.padright - c.padleft - (c.border << 1), 1);
        }
        else if (c.options & SEPARATOR_RIDGE)
        {
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(c.border + c.padleft, ll, c.width - c.padright - c.padleft - (c.border << 1), 1);
            c.dc.setForeground(c.shadowColor);
            c.dc.fillRectangle(c.border + c.padleft, ll + 1, c.width - c.padright - c.padleft - (c.border << 1), 1);
        }
        else if (c.options & SEPARATOR_LINE)
        {
            c.dc.setForeground(c.borderColor);
            c.dc.fillRectangle(c.border + c.padleft, ll, c.width - c.padright - c.padleft - (c.border << 1), 1);
        }
    }
    // Vertical orientation
    else
    {
        kk = (c.options & (SEPARATOR_GROOVE | SEPARATOR_RIDGE)) ? 2 : 1;
        ll = c.border + c.padleft + (c.width - c.padleft - c.padright - (c.border << 1) - kk) / 2;
        if (c.options & SEPARATOR_GROOVE)
        {
            // !!! Hack here !!!
            c.dc.setForeground(color);
            c.dc.fillRectangle(ll, c.padtop + c.border, 1, c.height - c.padtop - c.padbottom - (c.border << 1));
        }
        else if (c.options & SEPARATOR_RIDGE)
        {
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(ll, c.padtop + c.border, 1, c.height - c.padtop - c.padbottom - (c.border << 1));
            c.dc.setForeground(c.shadowColor);
            c.dc.fillRectangle(ll + 1, c.padtop + c.border, 1, c.height - c.padtop - c.padbottom - (c.border << 1));
        }
        else if (c.options & SEPARATOR_LINE)
        {
            c.dc.setForeground(c.borderColor);
            c.dc.fillRectangle(ll, c.padtop + c.border, 1, c.height - c.padtop - c.padbottom - (c.border << 1));
        }
    }
}

void ThemeEngine::paintMenuCommand(CMCo_s c)
{
    FXint xx, yy;

    xx = LEADSPACE;

    // Grayed out
    if (!c.enabled)
    {
        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, 3, (c.height - c.icon->getHeight()) / 2);
            if (c.icon->getWidth() + 5 > xx)
            {
                xx = c.icon->getWidth() + 5;
            }
        }
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);

            // !!! Hack here !!!
            FXColor backcolor = c.backColor;
            FXuint rk = FXREDVAL(backcolor);
            FXuint gk = FXREDVAL(backcolor);
            FXuint bk = FXREDVAL(backcolor);

            FXColor color;
            if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
            {
                color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * rk, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * gk, 255),
                              FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * bk, 255));
            }
            else
            {
                color = backcolor;
            }

            c.dc.setForeground(color);
            c.dc.drawText(xx + 1, yy + 1, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel) + 1, yy + 1, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff) + 1, yy + 2,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    // Active
    else if (c.active)
    {
        // !!! Hack here !!!
        if (c.icon)
        {
            FXColor* tmpdata;
            FXuint w = c.icon->getWidth();
            FXuint h = c.icon->getHeight();

            // Save original pixels
            if (!FXMEMDUP(&tmpdata, c.icon->getData(), FXColor, w * h))
            {
                throw FXMemoryException(_("Unable to load image"));
            }

            // Blend to selection color
            c.icon->blend(c.selbackColor);
            c.icon->render();

            // Restore original pixels
            c.icon->setData(tmpdata, IMAGE_KEEP | IMAGE_OWNED, w, h);
        }

        c.dc.setForeground(c.selbackColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (c.icon)
        {
            c.dc.drawIcon(c.icon, 3, (c.height - c.icon->getHeight()) / 2);
            if (c.icon->getWidth() + 5 > xx)
            {
                xx = c.icon->getWidth() + 5;
            }
        }
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);
            c.dc.setForeground(c.enabled ? c.seltextColor : c.shadowColor);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    // Normal
    else
    {
        // !!! Hack here !!!
        if (c.icon)
        {
            FXColor* tmpdata;
            FXuint w = c.icon->getWidth();
            FXuint h = c.icon->getHeight();

            // Save original pixels
            if (!FXMEMDUP(&tmpdata, c.icon->getData(), FXColor, w * h))
            {
                throw FXMemoryException(_("Unable to load image"));
            }

            // Blend to background color
            c.icon->blend(c.backColor);
            c.icon->render();

            // Restore original pixels
            c.icon->setData(tmpdata, IMAGE_KEEP | IMAGE_OWNED, w, h);
        }

        c.dc.setForeground(c.backColor);
        c.dc.fillRectangle(0, 0, c.width, c.height);
        if (c.icon)
        {
            c.dc.drawIcon(c.icon, 3, (c.height - c.icon->getHeight()) / 2);
            if (c.icon->getWidth() + 5 > xx)
            {
                xx = c.icon->getWidth() + 5;
            }
        }
        if (!c.label.empty())
        {
            yy = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(xx, yy, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(c.width - TRAILSPACE - c.font->getTextWidth(c.accel), yy, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(xx + c.font->getTextWidth(&c.label[0], c.hotoff), yy + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
}

void ThemeEngine::paintGroupBox(CGB_s c)
{
    FXint tw, th, yy, xx;

    xx = 0;
    yy = 0;

    // Paint background
    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    // Draw label if there is one
    if (!c.label.empty())
    {
        yy = 2 + c.font->getFontAscent() / 2;
    }

    // We should really just draw what's exposed!
    /*switch (c.options & FRAME_MASK)
    {
    case FRAME_LINE: drawBorderRectangle(c, 0, yy, c.width, c.height - yy); break;
    case FRAME_SUNKEN: drawSunkenRectangle(c, 0, yy, c.width, c.height - yy); break;
    case FRAME_RAISED: drawRaisedRectangle(c, 0, yy, c.width, c.height - yy); break;
    case FRAME_GROOVE: drawGrooveRectangle(c, 0, yy, c.width, c.height - yy); break;
    case FRAME_RIDGE: drawRidgeRectangle(c, 0, yy, c.width, c.height - yy); break;
    case FRAME_SUNKEN | FRAME_THICK: drawDoubleSunkenRectangle(c, 0, yy, c.width, c.height - yy); break;
    case FRAME_RAISED | FRAME_THICK: drawDoubleRaisedRectangle(c, 0, yy, c.width, c.height - yy); break;
    }*/

    // Draw label
    if (!c.label.empty())
    {
        tw = c.font->getTextWidth(c.label);
        th = c.font->getFontHeight() + 4;
        if (c.options & GROUPBOX_TITLE_RIGHT)
        {
            xx = c.width - tw - 12;
        }
        else if (c.options & GROUPBOX_TITLE_CENTER)
        {
            xx = (c.width - tw) / 2 - 4;
        }
        else
        {
            xx = 4;
        }
        if (xx < 4)
        {
            xx = 4;
        }
        if (tw + 16 > c.width)
        {
            tw = c.width - 16;
        }
        if (0 < tw)
        {
            c.dc.setForeground(c.backColor);
            c.dc.setFont(c.font);
            c.dc.fillRectangle(xx, yy, tw + 8, 2);
            c.dc.setClipRectangle(xx + 4, 0, tw, th);
            if (c.enabled)
            {
                c.dc.setForeground(c.textColor);
                c.dc.drawText(xx + 4, 2 + c.font->getFontAscent(), c.label);
            }
            else
            {
                // !!! Hack here !!!
                FXColor backcolor = c.backColor;
                FXuint rk = FXREDVAL(backcolor);
                FXuint gk = FXREDVAL(backcolor);
                FXuint bk = FXREDVAL(backcolor);

                FXuint r = FXREDVAL(c.borderColor);
                FXuint g = FXGREENVAL(c.borderColor);
                FXuint b = FXBLUEVAL(c.borderColor);

                FXColor color;
                if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
                {
                    color = FXRGB(FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * r, 255),
                                  FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * g, 255),
                                  FXMIN(DARK_DISABLED_TEXT_LIGHTNESS * b, 255));
                }
                else
                {
                    color = c.borderColor;
                }

                c.dc.setForeground(color);
                c.dc.drawText(xx + 4, 2 + c.font->getFontAscent(), c.label);
            }
        }
    }
}

void ThemeEngine::paintDragCorner(CDC_s c)
{

    c.dc.setForeground(c.backColor);
    c.dc.fillRectangle(c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    // !!! Hack here !!!
    FXColor backcolor = c.backColor;
    FXuint rk = FXREDVAL(backcolor);
    FXuint gk = FXREDVAL(backcolor);
    FXuint bk = FXREDVAL(backcolor);

    FXColor color;
    if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
    {
        color = FXRGB(FXMIN(1.5 * rk, 255), FXMIN(1.5 * gk, 255), FXMIN(1.5 * bk, 255));
    }
    else
    {
        color = FXRGB(0.5 * rk, 0.5 * gk, 0.5 * bk);
    }

    c.dc.setForeground(color);
    c.dc.drawLine(c.width - 2, c.height - 1, c.width, c.height - 3);
    c.dc.drawLine(c.width - 8, c.height - 1, c.width, c.height - 9);
    c.dc.drawLine(c.width - 14, c.height - 1, c.width, c.height - 15);
}

////////////////////

void ThemeEngine::drawLabel(CL_s c, FXint tx, FXint ty, FXint tw, FXint th)
{
	FXint beg,end;
	FXint xx,yy;
	yy=ty+c.font->getFontAscent();
	beg=0;
	do{
		end=beg;
		while(end<c.label.length() && c.label[end]!='\n') end++;
		if(c.options&JUSTIFY_LEFT) xx=tx;
		else if(c.options&JUSTIFY_RIGHT) xx=tx+tw-c.font->getTextWidth(&c.label[beg],end-beg);
		else xx=tx+(tw-c.font->getTextWidth(&c.label[beg],end-beg))/2;
		c.dc.drawText(xx,yy,&c.label[beg],end-beg);
		if(beg<=c.hotoff && c.hotoff<end){
			c.dc.fillRectangle(xx+c.font->getTextWidth(&c.label[beg],c.hotoff-beg),yy+1,c.font->getTextWidth(&c.label[c.hotoff],wclen(&c.label[c.hotoff])),1);
		}
		yy+=c.font->getFontHeight();
		beg=end+1;
	}
	while(end<c.label.length());
}

// Draw rectangle with gradient effect
// Default is vertical gradient
void ThemeEngine::drawGradientRectangle(CW_s c, FXColor upper, FXColor lower, FXint x, FXint y, FXint w, FXint h, FXbool vert)
{
    int rr, gg, bb, dr, dg, db, r1, g1, b1, r2, g2, b2, yl, yh, yy, dy, n, t, ww;
    const int MAXSTEPS = 128;

    if ((0 < w) && (0 < h))
    {
        // Horizontal gradient : exchange w and h
        if (!vert)
        {
            ww = w;
            w = h;
            h = ww;
        }

        c.dc.setStipple(STIPPLE_NONE);
        c.dc.setFillStyle(FILL_SOLID);

        r1 = FXREDVAL(upper);
        r2 = FXREDVAL(lower);
        dr = r2 - r1;
        g1 = FXGREENVAL(upper);
        g2 = FXGREENVAL(lower);
        dg = g2 - g1;
        b1 = FXBLUEVAL(upper);
        b2 = FXBLUEVAL(lower);
        db = b2 - b1;

        n = FXABS(dr);
        if ((t = FXABS(dg)) > n)
        {
            n = t;
        }
        if ((t = FXABS(db)) > n)
        {
            n = t;
        }
        n++;
        if (n > h)
        {
            n = h;
        }
        if (n > MAXSTEPS)
        {
            n = MAXSTEPS;
        }
        rr = (r1 << 16) + 32767;
        gg = (g1 << 16) + 32767;
        bb = (b1 << 16) + 32767;
        yy = 32767;

        // Channel deltas can be negative; multiplication keeps their fixed-point
        // scaling defined for both lighter and darker gradients.
        dr = (dr * 65536) / n;
        dg = (dg * 65536) / n;
        db = (db * 65536) / n;
        dy = (h << 16) / n;

        do
        {
            yl = yy >> 16;
            yy += dy;
            yh = yy >> 16;
            c.dc.setForeground(FXRGB(rr >> 16, gg >> 16, bb >> 16));

            // Vertical gradient
            if (vert)
            {
                c.dc.fillRectangle(x, y + yl, w, yh - yl);
            }
            // Horizontal gradient
            else
            {
                c.dc.fillRectangle(x + yl, y, yh - yl, w);
            }

            rr += dr;
            gg += dg;
            bb += db;
        }
        while (yh < h);
    }
}

void ThemeEngine::drawBorderRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
	c.dc.setForeground(c.borderColor);
	c.dc.drawRectangle(x,y,w-1,h-1);
}


void ThemeEngine::drawRaisedRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
	if(0<w && 0<h){
		c.dc.setForeground(c.shadowColor);
		c.dc.fillRectangle(x,y+h-1,w,1);
		c.dc.fillRectangle(x+w-1,y,1,h);
		c.dc.setForeground(c.hiliteColor);
		c.dc.fillRectangle(x,y,w,1);
		c.dc.fillRectangle(x,y,1,h);
	}
}


void ThemeEngine::drawSunkenRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
	if(0<w && 0<h){
		c.dc.setForeground(c.shadowColor);
		c.dc.fillRectangle(x,y,w,1);
		c.dc.fillRectangle(x,y,1,h);
		c.dc.setForeground(c.hiliteColor);
		c.dc.fillRectangle(x,y+h-1,w,1);
		c.dc.fillRectangle(x+w-1,y,1,h);
	}
}


void ThemeEngine::drawRidgeRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
	if(0<w && 0<h){
		c.dc.setForeground(c.hiliteColor);
		c.dc.fillRectangle(x,y,w,1);
		c.dc.fillRectangle(x,y,1,h);
		c.dc.setForeground(c.shadowColor);
		c.dc.fillRectangle(x,y+h-1,w,1);
		c.dc.fillRectangle(x+w-1,y,1,h);
		if(1<w && 1<h){
			c.dc.setForeground(c.hiliteColor);
			c.dc.fillRectangle(x+1,y+h-2,w-2,1);
			c.dc.fillRectangle(x+w-2,y+1,1,h-2);
			c.dc.setForeground(c.shadowColor);
			c.dc.fillRectangle(x+1,y+1,w-3,1);
			c.dc.fillRectangle(x+1,y+1,1,h-3);
		}
	}
}


void ThemeEngine::drawGrooveRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
    static FXbool init = true;
    static FXColor bordercolor, shadecolor, shadowcolor;

    FXPoint bordershade[16] =
    {
        FXPoint(x, y + 1), FXPoint(x + 1, y), FXPoint(x + 1, y + 2), FXPoint(x + 2, y + 1),
        FXPoint(x + w - 2, y), FXPoint(x + w - 1, y + 1), FXPoint(x + w - 3, y + 1),
        FXPoint(x + w - 2, y + 2), FXPoint(x, y + h - 2), FXPoint(x + 1, y + h - 1),
        FXPoint(x + 1, y + h - 3), FXPoint(x + 2, y + h - 2),
        FXPoint(x + w - 1, y + h - 2), FXPoint(x + w - 2, y + h - 1),
        FXPoint(x + w - 2, y + h - 3), FXPoint(x + w - 3, y + h - 2)
    };
    FXPoint bordercorners[4] =
    {
        FXPoint(x + 1, y + 1), FXPoint(x + 1, y + h - 2), FXPoint(x + w - 2, y + 1),
        FXPoint(x + w - 2, y + h - 2)
    };

    if (init)
    {
        FXuint rk = FXREDVAL(c.backColor);
        FXuint gk = FXGREENVAL(c.backColor);
        FXuint bk = FXBLUEVAL(c.backColor);

        bordercolor = c.borderColor;
        FXuint rb = FXREDVAL(bordercolor);
        FXuint gb = FXGREENVAL(bordercolor);
        FXuint bb = FXBLUEVAL(bordercolor);

        // Dark theme
        if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
        {
            shadecolor = FXRGB(FXMIN(1.1 * rk, 255), FXMIN(1.1 * gk, 255), FXMIN(1.1 * bk, 255));
            shadowcolor = FXRGB(FXMIN(1.1 * rb, 255), FXMIN(1.1 * gb, 255), FXMIN(1.1 * bb, 255));
        }
        else // Light theme
        {
            shadecolor = FXRGB(0.9 * rk, 0.9 * gk, 0.9 * bk);
            shadowcolor = FXRGB(0.9 * rb, 0.9 * gb, 0.9 * bb);
        }

        init = false;
    }

    if ((0 < w) && (0 < h))
    {
        // Rectangle with rounded corners
        // Draw the 4 edges
        c.dc.setForeground(bordercolor);
        c.dc.drawRectangle(x + w - 1, y + 2, 0, h - 5);   // right
        c.dc.drawRectangle(x, y + 2, 0, h - 5);           // left
        c.dc.drawRectangle(x + 2, y, w - 5, 0);           // up
        c.dc.drawRectangle(x + 2, y + h - 1, w - 5, 0);   // down

        // Draw the 4 rounded corners (with shade)
        c.dc.setForeground(shadowcolor);
        c.dc.drawPoints(bordercorners, 4);
        c.dc.setForeground(shadecolor);
        c.dc.drawPoints(bordershade, 16);
    }
}


void ThemeEngine::drawDoubleRaisedRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
    // !!! Hack here !!!
    FXColor backcolor = c.backColor;
    FXuint rk = FXREDVAL(backcolor);
    FXuint gk = FXREDVAL(backcolor);
    FXuint bk = FXREDVAL(backcolor);

    // Dark theme
    if ((rk + gk + bk) / 3 < DARK_COLOR_THRESHOLD)
    {
        if (0 < w && 0 < h)
        {
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(x, y + h - 1, w, 1);
            c.dc.fillRectangle(x + w - 1, y, 1, h);
            c.dc.setForeground(c.borderColor);
            c.dc.fillRectangle(x, y, w - 1, 1);
            c.dc.fillRectangle(x, y, 1, h - 1);
            if (1 < w && 1 < h)
            {
                c.dc.setForeground(c.baseColor);
                c.dc.fillRectangle(x + 1, y + 1, w - 2, 1);
                c.dc.fillRectangle(x + 1, y + 1, 1, h - 2);
                c.dc.setForeground(c.shadowColor);
                c.dc.fillRectangle(x + 1, y + h - 2, w - 2, 1);
                c.dc.fillRectangle(x + w - 2, y + 1, 1, h - 2);
            }
        }
    }
    else // Light theme
    {
        if (0 < w && 0 < h)
        {
            c.dc.setForeground(c.borderColor);
            c.dc.fillRectangle(x, y + h - 1, w, 1);
            c.dc.fillRectangle(x + w - 1, y, 1, h);
            c.dc.setForeground(c.hiliteColor);
            c.dc.fillRectangle(x, y, w - 1, 1);
            c.dc.fillRectangle(x, y, 1, h - 1);
            if (1 < w && 1 < h)
            {
                c.dc.setForeground(c.baseColor);
                c.dc.fillRectangle(x + 1, y + 1, w - 2, 1);
                c.dc.fillRectangle(x + 1, y + 1, 1, h - 2);
                c.dc.setForeground(c.shadowColor);
                c.dc.fillRectangle(x + 1, y + h - 2, w - 2, 1);
                c.dc.fillRectangle(x + w - 2, y + 1, 1, h - 2);
            }
        }
    }
}

void ThemeEngine::drawDoubleSunkenRectangle(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
	if(0<w && 0<h){
		c.dc.setForeground(c.hiliteColor);
		c.dc.fillRectangle(x,y+h-1,w,1);
		c.dc.fillRectangle(x+w-1,y,1,h);
		c.dc.setForeground(c.shadowColor);
		c.dc.fillRectangle(x,y,w-1,1);
		c.dc.fillRectangle(x,y,1,h-1);
		if(1<w && 1<h){
			c.dc.setForeground(c.borderColor);
			c.dc.fillRectangle(x+1,y+1,w-3,1);
			c.dc.fillRectangle(x+1,y+1,1,h-3);
			c.dc.setForeground(c.baseColor);
			c.dc.fillRectangle(x+1,y+h-2,w-2,1);
			c.dc.fillRectangle(x+w-2,y+1,1,h-2);
		}
	}
}

void ThemeEngine::drawFrame(CF_s c, FXint x, FXint y, FXint w, FXint h)
{
	switch(c.options&FRAME_MASK){
	    case FRAME_LINE: drawBorderRectangle(c, x,y,w,h); break;
	    case FRAME_SUNKEN: drawSunkenRectangle(c, x,y,w,h); break;
	    case FRAME_RAISED: drawRaisedRectangle(c, x,y,w,h); break;
	    case FRAME_GROOVE: drawGrooveRectangle(c, x,y,w,h); break;
	    case FRAME_RIDGE: drawRidgeRectangle(c, x,y,w,h); break;
	    case FRAME_SUNKEN|FRAME_THICK: drawDoubleSunkenRectangle(c, x,y,w,h); break;
	    case FRAME_RAISED|FRAME_THICK: drawDoubleRaisedRectangle(c, x,y,w,h); break;
    }
}

void ThemeEngine::drawProgressBarInterior(CPB_s c)
{
    static FXbool init = true;
    static FXColor topcolor, bottomcolor, bordercolor;

    FXPoint bordercorners[4] = { FXPoint(1, 1), FXPoint(1, c.height - 2), FXPoint(c.width - 2, 1),
                                 FXPoint(c.width - 2, c.height - 2) };

    // Init modern controls (here we don't use the macro)
    if (init)
    {
        FXuint r = FXREDVAL(c.barColor);
        FXuint g = FXGREENVAL(c.barColor);
        FXuint b = FXBLUEVAL(c.barColor);

        topcolor = FXRGB(FXMIN(1.2 * r, 255), FXMIN(1.2 * g, 255), FXMIN(1.2 * b, 255));
        bottomcolor = FXRGB(0.9 * r, 0.9 * g, 0.9 * b);

        r = FXREDVAL(c.baseColor);
        g = FXGREENVAL(c.baseColor);
        b = FXBLUEVAL(c.baseColor);

        bordercolor = FXRGB(0.5 * r, 0.5 * g, 0.5 * b);

        init = false;
    }

    int percent, barlength, barfilled, tx, ty, tw, th, n, d;
    char numtext[6];

    if (c.options & PROGRESSBAR_DIAL)
    {
        // If total is 0, it's 100%
        barfilled = 23040;
        percent = 100;
        if (c.total != 0)
        {
            barfilled = (FXuint)(((double)c.progress * (double)23040) / (double)c.total);
            percent = (FXuint)(((double)c.progress * 100.0) / (double)c.total);
        }

        tw = c.width - (c.border << 1) - c.padleft - c.padright;
        th = c.height - (c.border << 1) - c.padtop - c.padbottom;
        d = FXMIN(tw, th) - 1;

        tx = c.border + c.padleft + ((tw - d) / 2);
        ty = c.border + c.padtop + ((th - d) / 2);

        if (barfilled != 23040)
        {
            c.dc.setForeground(c.barBGColor);
            c.dc.fillArc(tx, ty, d, d, 5760, 23040 - barfilled);
        }
        if (barfilled != 0)
        {
            c.dc.setForeground(c.barColor);
            c.dc.fillArc(tx, ty, d, d, 5760, -barfilled);
        }

        // Draw outside circle
        c.dc.setForeground(c.borderColor);
        c.dc.drawArc(tx + 1, ty, d, d, 90 * 64, 45 * 64);
        c.dc.drawArc(tx, ty + 1, d, d, 135 * 64, 45 * 64);
        c.dc.setForeground(c.baseColor);
        c.dc.drawArc(tx - 1, ty, d, d, 270 * 64, 45 * 64);
        c.dc.drawArc(tx, ty - 1, d, d, 315 * 64, 45 * 64);

        c.dc.setForeground(c.shadowColor);
        c.dc.drawArc(tx, ty, d, d, 45 * 64, 180 * 64);
        c.dc.setForeground(c.hiliteColor);
        c.dc.drawArc(tx, ty, d, d, 225 * 64, 180 * 64);

        // Draw text
        if (c.options & PROGRESSBAR_PERCENTAGE)
        {
            c.dc.setFont(c.font);
            tw = c.font->getTextWidth("100%", 4);
            if (tw > (10 * d) / 16)
            {
                return;
            }
            th = c.font->getFontHeight();
            if (th > d / 2)
            {
                return;
            }
            snprintf(numtext, sizeof(numtext), "%d%%", percent);
            n = strlen(numtext);
            tw = c.font->getTextWidth(numtext, n);
            //th = font->getFontHeight();
            tx = tx + d / 2 - tw / 2;
            ty = ty + d / 2 + c.font->getFontAscent() + 5;
            //dc.setForeground(textNumColor);
#ifdef HAVE_XFT_H
            c.dc.setForeground(c.barBGColor); // Code for XFT until XFT can use BLT_SRC_XOR_DST
            c.dc.drawText(tx - 1, ty, numtext, n);
            c.dc.drawText(tx + 1, ty, numtext, n);
            c.dc.drawText(tx, ty - 1, numtext, n);
            c.dc.drawText(tx, ty + 1, numtext, n);
            c.dc.setForeground(c.textNumColor);
            c.dc.drawText(tx, ty, numtext, n);
#else
            c.dc.setForeground(FXRGB(255, 255, 255)); // Original code
            c.dc.setFunction(BLT_SRC_XOR_DST);
            c.dc.drawText(tx, ty, numtext, n);
#endif
        }
    }
    // Vertical bar
    else if (c.options & PROGRESSBAR_VERTICAL)
    {
        // If total is 0, it's 100%
        barlength = c.height - c.border - c.border;
        barfilled = barlength;
        percent = 100;

        if (c.total != 0)
        {
            barfilled = (FXuint)(((double)c.progress * (double)barlength) / (double)c.total);
            percent = (FXuint)(((double)c.progress * 100.0) / (double)c.total);
        }

        // Draw completed bar
        if (0 < barfilled)
        {
            c.dc.setForeground(c.barColor);
            c.dc.fillRectangle(c.border, c.height - c.border - barfilled, c.width - (c.border << 1), barfilled);
        }

        // Draw uncompleted bar
        if (barfilled < barlength)
        {
            c.dc.setForeground(c.barBGColor);
            c.dc.fillRectangle(c.border, c.border, c.width - (c.border << 1), barlength - barfilled);
        }

        // Draw text
        if (c.options & PROGRESSBAR_PERCENTAGE)
        {
            c.dc.setFont(c.font);
            snprintf(numtext, sizeof(numtext), "%d%%", percent);
            n = strlen(numtext);
            tw = c.font->getTextWidth(numtext, n);
            th = c.font->getFontHeight();
            ty = (c.height - th) / 2 + c.font->getFontAscent();
            tx = (c.width - tw) / 2;
            if (c.height - c.border - barfilled > ty) // In upper side
            {
                c.dc.setForeground(c.textNumColor);
                c.dc.setClipRectangle(c.border, c.border, c.width - (c.border << 1), c.height - (c.border << 1));
                c.dc.drawText(tx, ty, numtext, n);
            }
            else if (ty - th > c.height - c.border - barfilled) // In lower side
            {
                c.dc.setForeground(c.textAltColor);
                c.dc.setClipRectangle(c.border, c.border, c.width - (c.border << 1), c.height - (c.border << 1));
                c.dc.drawText(tx, ty, numtext, n);
            }
            else                          // In between!
            {
                c.dc.setForeground(c.textAltColor);
                c.dc.setClipRectangle(c.border, c.height - c.border - barfilled, c.width - (c.border << 1), barfilled);
                c.dc.drawText(tx, ty, numtext, n);
                c.dc.setForeground(c.textNumColor);
                c.dc.setClipRectangle(c.border, c.border, c.width - (c.border << 1), barlength - barfilled);
                c.dc.drawText(tx, ty, numtext, n);
                c.dc.clearClipRectangle();
            }
        }
    }
    // Horizontal bar
    else
    {
        // If total is 0, it's 100%
        barlength = c.width - c.border - c.border;
        barfilled = barlength;
        percent = 100;
        if (c.total != 0)
        {
            barfilled = (FXuint)(((double)c.progress * (double)barlength) / (double)c.total);
            percent = (FXuint)(((double)c.progress * 100.0) / (double)c.total);
        }

        // Draw uncompleted bar
        if (barfilled < barlength)
        {
            // Ggradient with rounded corners
            c.dc.setForeground(c.barBGColor);
            c.dc.fillRectangle(c.border + barfilled + (c.border >> 1), c.border >> 1, barlength - barfilled, c.height - c.border);
        }

        // Draw completed bar
        if (0 < barfilled)
        {
            // Gradient with rounded corners
            drawGradientRectangle(c, topcolor, bottomcolor, c.border - 1, c.border - 1, barfilled + 2, c.height - c.border,
                                  true);
            c.dc.setForeground(bordercolor);
            c.dc.fillRectangle(barfilled + 3, 2, 1, c.height - (c.border << 1));
            c.dc.drawPoints(bordercorners, 4);

            FXPoint barcorners[2] = { FXPoint(barfilled + 2, 1), FXPoint(barfilled + 2, c.height - c.border) };
            c.dc.drawPoints(barcorners, 2);
        }
        // Draw text
        if (c.options & PROGRESSBAR_PERCENTAGE)
        {
            c.dc.setFont(c.font);
            snprintf(numtext, sizeof(numtext), "%d%%", percent);
            n = strlen(numtext);
            tw = c.font->getTextWidth(numtext, n);
            th = c.font->getFontHeight();
            ty = (c.height - th) / 2 + c.font->getFontAscent();
            tx = (c.width - tw) / 2;
            if (c.border + barfilled <= tx) // In right side
            {
                c.dc.setForeground(c.textNumColor);
                c.dc.setClipRectangle(c.border, c.border, c.width - (c.border << 1), c.height - (c.border << 1));
                c.dc.drawText(tx, ty, numtext, n);
            }
            else if (tx + tw <= c.border + barfilled) // In left side
            {
                c.dc.setForeground(c.textAltColor);
                c.dc.setClipRectangle(c.border, c.border, c.width - (c.border << 1), c.height - (c.border << 1));
                c.dc.drawText(tx, ty, numtext, n);
            }
            else                    // In between!
            {
                c.dc.setForeground(c.textAltColor);
                c.dc.setClipRectangle(c.border, c.border, barfilled, c.height);
                c.dc.drawText(tx, ty, numtext, n);
                c.dc.setForeground(c.textNumColor);
                c.dc.setClipRectangle(c.border + barfilled, c.border, barlength - barfilled, c.height);
                c.dc.drawText(tx, ty, numtext, n);
                c.dc.clearClipRectangle();
            }
        }
    }
}

void ThemeEngine::just_x(CL_s* c, FXint& tx,FXint& ix,FXint tw,FXint iw){
  FXint s=0;
  if(iw && tw) s=4;
  if((c->options&JUSTIFY_LEFT) && (c->options&JUSTIFY_RIGHT)){
    if(c->options&ICON_BEFORE_TEXT){ ix=c->padleft+c->border; tx=c->width-c->padright-c->border-tw; }
    else if(c->options&ICON_AFTER_TEXT){ tx=c->padleft+c->border; ix=c->width-c->padright-c->border-iw; }
    else{ ix=c->border+c->padleft; tx=c->border+c->padleft; }
    }
  else if(c->options&JUSTIFY_LEFT){
    if(c->options&ICON_BEFORE_TEXT){ ix=c->padleft+c->border; tx=ix+iw+s; }
    else if(c->options&ICON_AFTER_TEXT){ tx=c->padleft+c->border; ix=tx+tw+s; }
    else{ ix=c->border+c->padleft; tx=c->border+c->padleft; }
    }
  else if(c->options&JUSTIFY_RIGHT){
    if(c->options&ICON_BEFORE_TEXT){ tx=c->width-c->padright-c->border-tw; ix=tx-iw-s; }
    else if(c->options&ICON_AFTER_TEXT){ ix=c->width-c->padright-c->border-iw; tx=ix-tw-s; }
    else{ ix=c->width-c->padright-c->border-iw; tx=c->width-c->padright-c->border-tw; }
    }
  else{
    if(c->options&ICON_BEFORE_TEXT){ ix=c->border+c->padleft+(c->width-c->padleft-c->padright-(c->border<<1)-tw-iw-s)/2; tx=ix+iw+s; }
    else if(c->options&ICON_AFTER_TEXT){ tx=c->border+c->padleft+(c->width-c->padleft-c->padright-(c->border<<1)-tw-iw-s)/2; ix=tx+tw+s; }
    else{ ix=c->border+c->padleft+(c->width-c->padleft-c->padright-(c->border<<1)-iw)/2; tx=c->border+c->padleft+(c->width-c->padleft-c->padright-(c->border<<1)-tw)/2; }
    }
  }
  
void ThemeEngine::just_y(CL_s* c, FXint& ty,FXint& iy,FXint th,FXint ih){
  if((c->options&JUSTIFY_TOP) && (c->options&JUSTIFY_BOTTOM)){
    if(c->options&ICON_ABOVE_TEXT){ iy=c->padtop+c->border; ty=c->height-c->padbottom-c->border-th; }
    else if(c->options&ICON_BELOW_TEXT){ ty=c->padtop+c->border; iy=c->height-c->padbottom-c->border-ih; }
    else{ iy=c->border+c->padtop; ty=c->border+c->padtop; }
    }
  else if(c->options&JUSTIFY_TOP){
    if(c->options&ICON_ABOVE_TEXT){ iy=c->padtop+c->border; ty=iy+ih; }
    else if(c->options&ICON_BELOW_TEXT){ ty=c->padtop+c->border; iy=ty+th; }
    else{ iy=c->border+c->padtop; ty=c->border+c->padtop; }
    }
  else if(c->options&JUSTIFY_BOTTOM){
    if(c->options&ICON_ABOVE_TEXT){ ty=c->height-c->padbottom-c->border-th; iy=ty-ih; }
    else if(c->options&ICON_BELOW_TEXT){ iy=c->height-c->padbottom-c->border-ih; ty=iy-th; }
    else{ iy=c->height-c->padbottom-c->border-ih; ty=c->height-c->padbottom-c->border-th; }
    }
  else{
    if(c->options&ICON_ABOVE_TEXT){ iy=c->border+c->padtop+(c->height-c->padbottom-c->padtop-(c->border<<1)-th-ih)/2; ty=iy+ih; }
    else if(c->options&ICON_BELOW_TEXT){ ty=c->border+c->padtop+(c->height-c->padbottom-c->padtop-(c->border<<1)-th-ih)/2; iy=ty+th; }
    else{ iy=c->border+c->padtop+(c->height-c->padbottom-c->padtop-(c->border<<1)-ih)/2; ty=c->border+c->padtop+(c->height-c->padbottom-c->padtop-(c->border<<1)-th)/2; }
    }
  }
  