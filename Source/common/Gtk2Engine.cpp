
#include <fx.h>
#include <gdk/gdk.h>
#include <gtk-2.0/gdk/gdkx.h>
#include <gtk-2.0/gtk/gtk.h>
#include <X11/Xlib.h>

#include "fxdefs.h"
#include "ThemeEngine.h"

class DCWindowExpose : public FXDCWindow {
public:
    FXDrawable* getSurface() const { return surface; }
};

static GdkPixmap* pm = NULL;
static gint pmw = 0, pmh = 0;

static GtkWidget* window; // used as main root window
static GtkWidget* window2; // used for paintWindow. This is done so the primary background color doesn't change in BOILERPLATE
static GtkWidget* fixed;
static GtkWidget* button;
static GtkWidget* entry;
static GtkWidget* check_button;
static GtkWidget* radio_button;
static GtkWidget* menu_item;
static GtkWidget* check_menu_item;
static GtkWidget* radio_menu_item;
static GtkWidget* separator_menu_item;
static GtkWidget* menubar;
static GtkWidget* menubar_item;
static GtkWidget* hscrollbar;
static GtkWidget* vscrollbar;
static GtkWidget* notebook;
static GtkWidget* statusbar;
static GtkWidget* hslider;
static GtkWidget* vslider;
static GtkWidget* progressbar;
static GtkWidget* treeview;

static GdkColor makeGdkColor(FXColor color)
{
    return GdkColor{ 0,
        static_cast<guint16>(FXREDVAL(color)*256),
        static_cast<guint16>(FXGREENVAL(color)*256),
        static_cast<guint16>(FXBLUEVAL(color)*256)
    };
}

static GdkColor makePrelightColor(FXColor color)
{
    // "Can you imagine a color that doesn't exist?"
    // we want a lighter and desaturated color for active header items and mouseover states
    FXfloat h,s,v,r,g,b;
    r = FXREDVAL(color)/255.0f;
    g = FXGREENVAL(color)/255.0f;
    b = FXBLUEVAL(color)/255.0f;
    fxrgb_to_hsv(h, s, v, r, g, b);
    s = 0.1f;
    v = 0.9f;
    fxhsv_to_rgb(r, g, b, h, s, v);

    return GdkColor{ 0,
        static_cast<guint16>(r * 65535.0f + 0.5f),
        static_cast<guint16>(g * 65535.0f + 0.5f),
        static_cast<guint16>(b * 65535.0f + 0.5f)
    };
}

