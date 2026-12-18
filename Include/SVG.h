
#pragma once

#include <fx.h>

class SVGImage : public FXImage {
	FXDECLARE(SVGImage)
protected:
	SVGImage(){}
public:
	SVGImage(FXApp* app, const void* pix=NULL, FXuint opts=0, FXint w=1, FXint h=1);

	virtual bool loadPixels(FXStream& store);
	virtual bool savePixels(FXStream& store) const;

	virtual ~SVGImage();
};

class SVGIcon : public FXIcon {
	FXDECLARE(SVGIcon)
protected:
	SVGIcon(){}
public:
	static const FXchar fileExt[];
	static const FXchar mimeType[];

	SVGIcon(FXApp* app, const void* pix=NULL, FXColor clr=0, FXuint opts=0, FXint w=1, FXint h=1);

	virtual bool loadPixels(FXStream& store);
	virtual bool savePixels(FXStream& store) const;

	virtual ~SVGIcon();
};
