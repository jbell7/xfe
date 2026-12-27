
#include <fx.h>
#include <fxkeys.h>
#include "fxdefs.h"
#include "startupnotification.h"
#include "icons.h"
#include "xfeutils.h"
#include "xfedefs.h"
#include "i18n.h"
#include "foxhacks.cpp"
#include "moderncontrols.cpp"

// boilerplate

FXStringDict* mtdevices = NULL;
FXStringDict* updevices = NULL;

FXString homedir;
FXString xdgdatahome;
FXString xdgconfighome;

FXfloat scalefloat = 1;
FXString execpath;

// application class

class Zoo : public FXMainWindow
{
	FXDECLARE(Zoo)
protected:
	Zoo() { }
	
public:
	enum {
		ID_SLIDER = FXMainWindow::ID_LAST,
		ID_SPINNER,
		ID_REPOPAGE,
		ID_COLOR,
		ID_FONT,
		ID_OPEN,
		ID_SEARCH,
		ID_CLOCK,
		ID_LAST,
	};
	
	FXint x = 1;
	
	FXMenuBar* menubar;
	FXMenuPane* filemenu, * helpmenu;
	
	FXDataTarget* dt;
	FXLabel* l;
	FXTextField* tf;
	FXSpinner* spinner;
	FXSlider* s;
	FXProgressBar* p;
	FXTabBar* tb;
	FXVerticalFrame* vframe;
	FXTreeList* tl;
	FX7Segment* clock;
	
	long onCmdSlider(FXObject*, FXSelector, void*)
	{
		p->setProgress(s->getValue());
		l->setText(FXStringFormat("%i%%", s->getValue()));
		return 1;
	}
	
	long onCmdSpinner(FXObject*, FXSelector, void*)
	{
		p->setProgress(spinner->getValue());
		s->setValue(spinner->getValue());
		l->setText(FXStringFormat("%i%%", s->getValue()));
		return 1;
	}
	
	long onCmdRepoPage(FXObject*, FXSelector, void*)
	{
		runcmd("xdg-open https://github.com/jbell7/xfe", ".", ".");
		return 1;
	}
	
	long onCmdColorDialog(FXObject*, FXSelector, void*)
	{
		FXColorDialog cs(this, _("Select Color"));
		cs.execute();
		return 1;
	}

	long onCmdSelectFont(FXObject*, FXSelector, void*)
	{
		FXFontDialog fd(this, _("Select Font"));
		fd.execute();
		return 1;
	}
	
	long onCmdFileDialog(FXObject*, FXSelector, void*)
	{
		FXFileDialog fd(this, _("Open File"));
		fd.execute();
		return 1;
	}

	long onCmdSearchDialog(FXObject*, FXSelector, void*)
	{
		FXSearchDialog sd(this, _("Search"));
		sd.execute();
		return 1;
	}
	
	long onTimeoutClock(FXObject*, FXSelector, void*){
		clock->setText(FXSystem::time("%R", FXSystem::now()));
		getApp()->addTimeout(this, ID_CLOCK);
		return 1;
	}

	virtual void create()
	{
		FXMainWindow::create();
		show();
	}
	