static void initEngine(FXApp* app) {
	static FXbool init = false;
	if (init)
		return;

    // init gtk

    int (*oldErrorHandler)(Display *, XErrorEvent *) = XSetErrorHandler(NULL);
    gtk_init(NULL, NULL);
    XSetErrorHandler(oldErrorHandler);

    // override gtk-color-scheme

    GdkColor base_color = makeGdkColor(app->getBackColor()); // (back color and base is flipped in FOX)
    GdkColor bg_color = makeGdkColor(app->getBaseColor());
    GdkColor fg_color = makeGdkColor(app->getForeColor());
    GdkColor border_color = makeGdkColor(app->getBorderColor());
    GdkColor shadow_color = makeGdkColor(app->getShadowColor());
    GdkColor selected_bg_color = makeGdkColor(app->getSelbackColor());
    GdkColor selected_fg_color = makeGdkColor(app->getSelforeColor());
    GdkColor tooltip_bg_color = makeGdkColor(app->getTipbackColor());
    GdkColor tooltip_fg_color = makeGdkColor(app->getTipforeColor());
    GdkColor hilite_color = makeGdkColor(app->getHiliteColor());
    GdkColor prelight_color = makePrelightColor(app->getSelbackColor());
    GdkColor menu_bg_prelight_color = makeGdkColor(app->getSelMenuBackColor());
    GdkColor menu_fg_prelight_color = makeGdkColor(app->getSelMenuTextColor());
    FXString scheme = FXStringFormat(
        "base_color:%s\n"
        "bg_color:%s\n"
        "fg_color:%s\n"
        "text_color:%s\n"
        "border_color:%s\n"
        "shadow_color:%s\n"
        "selected_bg_color:%s\n"
        "selected_fg_color:%s\n"
        "tooltip_bg_color:%s\n"
        "tooltip_fg_color:%s\n"
        "hilite_color:%s\n"
        "prelight_color:%s\n"
        "menu_bg_prelight_color:%s\n"
        "menu_fg_prelight_color:%s\n",
        gdk_color_to_string(&base_color), // base color
        gdk_color_to_string(&bg_color), // back color
        gdk_color_to_string(&fg_color), // fore color
        gdk_color_to_string(&fg_color), // text color
        gdk_color_to_string(&border_color), // back color
        gdk_color_to_string(&shadow_color), // shadow color
        gdk_color_to_string(&selected_bg_color), // selected background
        gdk_color_to_string(&selected_fg_color), // selected foreground
        gdk_color_to_string(&tooltip_bg_color), // tooltip background color
        gdk_color_to_string(&tooltip_fg_color), // tooltip foreground color
        gdk_color_to_string(&hilite_color), // hilighted background color
        gdk_color_to_string(&prelight_color), // mouseover color
        gdk_color_to_string(&menu_bg_prelight_color), // selected menu color
        gdk_color_to_string(&menu_fg_prelight_color) // selected menu color
    );
    GtkSettings* settings = gtk_settings_get_default();
    g_object_set(settings, "gtk-color-scheme", scheme.text(), NULL);
    gtk_rc_parse_string(
        "style \"fox\" {\n"
        "    bg[NORMAL] = @bg_color\n"
        "    bg[PRELIGHT] = @prelight_color\n"
        "    bg[ACTIVE] = @bg_color\n"
        "    bg[SELECTED] = @selected_bg_color\n"
        "    bg[INSENSITIVE] = @bg_color\n"
        "    fg[NORMAL] = @fg_color\n"
        "    fg[PRELIGHT] = @fg_color\n"
        "    fg[ACTIVE] = @fg_color\n"
        "    fg[SELECTED] = @selected_fg_color\n"
        "    fg[INSENSITIVE] = @border_color\n"
        "    base[NORMAL] = @base_color\n"
        "    base[PRELIGHT] = @base_color\n"
        "    base[ACTIVE] = @hilite_color\n"
        "    base[SELECTED] = @selected_bg_color\n"
        "    base[INSENSITIVE] = @bg_color\n"
        "    text[NORMAL] = @text_color\n"
        "    text[PRELIGHT] = @text_color\n"
        "    text[ACTIVE] = @selected_fg_color\n"
        "    text[SELECTED] = @selected_fg_color\n"
        "    text[INSENSITIVE] = @border_color\n"
        "}\n"
        "class \"GtkWidget\" style \"fox\"\n"
        "style \"fox-menu\" {\n"
        "    bg[PRELIGHT] = @menu_bg_prelight_color\n"
        "    fg[PRELIGHT] = @menu_fg_prelight_color\n"
        "}\n"
        "class \"GtkMenuItem\" style \"fox-menu\"\n"
        "style \"fox-menu-separator\" {\n"
        "    bg[NORMAL] = @border_color\n"
        "    bg[PRELIGHT] = @border_color\n"
        "    bg[ACTIVE] = @border_color\n"
        "    bg[INSENSITIVE] = @border_color\n"
        "}\n"
        "class \"GtkSeparatorMenuItem\" style \"fox-menu-separator\"\n"
        "style \"fox-header-item\" {\n"
        "    bg[SELECTED] = @prelight_color\n"
        "}\n"
        "widget_class \"*.<GtkTreeView>.<GtkButton>\" style \"fox-header-item\"\n"
        );
    gtk_rc_reset_styles(settings);
 
    // init dummy widgets for rendering

	window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    window2 = gtk_window_new(GTK_WINDOW_POPUP);
	fixed = gtk_fixed_new();
    button = gtk_button_new();
    entry = gtk_entry_new();
    check_button = gtk_check_button_new();
    radio_button = gtk_radio_button_new(NULL);
    menu_item = gtk_menu_item_new();
    check_menu_item = gtk_check_menu_item_new();
    radio_menu_item = gtk_radio_menu_item_new(NULL);
    separator_menu_item = gtk_separator_menu_item_new();
    menubar = gtk_menu_bar_new();
    menubar_item = gtk_menu_item_new();
    hscrollbar = gtk_hscrollbar_new(NULL);
    vscrollbar = gtk_vscrollbar_new(NULL);
    notebook = gtk_notebook_new();
    statusbar = gtk_statusbar_new();
    hslider = gtk_hscale_new(NULL);
    vslider = gtk_vscale_new(NULL);
    progressbar = gtk_progress_bar_new();
    treeview = gtk_tree_view_new();
	gtk_container_add(GTK_CONTAINER(window), fixed);
    gtk_container_add(GTK_CONTAINER(fixed), button);
    gtk_container_add(GTK_CONTAINER(fixed), entry);
    gtk_container_add(GTK_CONTAINER(fixed), check_button);
    gtk_container_add(GTK_CONTAINER(fixed), radio_button);
    gtk_container_add(GTK_CONTAINER(fixed), menu_item);
    gtk_container_add(GTK_CONTAINER(fixed), check_menu_item);
    gtk_container_add(GTK_CONTAINER(fixed), radio_menu_item);
    gtk_container_add(GTK_CONTAINER(fixed), separator_menu_item);
    gtk_container_add(GTK_CONTAINER(fixed), menubar);
    gtk_container_add(GTK_CONTAINER(menubar), menubar_item);
    gtk_container_add(GTK_CONTAINER(fixed), hscrollbar);
    gtk_container_add(GTK_CONTAINER(fixed), vscrollbar);
    gtk_container_add(GTK_CONTAINER(fixed), notebook);
    gtk_container_add(GTK_CONTAINER(fixed), statusbar);
    gtk_container_add(GTK_CONTAINER(fixed), hslider);
    gtk_container_add(GTK_CONTAINER(fixed), vslider);
    gtk_container_add(GTK_CONTAINER(fixed), progressbar);
    gtk_container_add(GTK_CONTAINER(fixed), treeview);
    gtk_widget_realize(window);
    gtk_widget_realize(window2);
    gtk_widget_realize(button);
    gtk_widget_realize(entry);
    gtk_widget_realize(check_button);
    gtk_widget_realize(radio_button);
    gtk_widget_realize(menu_item);
    gtk_widget_realize(check_menu_item);
    gtk_widget_realize(radio_menu_item);
    gtk_widget_realize(separator_menu_item);
    gtk_widget_realize(menubar);
    gtk_widget_realize(menubar_item);
    gtk_widget_realize(hscrollbar);
    gtk_widget_realize(vscrollbar);
    gtk_widget_realize(notebook);
    gtk_widget_realize(statusbar);
    gtk_widget_realize(hslider);
    gtk_widget_realize(vslider);
    gtk_widget_realize(progressbar);
    gtk_widget_realize(treeview);
    gtk_tree_view_append_column((GtkTreeView*)treeview, gtk_tree_view_column_new());
    gtk_tree_view_append_column((GtkTreeView*)treeview, gtk_tree_view_column_new());
    gtk_tree_view_append_column((GtkTreeView*)treeview, gtk_tree_view_column_new());
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(treeview), true);

	init = true;
}

static FXImage* imgFromGdkPixmap(FXApp* app, GdkPixmap* pm, int width, int height)
{
    GdkPixbuf* pixbuf = gdk_pixbuf_get_from_drawable(
        NULL, pm, gtk_widget_get_colormap(window),
        0, 0, 0, 0, width, height
    );

    if (!pixbuf)
        return NULL;

    int rowstride = gdk_pixbuf_get_rowstride(pixbuf);
    int n_channels = gdk_pixbuf_get_n_channels(pixbuf);
    guchar* pixels = gdk_pixbuf_get_pixels(pixbuf);

    FXColor* data = nullptr;
    FXMALLOC(&data, FXColor, width * height);

    // convert to FXColor
    for (int y = 0; y < height; ++y) {
        guchar* src = pixels + y * rowstride;
        FXColor* dst = data + y * width;
        for (int x = 0; x < width; ++x) {
            dst[x] = FXRGB(
                src[x * n_channels + 0],
                src[x * n_channels + 1],
                src[x * n_channels + 2]
            );
        }
    }

    FXImage* img = new FXImage(app, data, IMAGE_OWNED, width, height);
    img->create();
    g_object_unref(pixbuf);
    return img;
}

