
#include <fx.h>
#include <gdk/gdk.h>
#include <gdk/gdkx.h>
#include <gtk-2.0/gtk/gtk.h>
#include <X11/Xlib.h>

#include "fxdefs.h"
#include "ThemeEngine.h"

static GtkWidget* window;
static GtkWidget* button;
static GtkWidget* entry;
static GtkWidget* fixed;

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
	gtk_container_add(GTK_CONTAINER(window), fixed);
    gtk_container_add(GTK_CONTAINER(fixed), button);
    gtk_container_add(GTK_CONTAINER(fixed), entry);
    gtk_widget_realize(window);
    gtk_widget_realize(button);
    gtk_widget_realize(entry);

	init = true;
}

void Gtk2Engine::paintWindow(CW_s c)
{
    FXDCWindowExpose* dc = static_cast<FXDCWindowExpose*>(&c.dc);
    init_engine();
    GdkDrawable* drawable = gdk_window_foreign_new(dc->id());
    GtkStyle* style = gtk_style_attach(window->style, drawable);

    // window background
    gtk_paint_box(style, drawable, GTK_STATE_NORMAL, GTK_SHADOW_NONE, NULL, window, NULL,
    	0, 0, c.width, c.height);

    gdk_flush();
    gtk_style_detach(style);
}

void Gtk2Engine::paintButton(CB_s c)
{
    FXDCWindowExpose* dc = static_cast<FXDCWindowExpose*>(&c.dc);
    init_engine();
    GdkDrawable* drawable = gdk_window_foreign_new(dc->id());
    GtkStyle* style = gtk_style_attach(button->style, drawable);
    
    paintWindow(c);

    // paint button
	if (c.enabled && c.underCursor && (c.state == STATE_DOWN))
	{
		// pressed
	    gtk_paint_box(style, drawable, GTK_STATE_ACTIVE, GTK_SHADOW_IN, NULL, button, "button",
	    	c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);
	}
	else
	{
		if (c.underCursor || !(c.options & BUTTON_TOOLBAR))
		{
			if (c.enabled)
			{
				if (c.underCursor)
				{
					// highlighted
					gtk_paint_box(style, drawable, GTK_STATE_PRELIGHT, GTK_SHADOW_OUT, NULL, button, "button",
						c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);
				}
				else
				{
					// normal
					gtk_paint_box(style, drawable, GTK_STATE_NORMAL, GTK_SHADOW_OUT, NULL, button, "button",
						c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);
				}
			}
			else
			{
				// disabled
				gtk_paint_box(style, drawable, GTK_STATE_INSENSITIVE, GTK_SHADOW_OUT, NULL, button, "button",
					c.ev->rect.x, c.ev->rect.y, c.ev->rect.w, c.ev->rect.h);
			}
		}
	}

    gdk_flush();
    gtk_style_detach(style);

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
	    	dc->drawIcon(c.icon, ix, iy);
	    else
	    	dc->drawIconSunken(c.icon, ix, iy);
    }
    if (!c.label.empty())
    {
	    dc->setFont(c.font);
		dc->setForeground(c.textColor);
		drawLabel(c, tx, ty, tw, th);
    }
}

void Gtk2Engine::paintTextField(CTF_s c)
{
    FXDCWindowExpose* dc = static_cast<FXDCWindowExpose*>(&c.dc);
    init_engine();
    GdkDrawable* drawable = gdk_window_foreign_new(dc->id());
    GtkStyle* style = gtk_style_attach(entry->style, drawable);

    paintWindow(c);

    // entry
    if (c.enabled)
	    gtk_paint_box(style, drawable, GTK_STATE_NORMAL, GTK_SHADOW_IN, NULL, entry, "entry",
	    	0, 0, c.width, c.height);
	else
	    gtk_paint_box(style, drawable, GTK_STATE_INSENSITIVE, GTK_SHADOW_NONE, NULL, entry, "entry",
	    	0, 0, c.width, c.height);
    gdk_flush();
    gtk_style_detach(style);

    drawTextRange(c, 0, c.contents.length());
}
