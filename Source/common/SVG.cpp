
#include "SVG.h"
#include <fxdefs.h>

#define NANOSVG_IMPLEMENTATION
#define NANOSVGRAST_IMPLEMENTATION
#include <nanosvg/nanosvg.h>
#include <nanosvg/nanosvgrast.h>

bool loadSVG(FXString& svgdata, FXColor* &pixels, int &w, int &h)
{
	NSVGimage* image = nsvgParse((char*)svgdata.text(), "px", 1.0f);
	if (image == NULL)
	{
		nsvgDelete(image);
		return false;
	}
	w = FXMAX(w, image->width), h = FXMAX(h, image->height);

	NSVGrasterizer* rast = nsvgCreateRasterizer();
	if (rast == NULL)
	{
		nsvgDeleteRasterizer(rast);
		return false;
	}

	FXMALLOC(&pixels, FXColor, w * h*4);
	nsvgRasterize(rast, image, 0, 0, 1, (unsigned char*)pixels, w, h, w*4);

	nsvgDeleteRasterizer(rast);
	nsvgDelete(image);
	return true;
}

// SVGImage //

FXIMPLEMENT(SVGImage, FXImage, NULL, 0)

SVGImage::SVGImage(FXApp* app, const void* pix, FXuint opts, FXint w, FXint h) : FXImage(app, NULL, opts, w, h)
{
	if (pix)
	{
		FXMemoryStream ms;
		ms.open(FXStreamLoad, (FXuchar*)pix);
		loadPixels(ms);
		ms.close();
	}
}

SVGImage::~SVGImage()
{
}

bool SVGImage::loadPixels(FXStream& store)
{
	FXColor* pixels;
	FXString svgdata;
	store >> svgdata;
	if (!loadSVG(svgdata, pixels, width, height))
		return false;
	setData(pixels, IMAGE_OWNED, width, height);
	return true;
}

bool SVGImage::savePixels(FXStream& store) const
{
	// saving a SVG is not supported
	return false;
}

// SVGIcon //

const FXchar SVGIcon::fileExt[] = "svg";
const FXchar SVGIcon::mimeType[] = "image/svg+xml";

FXIMPLEMENT(SVGIcon, FXIcon, NULL, 0)

SVGIcon::SVGIcon(FXApp* app, const void* pix, FXColor clr, FXuint opts, FXint w, FXint h) : FXIcon(app, NULL, clr, opts, w, h)
{
	if (pix)
	{
		FXMemoryStream ms;
		ms.open(FXStreamLoad, (FXuchar*)pix);
		loadPixels(ms);
		ms.close();
	}
}

SVGIcon::~SVGIcon()
{
}

bool SVGIcon::loadPixels(FXStream& store)
{
	FXColor* pixels;
	FXString svgdata;
	store >> svgdata;
	if (!loadSVG(svgdata, pixels, width, height))
		return false;
	setData(pixels, IMAGE_OWNED, width, height);
	return true;
}

bool SVGIcon::savePixels(FXStream& store) const
{
	// saving a SVG is not supported
	return false;
}