#define BOILERPLATE(widget) \
    initEngine(c.dc.getApp()); \
    if (c.width == 0 || c.height == 0 || !widget) return; \
    if (pmw < c.width || pmh < c.height) \
    { \
        if (pm) g_object_unref(pm); \
        pmw = MAX(pmw, c.width); pmh = MAX(pmh, c.height); \
        pm = gdk_pixmap_new(window->window, pmw, pmh, -1); \
    } \
    widget->allocation = { 0, 0, c.width, c.height }; \
    GdkColor back_Color = makeGdkColor(c.backColor); \
    GdkColor prelight_color = makePrelightColor(c.backColor); \
    gtk_widget_modify_bg(widget, GTK_STATE_NORMAL, &back_Color); \
    gtk_widget_modify_bg(widget, GTK_STATE_PRELIGHT, \
        /* reset to rc color if the widget doesn't have a different bg */ \
        c.backColor != c.dc.getApp()->getBaseColor() ? &prelight_color : NULL \
    ); \
    gtk_widget_ensure_style(widget); \
    GtkStyle* style = gtk_style_attach(widget->style, pm); \
    [[maybe_unused]] GtkStateType state = c.underCursor ? GTK_STATE_PRELIGHT : GTK_STATE_NORMAL; \
    if (!c.enabled) state = GTK_STATE_INSENSITIVE; \
    else if (c.hasSelection) state = GTK_STATE_SELECTED; \
    gtk_paint_box(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, NULL, window, "base", 0, 0, c.width, c.height);

#define DRAW_PIXMAP \
    gdk_flush(); \
    XCopyArea( \
        (Display*)c.dc.getApp()->getDisplay(), \
        GDK_PIXMAP_XID(pm), \
        static_cast<DCWindowExpose&>(c.dc).getSurface()->id(), \
        GDK_GC_XGC(style->fg_gc[state]), 0, 0, c.width, c.height, 0, 0 \
    ); \
    gtk_style_detach(style);

#define ALLOCATE_MENU_ITEM(tx, ty, ix, iy, icon) \
    tx = c.height, ty = c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2; \
    ix = 0, iy = 0; \
    if (icon) { ix = (c.height - icon->getWidth()) / 2; iy = (c.height - icon->getHeight()) / 2; }

void Gtk2Engine::paintWindow(CW_s c)
{
    BOILERPLATE(window2)

    gtk_paint_box(style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, NULL, window, "base", 0, 0, c.width, c.height);

    DRAW_PIXMAP
}

void Gtk2Engine::paintButton(CB_s c)
{
    BOILERPLATE(button)

    // widget
    GtkShadowType shadow = GTK_SHADOW_OUT;
    if (c.state == STATE_DOWN)
    {
    	state = GTK_STATE_ACTIVE;
    	shadow = GTK_SHADOW_IN;
    }

    if ((c.underCursor && c.enabled) || !(c.options & BUTTON_TOOLBAR))
	    gtk_paint_box(style, pm, state, shadow, NULL, button, "button",
	    		0, 0, c.width, c.height);
    if (c.focused)
    	gtk_paint_focus(style, pm, state, NULL, button, "button", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    // icon and text
    FXint tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;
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

    // shift a bit when pressed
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

void Gtk2Engine::paintToggleButton(CTB_s c)
{
    BOILERPLATE(button)
    state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;

    // widget
    GtkShadowType shadow = c.state == STATE_DOWN ? GTK_SHADOW_IN : GTK_SHADOW_OUT;

    if ((c.underCursor && c.enabled) || c.state == STATE_DOWN || !(c.options & BUTTON_TOOLBAR))
        gtk_paint_box(style, pm, state, shadow, NULL, button, "button",
                0, 0, c.width, c.height);
    if (c.focused)
        gtk_paint_focus(style, pm, state, NULL, button, "button", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    int tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;

    // Place text & icon
    if (c.state && !c.label.empty())
    {
        tw = c.lw;
        th = c.lh;
    }
    if (c.state && c.alticon)
    {
        iw = c.alticon->getWidth();
        ih = c.alticon->getHeight();
    }
    else if (c.icon)
    {
        iw = c.icon->getWidth();
        ih = c.icon->getHeight();
    }

    just_x(c, tx, ix, tw, iw);
    just_y(c, ty, iy, th, ih);

    // Shift a bit when pressed
    if ((c.down || ((c.options & TOGGLEBUTTON_KEEPSTATE) && state)) && (c.options & (FRAME_RAISED | FRAME_SUNKEN)))
    {
        ++tx;
        ++ty;
        ++ix;
        ++iy;
    }

    // Draw enabled state
    if (c.enabled)
    {
        if (state && c.alticon)
        {
            c.dc.drawIcon(c.alticon, ix, iy);
        }
        else if (c.icon)
        {
            c.dc.drawIcon(c.icon, ix, iy);
        }
        if (state && !c.altlabel.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            drawLabelAlt(c, tx, ty, tw, th);
        }
        else if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            drawLabel(c, tx, ty, tw, th);
        }
    }
    // Draw grayed-out state
    else
    {
        if (c.state && c.alticon)
        {
            c.dc.drawIconSunken(c.alticon, ix, iy);
        }
        else if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
        if (c.state && !c.altlabel.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.borderColor);
            drawLabelAlt(c, tx, ty, tw, th);
        }
        else if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.borderColor);
            drawLabel(c, tx, ty, tw, th);
        }
    }
}

void Gtk2Engine::paintArrowButton(CAB_s c)
{
    BOILERPLATE(button)
    GtkArrowType arrow = GTK_ARROW_NONE;
    if (c.options & ARROW_LEFT) arrow = GTK_ARROW_LEFT;
    else if (c.options & ARROW_RIGHT) arrow = GTK_ARROW_RIGHT;
    else if (c.options & ARROW_UP) arrow = GTK_ARROW_UP;
    else if (c.options & ARROW_DOWN) arrow = GTK_ARROW_DOWN;

    FXint ax = c.width / 2 - c.arrowSize / 2;
    FXint ay = c.height / 2 - c.arrowSize / 2;

    // widget
    GtkShadowType shadow = GTK_SHADOW_OUT;
    if (c.state == STATE_DOWN)
        shadow = GTK_SHADOW_IN;

    if ((c.underCursor && c.enabled) || !(c.options & ARROW_TOOLBAR))
        gtk_paint_box(style, pm, state, shadow, NULL, button, "button",
                0, 0, c.width, c.height);
    if (c.focused)
        gtk_paint_focus(style, pm, state, NULL, button, "button", 0, 0, c.width, c.height);

    gtk_paint_arrow(style, pm, state, shadow, NULL, button, "button", arrow, TRUE, ax, ay, c.arrowSize, c.arrowSize);

    DRAW_PIXMAP
}

#define MENUBUTTONARROW_WIDTH     11
#define MENUBUTTONARROW_HEIGHT    5