	Zoo(FXApp *a):FXMainWindow(a, "Zoo", NULL, NULL, DECOR_ALL, 0, 0, 800, 600)
	{
		menubar = new FXMenuBar(this, LAYOUT_TOP | LAYOUT_LEFT | LAYOUT_FILL_X);
		
		// File menu
		filemenu = new FXMenuPane(this);
		new FXMenuCommand(filemenu, _("Open"), minifileopenicon, this, ID_OPEN);
		new FXMenuCommand(filemenu, _("&Select Font"), NULL, this, ID_FONT);
		new FXMenuCommand(filemenu, _("&Search"), NULL, this, ID_SEARCH);
		new FXMenuCommand(filemenu, _("&Quit"), miniclosefileicon, this, ID_CLOSE);
		new FXMenuTitle(menubar, _("&File"), NULL, filemenu);
		
		// Help menu
		helpmenu = new FXMenuPane(this);
		new FXMenuCommand(helpmenu, _("&GitHub page"), NULL, this, ID_REPOPAGE);
		new FXMenuTitle(menubar, _("&Help"), NULL, helpmenu);
		
		// tabs
		tb = new FXTabBar(this, NULL, NULL, TAB_TOP_NORMAL);
		new FXTabItem(tb, "Page 1");
		new FXTabItem(tb, "Page 2");
		new FXTabItem(tb, "Page 3");

		vframe = new FXVerticalFrame(this, FRAME_GROOVE | LAYOUT_FILL_X);

		// common widgets
		l = new FXLabel(vframe, "Hello world", NULL, JUSTIFY_LEFT | LAYOUT_FILL_X);
		
		new FXCheckButton(vframe, "Check Button");
		
		dt = new FXDataTarget(x);
		new FXRadioButton(vframe, "Radio 1", dt, FXDataTarget::ID_OPTION+1);
		new FXRadioButton(vframe, "Radio 2", dt, FXDataTarget::ID_OPTION+2);
		new FXRadioButton(vframe, "Radio 3", dt, FXDataTarget::ID_OPTION+3);
		
		new FXTextField(vframe, 20);
		new FXSpinner(vframe, 20, this, ID_SPINNER);
		
		s = new FXSlider(vframe, this, ID_SLIDER, LAYOUT_FILL_X | LAYOUT_FIX_HEIGHT, 0, 0, 0, 20);
		s->setRange(0, 100);
		
		p = new FXProgressBar(vframe, NULL, 0, LAYOUT_FILL_X | LAYOUT_FIX_HEIGHT, 0, 0, 0, 20);
		p->setProgress(50);
		
		new FXButton(vframe, "Select Color", NULL, this, ID_COLOR);

		clock = new FX7Segment(vframe, FXSystem::time("%R", FXSystem::now()));
		getApp()->addTimeout(this, ID_CLOCK);

		new FXDial(vframe);
		new FXKnob(vframe);
	}
};

FXDEFMAP(Zoo) ZooMap[] = {
	FXMAPFUNC(SEL_CHANGED, Zoo::ID_SLIDER, Zoo::onCmdSlider),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_SLIDER, Zoo::onCmdSlider),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_SPINNER, Zoo::onCmdSpinner),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_REPOPAGE, Zoo::onCmdRepoPage),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_OPEN, Zoo::onCmdFileDialog),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_FONT, Zoo::onCmdSelectFont),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_COLOR, Zoo::onCmdColorDialog),
	FXMAPFUNC(SEL_COMMAND, Zoo::ID_SEARCH, Zoo::onCmdSearchDialog),
	FXMAPFUNC(SEL_TIMEOUT, Zoo::ID_CLOCK, Zoo::onTimeoutClock)
};
FXIMPLEMENT(Zoo, FXMainWindow, ZooMap, ARRAYNUMBER(ZooMap))

int main(int argc, char *argv[])
{
	homedir = FXSystem::getHomeDirectory();
	if (homedir == "")
	{
	    homedir = ROOTDIR;
	}
	xdgdatahome = getenv("XDG_DATA_HOME");
	if (xdgdatahome == "")
	{
	    xdgdatahome = homedir + PATHSEPSTRING DATAPATH;
	}
	xdgconfighome = getenv("XDG_CONFIG_HOME");
	if (xdgconfighome == "")
	{
	    xdgconfighome = homedir + PATHSEPSTRING CONFIGPATH;
	}

	FXApp application("zoo", FXString::null);
	application.init(argc, argv);
	
	new Zoo(&application);

	// Read Xfe settings
	FXRegistry* reg_xfe = new FXRegistry(XFEAPPNAME, XFEVDRNAME);
	reg_xfe->read();

    // Compute integer and fractional scaling factors depending on the monitor resolution
    FXint res = reg_xfe->readUnsignedEntry("SETTINGS", "screenres", xf_getscreendpi(&application));
    scalefloat = res / 100.0;

	delete reg_xfe;

	FXuint iconpathstatus;
	execpath = xf_execpath(argv[0]);
	loadAppIcons(&application, &iconpathstatus);

	application.create();
	return application.run();
}
