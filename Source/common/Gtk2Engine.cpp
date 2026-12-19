
#include <fx.h>
#include <gdk/gdk.h>
#include <gtk-2.0/gtk/gtk.h>
#include <X11/Xlib.h>

#include "fxdefs.h"
#include "ThemeEngine.h"

static GtkWidget* window;
static GtkWidget* fixed;
static GtkWidget* button;
static GtkWidget* entry;
static GtkWidget* check_button;
static GtkWidget* radio_button;

class FXDCWindowExpose : public FXDCWindow {
public: FXID id() { return surface->id(); }
};

static void init_engine() {
	static FXbool init = false;
	if (init)
		return;

    gtk_init(NULL, NULL);
	window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
	fixed = gtk_fixed_new();
    button = gtk_button_new();
    entry = gtk_entry_new();
    check_button = gtk_check_button_new();
    radio_button = gtk_radio_button_new(NULL);
	gtk_container_add(GTK_CONTAINER(window), fixed);
    gtk_container_add(GTK_CONTAINER(fixed), button);
    gtk_container_add(GTK_CONTAINER(fixed), entry);
    gtk_container_add(GTK_CONTAINER(fixed), check_button);
    gtk_container_add(GTK_CONTAINER(fixed), radio_button);
    gtk_widget_realize(window);
    gtk_widget_realize(button);
    gtk_widget_realize(entry);
    gtk_widget_realize(check_button);
    gtk_widget_realize(radio_button);

	init = true;
}

#define BOILERPLATE(widget) \
    init_engine(); \
    GdkPixmap* pm = gdk_pixmap_new(window->window, c.width, c.height, -1); \
    GtkStyle* style = gtk_style_attach(widget->style, pm); \
    GtkAllocation area = { c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h };

#define DRAW_PIXMAP_AND_FREE \
    drawGdkPixmap(&c, pm); \
    gtk_style_detach(style); \
    g_object_unref(pm);

static void drawGdkPixmap(ThemeEngine::CW_s* c, GdkPixmap* pm)
{
    GdkPixbuf* pixbuf = gdk_pixbuf_get_from_drawable(
        NULL, pm, gtk_widget_get_colormap(window),
        0, 0, 0, 0, c->width, c->height
    );

    if (!pixbuf)
        return;

    int rowstride = gdk_pixbuf_get_rowstride(pixbuf);
    int n_channels = gdk_pixbuf_get_n_channels(pixbuf);
    guchar* pixels = gdk_pixbuf_get_pixels(pixbuf);

    FXColor* data = nullptr;
    FXMALLOC(&data, FXColor, c->width * c->height);

    // convert to FXColor
    for (int y = 0; y < c->height; ++y) {
        guchar* src = pixels + y * rowstride;
        FXColor* dst = data + y * c->width;
        for (int x = 0; x < c->width; ++x) {
            dst[x] = FXRGB(
                src[x * n_channels + 0],
                src[x * n_channels + 1],
                src[x * n_channels + 2]
            );
        }
    }

    FXImage img(c->dc.getApp(), data, IMAGE_OWNED, c->width, c->height);
    img.create();
    c->dc.drawImage(&img, 0, 0);

    g_object_unref(pixbuf);
}

void Gtk2Engine::paintWindow(CW_s c)
{
    BOILERPLATE(window)

    gtk_paint_box(style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, &area, window, NULL,
                  0, 0, c.width, c.height);

    DRAW_PIXMAP_AND_FREE
}

void Gtk2Engine::paintButton(CB_s c)
{
    BOILERPLATE(button)

    gtk_paint_box(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, &area, window, NULL,
    	c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);

    // paint button
    GtkShadowType shadow = GTK_SHADOW_OUT;
    GtkStateType state = c.underCursor ? GTK_STATE_PRELIGHT : GTK_STATE_NORMAL;
    if (!c.enabled) state = GTK_STATE_INSENSITIVE;
    if (c.state == STATE_DOWN)
    {
    	state = GTK_STATE_ACTIVE;
    	shadow = GTK_SHADOW_IN;
    }

    if ((c.underCursor && c.enabled) || !(c.options & BUTTON_TOOLBAR))
	    gtk_paint_box(style, pm, state, shadow, &area, button, "button",
	    		0, 0, c.width, c.height);
    if (c.focused)
    	gtk_paint_focus(style, pm, state, &area, button, "button", 0, 0, c.width, c.height);

    DRAW_PIXMAP_AND_FREE

    // icon and text
    int tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;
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

    just_x(c, tx, ix, tw, iw);
    just_y(c, ty, iy, th, ih);

    // Shift a bit when pressed
    if (c.state && (c.options & (FRAME_RAISED | FRAME_SUNKEN)))
    	{ ++tx; ++ty; ++ix; ++iy; }

    if (c.icon)
    {
    	if (c.enabled)
	    	c.dc.drawIcon(c.icon, ix, iy);
	    else
	    	c.dc.drawIconSunken(c.icon, ix, iy);
    }
    if (!c.label.empty())
    {
	    c.dc.setFont(c.font);
		c.dc.setForeground(c.textColor);
		drawLabel(c, tx, ty, tw, th);
    }
}