void Gtk2Engine::paintMenuButton(CMB_s c)
{
    BOILERPLATE(button)
    state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;

    // widget
    GtkShadowType shadow = c.state == STATE_DOWN ? GTK_SHADOW_IN : GTK_SHADOW_OUT;

    gtk_paint_box(style, pm, state, shadow, NULL, button, "button",
            0, 0, c.width, c.height);
    if (c.focused)
        gtk_paint_focus(style, pm, state, NULL, button, "button", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    FXint tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;
    FXPoint points[3];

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
    just_x(c, tx, ix, tw, iw);
    just_y(c, ty, iy, th, ih);

    // Move a bit when pressed
    if (state)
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
            drawLabel(c, tx, ty, tw, th);
        }
        else
        {
            c.dc.setForeground(c.borderColor);
            drawLabel(c, tx, ty, tw, th);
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

void Gtk2Engine::paintTextField(CTF_s c)
{
    BOILERPLATE(entry)

    // widget
    gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, entry, "entry",
    	0, 0, c.width, c.height);

    DRAW_PIXMAP

    drawTextRange(c, 0, c.contents.length());
}

void Gtk2Engine::drawCursor(CTF_s c, FXuint state)
{
	paintTextField(c);
    // draw caret
    if (state & FLAG_CARET)
    {
        int xx = coord(c, c.cursor) - 1;
        c.dc.setForeground(c.cursorColor);
        c.dc.fillRectangle(xx, c.padtop + c.border, 1, c.height - c.padbottom - c.padtop - (c.border << 1));
        c.dc.fillRectangle(xx - 2, c.padtop + c.border, 5, 1);
        c.dc.fillRectangle(xx - 2, c.height - c.border - c.padbottom - 1, 5, 1);
    }
}

void Gtk2Engine::paintCheckButton(CCB_s c)
{
    BOILERPLATE(check_button)

    FXint tx, ty, ix, is;
	gtk_widget_style_get(check_button, "indicator-size", &is, NULL);
    tx = c.height;
    ty = (c.height - c.font->getTextHeight(c.label)) / 2;
    ix = (tx - is) / 2;

    // widget
    switch (c.check) {
    case false:
		gtk_paint_check(style, pm, state, GTK_SHADOW_OUT, NULL, check_button, "checkbutton", ix, ix, is, is); break;
	case true:
		gtk_paint_check(style, pm, state, GTK_SHADOW_IN, NULL, check_button, "checkbutton", ix, ix, is, is); break;
	case MAYBE:
		gtk_paint_check(style, pm, state, GTK_SHADOW_ETCHED_IN, NULL, check_button, "checkbutton", ix, ix, is, is); break;
    }
    if (c.focused)
    	gtk_paint_focus(style, pm, state, NULL, check_button, "checkbutton", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    // Text
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        c.dc.setForeground(c.enabled ? c.textColor : c.borderColor);
        drawLabel(c, tx, ty, c.font->getTextWidth(c.label), c.height);
    }
}

void Gtk2Engine::paintRadioButton(CRB_s c)
{
    BOILERPLATE(radio_button)

    FXint tx, ty, ix, is;
    gtk_widget_style_get(radio_button, "indicator-size", &is, NULL);
    tx = c.height;
    ty = (c.height - c.font->getTextHeight(c.label)) / 2;
    ix = (tx - is) / 2;

    // widget
    switch (c.check) {
    case false:
        gtk_paint_option(style, pm, state, GTK_SHADOW_OUT, NULL, radio_button, "radiobutton", ix, ix, is, is); break;
    case true:
        gtk_paint_option(style, pm, state, GTK_SHADOW_IN, NULL, radio_button, "radiobutton", ix, ix, is, is); break;
    case MAYBE:
        gtk_paint_option(style, pm, state, GTK_SHADOW_ETCHED_IN, NULL, radio_button, "radiobutton", ix, ix, is, is); break;
    }
    if (c.focused)
        gtk_paint_focus(style, pm, state, NULL, radio_button, "radiobutton", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    // Text
    if (!c.label.empty())
    {
        c.dc.setFont(c.font);
        c.dc.setForeground(c.enabled ? c.textColor : c.borderColor);
        drawLabel(c, tx, ty, c.font->getTextWidth(c.label), c.height);
    }
}

void Gtk2Engine::paintOptionMenu(COM_s c)
{
    BOILERPLATE(button)

    // widget
    if ((c.underCursor && c.enabled) || !(c.options & BUTTON_TOOLBAR))
        gtk_paint_box(style, pm, state, GTK_SHADOW_OUT, NULL, button, "button",
                0, 0, c.width, c.height);
    if (c.focused)
        gtk_paint_focus(style, pm, state, NULL, button, "button", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    // icon and text
    FXint tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;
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

void Gtk2Engine::paintMenuCommand(CMCo_s c)
{
    FXint tx, ty, ix, iy, ax = c.width - c.font->getTextWidth(c.accel) - 5;
    ALLOCATE_MENU_ITEM(tx, ty, ix, iy, c.icon)
    BOILERPLATE(menu_item)

    // widget
    if (c.enabled && c.active)
        gtk_paint_box(style, pm, GTK_STATE_PRELIGHT, GTK_SHADOW_NONE, NULL, menu_item, "menuitem", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    // icons and text
    if (!c.enabled)
    {
        if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.borderColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    else if (c.active)
    {
        // !!! Hack here !!!
        if (c.icon)
        {
            FXColor* tmpdata;
            FXuint w = c.icon->getWidth();
            FXuint h = c.icon->getHeight();

            // Save original pixels
            FXMEMDUP(&tmpdata, c.icon->getData(), FXColor, w * h);

            // Blend to selection color
            c.icon->blend(c.selbackColor);
            c.icon->render();

            // Restore original pixels
            c.icon->setData(tmpdata, IMAGE_KEEP | IMAGE_OWNED, w, h);

            c.dc.drawIcon(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.seltextColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(c.height + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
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
            FXMEMDUP(&tmpdata, c.icon->getData(), FXColor, w * h);

            // Blend to background color
            c.icon->blend(c.backColor);
            c.icon->render();

            // Restore original pixels
            c.icon->setData(tmpdata, IMAGE_KEEP | IMAGE_OWNED, w, h);

            c.dc.drawIcon(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(c.height + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
}

void Gtk2Engine::paintMenuCascade(CMCa_s c)
{
    BOILERPLATE(menu_item)

    gfloat arrow_scaling = 0.7f;
    gtk_widget_style_get(menu_item, "arrow-scaling", &arrow_scaling, NULL);
    FXint arrow_size = c.height * arrow_scaling;
    FXint arrow_margin = (c.height - arrow_size) / 2;

    // widget
    if (c.enabled && c.active)
        gtk_paint_box(style, pm, GTK_STATE_PRELIGHT, GTK_SHADOW_NONE, NULL, menu_item, "menuitem", 0, 0, c.width, c.height);

    gtk_paint_arrow(style, pm, c.enabled && c.active ? GTK_STATE_ACTIVE : state, GTK_SHADOW_NONE, NULL, menu_item, "menuitem", GTK_ARROW_RIGHT, true,
        c.width - arrow_size - arrow_margin, arrow_margin, arrow_size, arrow_size);

    DRAW_PIXMAP

    FXint tx, ty, ix, iy;
    ALLOCATE_MENU_ITEM(tx, ty, ix, iy, c.icon)

    // icons and text
    if (!c.enabled)
    {
        if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.borderColor);
            c.dc.drawText(tx, ty, c.label);
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
    else if (c.active)
    {
        // !!! Hack here !!!
        if (c.icon)
        {
            FXColor* tmpdata;
            FXuint w = c.icon->getWidth();
            FXuint h = c.icon->getHeight();

            // Save original pixels
            FXMEMDUP(&tmpdata, c.icon->getData(), FXColor, w * h);

            // Blend to selection color
            c.icon->blend(c.selbackColor);
            c.icon->render();

            // Restore original pixels
            c.icon->setData(tmpdata, IMAGE_KEEP | IMAGE_OWNED, w, h);

            c.dc.drawIcon(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.seltextColor);
            c.dc.drawText(tx, ty, c.label);
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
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
            FXMEMDUP(&tmpdata, c.icon->getData(), FXColor, w * h);

            // Blend to background color
            c.icon->blend(c.backColor);
            c.icon->render();

            // Restore original pixels
            c.icon->setData(tmpdata, IMAGE_KEEP | IMAGE_OWNED, w, h);

            c.dc.drawIcon(c.icon, ix, iy);
        }
        if (!c.label.empty())
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(tx, ty, c.label);
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
}

void Gtk2Engine::paintMenuCheck(CMCh_s c)
{
    BOILERPLATE(check_menu_item)

    // widget
    if (c.enabled && c.active)
        gtk_paint_box(style, pm, GTK_STATE_PRELIGHT, GTK_SHADOW_NONE, NULL, menu_item, "menuitem", 0, 0, c.width, c.height);

    // cache checkbox
    FXint is;
    gtk_widget_style_get(check_button, "indicator-size", &is, NULL);
    is *= c.scalefloat;
    static FXImage* check[3][5] = {};
    if (!check[c.check][state])
    {
        GdkPixmap* check_pm = gdk_pixmap_new(window->window, is, is, -1);
        GtkShadowType shadow = c.check == MAYBE ? GTK_SHADOW_ETCHED_IN :
            c.check ? GTK_SHADOW_IN : GTK_SHADOW_OUT;

        gdk_draw_drawable(check_pm, style->base_gc[state], pm, (c.height - is) / 2, (c.height - is) / 2, 0, 0, is, is);
        gtk_paint_check(style, check_pm, state, shadow, NULL, check_menu_item, "check", 0, 0, is, is);

        check[c.check][state] = imgFromGdkPixmap(c.dc.getApp(), check_pm, is, is);
        g_object_unref(check_pm);
    }

    FXint tx, ty, ix, iy, ax = c.width - c.font->getTextWidth(c.accel) - 5;
    ALLOCATE_MENU_ITEM(tx, ty, ix, iy, check[c.check][state])
    DRAW_PIXMAP
    c.dc.drawImage(check[c.check][state], ix, iy);

    // text
    if (!c.label.empty())
    {
        if (!c.enabled)
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.borderColor);
            c.dc.drawText(tx + 1, ty + 1, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff) + 1, ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
        else if (c.active)
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.seltextColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
        else
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
}

void Gtk2Engine::paintMenuRadio(CMR_s c)
{
    BOILERPLATE(radio_menu_item)

    // widget
    if (c.enabled && c.active)
        gtk_paint_box(style, pm, GTK_STATE_PRELIGHT, GTK_SHADOW_NONE, NULL, menu_item, "menuitem", 0, 0, c.width, c.height);

    // cache radio
    FXint is;
    gtk_widget_style_get(radio_button, "indicator-size", &is, NULL);
    is *= c.scalefloat;
    static FXImage* radio[3][5] = {};
    if (!radio[c.check][state])
    {
        GdkPixmap* radio_pm = gdk_pixmap_new(window->window, is, is, -1);
        GtkShadowType shadow = c.check == MAYBE ? GTK_SHADOW_ETCHED_IN :
            c.check ? GTK_SHADOW_IN : GTK_SHADOW_OUT;

        gdk_draw_drawable(radio_pm, style->base_gc[state], pm, (c.height - is) / 2, (c.height - is) / 2, 0, 0, is, is);
        gtk_paint_option(style, radio_pm, state, shadow, NULL, radio_menu_item, "radio", 0, 0, is, is);

        radio[c.check][state] = imgFromGdkPixmap(c.dc.getApp(), radio_pm, is, is);
        g_object_unref(radio_pm);
    }

    FXint tx, ty, ix, iy, ax = c.width - c.font->getTextWidth(c.accel) - 5;
    ALLOCATE_MENU_ITEM(tx, ty, ix, iy, radio[c.check][state])
    DRAW_PIXMAP
    c.dc.drawImage(radio[c.check][state], ix, iy);

    // text
    if (!c.label.empty())
    {
        if (!c.enabled)
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.borderColor);
            c.dc.drawText(tx + 1, ty + 1, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff) + 1, ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
        else if (c.active)
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.seltextColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
        else
        {
            c.dc.setFont(c.font);
            c.dc.setForeground(c.textColor);
            c.dc.drawText(tx, ty, c.label);
            if (!c.accel.empty())
            {
                c.dc.drawText(ax, ty, c.accel);
            }
            if (0 <= c.hotoff)
            {
                c.dc.fillRectangle(tx + c.font->getTextWidth(&c.label[0], c.hotoff), ty + 1,
                                 c.font->getTextWidth(&c.label[c.hotoff], wclen(&c.label[c.hotoff])), 1);
            }
        }
    }
}

void Gtk2Engine::paintMenuSeparator(CMS_s c)
{
    BOILERPLATE(separator_menu_item)

    gtk_paint_hline(style, pm, state, NULL, separator_menu_item, "menuitem", 0, c.width, 0);

    DRAW_PIXMAP
}

void Gtk2Engine::paintMenuTitle(CMT_s c)
{
    BOILERPLATE(menubar_item)

    if (c.active)
        gtk_paint_box(style, pm, GTK_STATE_PRELIGHT, GTK_SHADOW_NONE, NULL, menubar_item, "menuitem", 0, 0, c.width, c.height);

    DRAW_PIXMAP

    FXint xx, yy;

    c.dc.setFont(c.font);
    xx = 6;
    yy = 0;

    if (c.enabled)
    {
        if (c.icon)
        {
            c.dc.drawIcon(c.icon, xx, yy + (c.height - c.icon->getHeight()) / 2);
        }

        if (!c.label.empty())
        {
            yy += c.font->getFontAscent() + (c.height - c.font->getFontHeight()) / 2;
            c.dc.setForeground(c.active ? c.hiliteColor : c.textColor);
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
        if (c.icon)
        {
            c.dc.drawIconSunken(c.icon, xx, yy + (c.height - c.icon->getHeight()) / 2);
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

// same as the base engine but we use gtk_paint_arrow as boxes when lines aren't shown
void Gtk2Engine::paintTreeItem(CTrI_s c)
{
    const FXint boxsize = HALFBOX_SIZE * 2;
    // cache right and down arrows
    static FXImage* arrow_right;
    static FXImage* arrow_down;
    if (!arrow_right)
    {
        GdkPixmap* pm = gdk_pixmap_new(window->window, boxsize, boxsize, -1);

        gdk_draw_rectangle(pm, window->style->base_gc[GTK_STATE_NORMAL], true, 0, 0, boxsize, boxsize);
        gtk_paint_arrow(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, NULL, NULL, "arrow", GTK_ARROW_RIGHT, true,
            0, 0, boxsize, boxsize);

        arrow_right = imgFromGdkPixmap(c.dc.getApp(), pm, boxsize, boxsize);

        g_object_unref(pm);
    }
    if (!arrow_down)
    {
        GdkPixmap* pm = gdk_pixmap_new(window->window, boxsize, boxsize, -1);

        gdk_draw_rectangle(pm, window->style->base_gc[GTK_STATE_NORMAL], true, 0, 0, boxsize, boxsize);
        gtk_paint_arrow(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, NULL, NULL, "arrow", GTK_ARROW_DOWN, true,
            0, 0, boxsize, boxsize);

        arrow_down = imgFromGdkPixmap(c.dc.getApp(), pm, boxsize, boxsize);

        g_object_unref(pm);
    }


    FXIcon* i = c.state & OPENED ? c.openIcon : c.closedIcon;
    FXint iw=0, ih=0, tw, th;
    FXint xh = c.xx - c.indent - SIDE_SPACING / 2;
    FXint yh = c.yy + c.hh / 2;

    c.dc.setFont(c.font);
    c.dc.setForeground(c.lineColor);
    c.dc.setBackground(c.backColor);
    c.dc.setStipple(STIPPLE_GRAY,c.pos_x&1,c.pos_y&1);

    // draw boxes
    if ((c.options&TREELIST_SHOWS_BOXES) && c.hasItems) {
        FXbool expanded = (c.options&TREELIST_AUTOSELECT) || c.expanded;
        if (c.options & TREELIST_SHOWS_LINES)
        {
            c.dc.setForeground(c.lineColor);
            c.dc.setBackground(c.backColor);
            c.dc.setFillStyle(FILL_OPAQUESTIPPLED);
            c.dc.fillRectangle(xh + 4, yh - HALFBOX_SIZE, (SIDE_SPACING/2) - 2, 1);
            c.dc.setFillStyle(FILL_SOLID);
            c.dc.drawRectangle(xh, yh - HALFBOX_SIZE, boxsize, boxsize);
            c.dc.setForeground(c.textColor);
            c.dc.fillRectangle(xh + 2, yh, boxsize - 3, 1);
            if(!expanded){
                c.dc.fillRectangle(xh + 4, yh - HALFBOX_SIZE + 2, 1, boxsize - 3);
            }
        }
        else
        {
            c.dc.drawImage(expanded ? arrow_down : arrow_right, xh, yh - HALFBOX_SIZE);
        }
    }

    // draw icon
    c.xx += SIDE_SPACING / 2;
    if (i)
    {
        iw=i->getWidth();
        ih=i->getHeight();
        c.dc.drawIcon(i, c.xx, c.yy + (c.hh - ih)/2);
        c.xx += ICON_SPACING + iw;
    }

    // draw text
    if (!c.label.empty())
    {
        tw = 4 + c.font->getTextWidth(c.label.text(),c.label.length());
        th = 4 + c.font->getFontHeight();
        c.yy += (c.hh - th) / 2;
        if (c.selected) {
            c.dc.setForeground(c.selbackColor);
            c.dc.fillRectangle(c.xx,  c.yy, tw, th);
        }

        if(c.iFocused){
            c.dc.drawFocusRectangle(c.xx+1,c.yy+1,tw-2,th-2);
        }

        if (!c.enabled) {
            c.dc.setForeground(makeShadowColor(c.backColor));
        } else if (c.selected) {
            c.dc.setForeground(c.seltextColor);
        } else {
            c.dc.setForeground(c.textColor);
        }
        c.dc.drawText(c.xx + 2, c.yy + c.font->getFontAscent() + 2, c.label);
    }
}

void Gtk2Engine::paintScrollBar(CSB_s c)
{
    FXbool horizontal = !!(c.options & SCROLLBAR_HORIZONTAL);
    GtkWidget* scrollbar = horizontal ? hscrollbar : vscrollbar;
    BOILERPLATE(scrollbar)
    GtkStateType state2 = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;
    GtkShadowType shadow1 = c.mode == MODE_DEC ? GTK_SHADOW_IN : GTK_SHADOW_OUT;
    GtkShadowType shadow2 = c.mode == MODE_INC ? GTK_SHADOW_IN : GTK_SHADOW_OUT;
    gfloat ascale;
    gint ax, as, tb;
    gtk_widget_style_get(scrollbar, "arrow-scaling", &ascale, NULL);
    gtk_widget_style_get(scrollbar, "trough-border", &tb, NULL);

    gtk_paint_box(style, pm, state2, GTK_SHADOW_IN, NULL, scrollbar, "trough", 0, 0, c.width, c.height);
    if (horizontal)
    {
        as = c.height * ascale;
        ax = c.height / 2 - as / 2;
        gtk_paint_slider(style, pm, state, GTK_SHADOW_OUT, NULL, scrollbar, "slider", c.thumbpos + tb + 1, tb, c.thumbsize - tb * 2 - 1, c.height - tb * 2, GTK_ORIENTATION_HORIZONTAL);
        gtk_paint_box(style, pm, state, shadow1, NULL, scrollbar, "hscrollbar", tb, tb, c.height + 1, c.height - tb * 2);
        gtk_paint_box(style, pm, state, shadow2, NULL, scrollbar, "hscrollbar", c.width - c.height - 1, tb, c.height - tb + 1, c.height - tb * 2);
        gtk_paint_arrow(style, pm, state2, shadow1, NULL, scrollbar, "hscrollbar", GTK_ARROW_LEFT, TRUE, ax, ax, as, as);
        gtk_paint_arrow(style, pm, state2, shadow2, NULL, scrollbar, "hscrollbar", GTK_ARROW_RIGHT, TRUE, c.width - as / 2 - c.height / 2, ax, as, as);
    }
    else
    {
        as = c.width * ascale;
        ax = c.width / 2 - as / 2;
        gtk_paint_slider(style, pm, state, GTK_SHADOW_OUT, NULL, scrollbar, "slider", tb, c.thumbpos + tb + 1, c.width - tb * 2, c.thumbsize - tb * 2 - 1, GTK_ORIENTATION_VERTICAL);
        gtk_paint_box(style, pm, state, shadow1, NULL, scrollbar, "vscrollbar", tb, tb, c.width - tb * 2, c.width + 1);
        gtk_paint_box(style, pm, state, shadow2, NULL, scrollbar, "vscrollbar", tb, c.height - c.width - 1, c.width - tb * 2, c.width - tb + 1);
        gtk_paint_arrow(style, pm, state2, shadow1, NULL, scrollbar, "vscrollbar", GTK_ARROW_UP, TRUE, ax, ax, as, as);
        gtk_paint_arrow(style, pm, state2, shadow2, NULL, scrollbar, "vscrollbar", GTK_ARROW_DOWN, TRUE, ax, c.height - as / 2 - c.width / 2, as, as);
    }

    DRAW_PIXMAP
}

void Gtk2Engine::paintTabItem(CTI_s c)
{
    BOILERPLATE(notebook)
    state = GTK_STATE_ACTIVE;
    GtkPositionType pos = GTK_POS_BOTTOM;
    if (c.flags & TAB_TOP) pos = GTK_POS_TOP;
    else if (c.flags & TAB_BOTTOM) pos = GTK_POS_BOTTOM;
    else if (c.flags & TAB_LEFT) pos = GTK_POS_LEFT;
    else if (c.flags & TAB_RIGHT) pos = GTK_POS_RIGHT;

    gtk_paint_extension(style, pm, state, GTK_SHADOW_OUT, NULL, notebook, "tab", 0, 0, c.width, c.height, pos);

    gtk_style_detach(style);
    FXImage* img = imgFromGdkPixmap(c.dc.getApp(), pm, c.width, c.height);
    c.dc.drawImage(img, 0, 0);
    delete img;

    FXint tw = 0, th = 0, iw = 0, ih = 0, tx, ty, ix, iy;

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

void Gtk2Engine::paintDragCorner(CDC_s c)
{
    BOILERPLATE(statusbar)

    gtk_paint_resize_grip(style, pm, state, NULL, statusbar, "grip", GDK_WINDOW_EDGE_SOUTH_EAST, 0, 0, c.width, c.height);

    DRAW_PIXMAP
}

void Gtk2Engine::paintSlider(CSl_s c)
{
    // note on a FOX quirk that drove me insane here;
    // SLIDER_HORIZONTAL is 0 and can't be bitchecked
    FXbool horizontal = !(c.options & SLIDER_VERTICAL);
    GtkWidget* slider = horizontal ? hslider : vslider;
    BOILERPLATE(slider)

    GtkAdjustment *adjustment = gtk_range_get_adjustment(GTK_RANGE(slider));
    if (adjustment) {
        gtk_adjustment_configure(adjustment, c.pos, c.range[0], c.range[1], c.incr, c.incr, 0);
    } else {
        adjustment = GTK_ADJUSTMENT(gtk_adjustment_new(c.pos, c.range[0], c.range[1], c.incr, c.incr, 0));
        gtk_range_set_adjustment(GTK_RANGE(slider), adjustment);
    }

    gboolean trough_side_details;
    gint trough_border;
    gtk_widget_style_get(slider, "trough-side-details", &trough_side_details, "trough-border", &trough_border, NULL);

    if (trough_side_details)
    {
        if (horizontal)
        {
            gint splitx = FXCLAMP(c.headpos + c.headsize / 2, 0, c.width);
            gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, slider, "trough-lower", 0, 0, splitx, c.height);
            gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, slider, "trough-upper", splitx, 0, c.width - splitx, c.height);
        }
        else
        {
            gint splity = FXCLAMP(c.headpos + c.headsize / 2, 0, c.height);
            gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, slider, "trough-lower", 0, 0, c.width, splity);
            gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, slider, "trough-upper", 0, splity, c.width, c.height - splity);
        }
    }
    else
    {
        gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, slider, "trough", 0, 0, c.width, c.height);
    }

    gtk_paint_slider(style, pm, state, GTK_SHADOW_OUT, NULL, slider, horizontal ? "hscale" : "vscale", c.headpos, 0, c.headsize, c.height, horizontal ? GTK_ORIENTATION_HORIZONTAL : GTK_ORIENTATION_VERTICAL);

    DRAW_PIXMAP
}

void Gtk2Engine::paintProgressBar(CPB_s c)
{
    initEngine(c.dc.getApp());
    if (c.width == 0 || c.height == 0 || !progressbar)
        return;

    FXfloat fraction = (float) c.progress / c.total;

    if (pmw < c.width || pmh < c.height)
    {
        if (pm) g_object_unref(pm);
        pmw = MAX(pmw, c.width); pmh = MAX(pmh, c.height);
        pm = gdk_pixmap_new(window->window, pmw, pmh, -1);
    }

    progressbar->allocation = { 0, 0, c.width, c.height };
    GdkColor back_Color = makeGdkColor(c.barBGColor);
    GdkColor prelight_color = makeGdkColor(c.barColor);
    gtk_widget_modify_bg(progressbar, GTK_STATE_NORMAL, &back_Color);
    gtk_widget_modify_bg(progressbar, GTK_STATE_PRELIGHT, &prelight_color);
    GtkStyle* style = gtk_style_attach(progressbar->style, pm);
    GtkStateType state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;
    gtk_widget_ensure_style(progressbar);

    gtk_paint_box(window->style, pm, GTK_STATE_NORMAL, GTK_SHADOW_NONE, NULL, window, "base", 0, 0, c.width, c.height);

    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbar), fraction);
    gtk_paint_box(style, pm, state, GTK_SHADOW_IN, NULL, progressbar, "trough", 0, 0, c.width, c.height);
    gtk_paint_box(style, pm, GTK_STATE_PRELIGHT, GTK_SHADOW_OUT, NULL, progressbar, "bar",
        style->xthickness, style->ythickness, (c.width - 2 * style->xthickness) * fraction, MAX(0, c.height - 2 * style->ythickness));

    DRAW_PIXMAP
}

// same as above
void Gtk2Engine::drawProgressBarInterior(CPB_s c)
{
    paintProgressBar(c);
}

void Gtk2Engine::paintHeaderItem(CHI_s c)
{
    initEngine(c.dc.getApp());

    if (c.w == 0 || c.h == 0 || !treeview)
        return;

    GtkWidget* treeheader = gtk_tree_view_get_column((GtkTreeView*)treeview, 1)->button;
    if (pmw < c.width || pmh < c.height)
    {
        if (pm) g_object_unref(pm);
        pmw = MAX(pmw, c.width); pmh = MAX(pmh, c.height);
        pm = gdk_pixmap_new(window->window, pmw, pmh, -1);
    }
    treeview->allocation = { c.x, c.y, c.w, c.h };
    GdkColor backColor = { 0,
        static_cast<guint16>(FXREDVAL(c.backColor)*256),
        static_cast<guint16>(FXGREENVAL(c.backColor)*256),
        static_cast<guint16>(FXBLUEVAL(c.backColor)*256)
    };
    gtk_widget_modify_bg(treeheader, GTK_STATE_NORMAL, &backColor);
    GtkStyle* style = gtk_style_attach(treeheader->style, pm);

    GtkStateType state = c.enabled ? GTK_STATE_NORMAL : GTK_STATE_INSENSITIVE;
    if (c.pos == c.activepos) state = GTK_STATE_SELECTED;

    GtkShadowType shadow = c.pressed ? GTK_SHADOW_IN : GTK_SHADOW_OUT;

    gtk_paint_box(style, pm, state, shadow, NULL, treeheader, "button", c.x, c.y, c.w, c.h);

    if (c.state & (HEADER_ARROW_UP|HEADER_ARROW_DOWN))
    {
        const gfloat arrow_scaling = 0.7f;
        gint is = round((gfloat)c.h / 2 * arrow_scaling);
        gtk_paint_arrow(style, pm, state, shadow, NULL, treeheader, "arrow", c.state&HEADER_ARROW_UP ? GTK_ARROW_UP : GTK_ARROW_DOWN, true, c.w + c.x - is * 2, c.y + is, is, is);
    }

    FXImage* img = imgFromGdkPixmap(c.dc.getApp(), pm, c.width, c.height);
    c.dc.setClipRectangle(c.x, c.y, c.w, c.h);
    c.dc.drawImage(img, 0, 0);
    delete img;
    gtk_style_detach(style);

    // Text width and height
    FXint tx, ty, tw=0, th=0, ix, iy=0, iw=0, ih=0, s=0, beg=0, end, t, xx, yy;
    do
    {
        end = beg;
        while (end < c.label.length() && c.label[end] != '\n')
        {
            end++;
        }
        if ((t = c.font->getTextWidth(&c.label[beg], end - beg)) > tw)
        {
            tw = t;
        }
        th += c.font->getFontHeight();
        beg = end + 1;
    }
    while (end < c.label.length());

    // Icon size
    if (c.icon)
    {
        iw = c.icon->getWidth();
        ih = c.icon->getHeight();
    }

    // Icon-text spacing
    if (iw && tw)
    {
        s = ICON_SPACING;
    }

    // Fix x coordinate
    if (c.state & LEFT)
    {
        if (state & BEFORE)
        {
            ix = c.x; tx = ix + iw + s;
        }
        else if (state & AFTER)
        {
            tx = c.x; ix = tx + tw + s;
        }
        else
        {
            ix = c.x; tx = c.x;
        }
    }
    else if (c.state & RIGHT)
    {
        if (c.state & BEFORE)
        {
            tx = c.x + c.w - tw;
            ix = tx - iw - s;
        }
        else if (c.state & AFTER)
        {
            ix = c.x + c.w - iw;
            tx = ix - tw - s;
        }
        else
        {
            ix = c.x + c.w - iw;
            tx = c.x + c.w - tw;
        }
    }
    else
    {
        if (c.state & BEFORE)
        {
            ix = c.x + (c.w - tw - iw - s) / 2;
            tx = ix + iw + s;
        }
        else if (c.state & AFTER)
        {
            tx = c.x + (c.w - tw - iw - s) / 2;
            ix = tx + tw + s;
        }
        else
        {
            ix = c.x + (c.w - iw) / 2;
            tx = c.x + (c.w - tw) / 2;
        }
    }

    // Fix y coordinate
    if (c.state & TOP)
    {
        if (c.state & ABOVE)
        {
            iy = c.y;
            ty = iy + ih;
        }
        else if (c.state & BELOW)
        {
            ty = c.y;
            iy = ty + th;
        }
        else
        {
            iy = c.y;
            ty = c.y;
        }
    }
    else if (c.state & BOTTOM)
    {
        if (c.state & ABOVE)
        {
            ty = c.y + c.h - th;
            iy = ty - ih;
        }
        else if (c.state & BELOW)
        {
            iy = c.y + c.h - ih;
            ty = iy - th;
        }
        else
        {
            iy = c.y + c.h - ih;
            ty = c.y + c.h - th;
        }
    }
    else
    {
        if (c.state & ABOVE)
        {
            iy = c.y + (c.h - th - ih) / 2;
            ty = iy + ih;
        }
        else if (c.state & BELOW)
        {
            ty = c.y + (c.h - th - ih) / 2;
            iy = ty + th;
        }
        else
        {
            iy = c.y + (c.h - ih) / 2;
            ty = c.y + (c.h - th) / 2;
        }
    }

    // Offset a bit when pressed
    if (c.state & PRESSED)
    {
        tx++;
        ty++;
        ix++;
        iy++;
    }

    // Paint icon
    if (c.icon)
    {
        c.dc.drawIcon(c.icon, ix, iy);
    }

    // Text color
    c.dc.setForeground(c.textColor);

    // Draw text
    yy = ty + c.font->getFontAscent();
    tx += c.font->getFontAscent() / 2;
    beg = 0;
    do
    {
        end = beg;
        while (end < c.label.length() && c.label[end] != '\n')
        {
            end++;
        }
        if (state & LEFT)
        {
            xx = tx;
        }
        else if (state & RIGHT)
        {
            xx = tx + tw - c.font->getTextWidth(&c.label[beg], end - beg);
        }
        else
        {
            xx = tx + (tw - c.font->getTextWidth(&c.label[beg], end - beg)) / 2;
        }
        c.dc.drawText(xx, yy, &c.label[beg], end - beg);
        yy += c.font->getFontHeight();
        beg = end + 1;
    }
    while (end < c.label.length());

    // Restore original clip path
    c.dc.clearClipRectangle();
}