void Gtk2Engine::paintTextField(CTF_s c)
{
    BOILERPLATE(entry)

    gtk_paint_box(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, &area, window, NULL,
    	0, 0, c.width, c.height);

    // entry
    GtkStateType state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;
    if (c.underCursor) state = GTK_STATE_PRELIGHT;

    gtk_paint_box(style, pm, state, GTK_SHADOW_IN, &area, entry, "entry",
    	0, 0, c.width, c.height);

    if (c.focused)
    	gtk_paint_focus(style, pm, state, &area, entry, "entry", 0, 0, c.width, c.height);

    DRAW_PIXMAP_AND_FREE

    drawTextRange(c, 0, c.contents.length());
}

void Gtk2Engine::drawCursor(CTF_s c, FXuint _state)
{
	static FXbool blink = true;
	paintTextField(c);
    // Draw caret
    if (blink && (_state^c.flags)&FLAG_CARET)
    {
        int xx = coord(c, c.cursor) - 1;
        c.dc.setForeground(c.cursorColor);
        c.dc.fillRectangle(xx, c.padtop + c.border, 1, c.height - c.padbottom - c.padtop - (c.border << 1));
        c.dc.fillRectangle(xx - 2, c.padtop + c.border, 5, 1);
        c.dc.fillRectangle(xx - 2, c.height - c.border - c.padbottom - 1, 5, 1);
    }
    blink = !blink;
}

void Gtk2Engine::paintCheckButton(CCB_s c)
{
    BOILERPLATE(check_button)

    int tx, is;
	gtk_widget_style_get(check_button, "indicator-size", &tx, NULL);
	gtk_widget_style_get(check_button, "indicator-spacing", &is, NULL);

    gtk_paint_box(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, &area, window, NULL,
    	0, 0, c.width, c.height);

    // check button
    GtkStateType state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;
    if (c.underCursor) state = GTK_STATE_PRELIGHT;
    switch (c.check) {
    case false:
		gtk_paint_check(style, pm, state, GTK_SHADOW_OUT, &area, check_button, "checkbutton", is, is, tx, tx); break;
	case true:
		gtk_paint_check(style, pm, state, GTK_SHADOW_IN, &area, check_button, "checkbutton", is, is, tx, tx); break;
	case MAYBE:
		gtk_paint_check(style, pm, state, GTK_SHADOW_ETCHED_IN, &area, check_button, "checkbutton", is, is, tx, tx); break;
    }
    if (c.focused)
    	gtk_paint_focus(style, pm, state, &area, check_button, "checkbutton", 0, 0, c.width, c.height);

    DRAW_PIXMAP_AND_FREE

    // Text
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        c.dc.setForeground(c.textColor);
        drawLabel(c, tx - is*2, 0, c.width, c.height);
    }
}

void Gtk2Engine::paintRadioButton(CRB_s c)
{
    BOILERPLATE(radio_button)

    int tx, is;
	gtk_widget_style_get(radio_button, "indicator-size", &tx, NULL);
	gtk_widget_style_get(radio_button, "indicator-spacing", &is, NULL);

    gtk_paint_box(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, &area, window, NULL,
    	0, 0, c.width, c.height);

    // radio button
    GtkStateType state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;
    if (c.underCursor) state = GTK_STATE_PRELIGHT;
    switch (c.check) {
    case false:
		gtk_paint_option(style, pm, state, GTK_SHADOW_OUT, &area, radio_button, "radiobutton", is, is, tx, tx); break;
	case true:
		gtk_paint_option(style, pm, state, GTK_SHADOW_IN, &area, radio_button, "radiobutton", is, is, tx, tx); break;
	case MAYBE:
		gtk_paint_option(style, pm, state, GTK_SHADOW_ETCHED_IN, &area, radio_button, "radiobutton", is, is, tx, tx); break;
    }
    if (c.focused)
    	gtk_paint_focus(style, pm, state, &area, radio_button, "radiobutton", 0, 0, c.width, c.height);

    DRAW_PIXMAP_AND_FREE

    // Text
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        c.dc.setForeground(c.textColor);
        drawLabel(c, tx, 0, c.width, c.height);
    }
}
