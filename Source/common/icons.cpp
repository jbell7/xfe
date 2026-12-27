// Global icons for all applications

#include <fx.h>
#include <FXPNGIcon.h>

#include "i18n.h"
#include "xfedefs.h"
#include "xfeutils.h"
#include "icons.h"
#include "MessageBox.h"

// Application exec path
extern FXString execpath;

// Icons (global variables)

FXIcon* bigattribicon;
FXIcon* bigblockdevicon;
FXIcon* bigbrokenlinkicon;
FXIcon* bigcdromicon;
FXIcon* bigchardevicon;
FXIcon* bigcompareicon;
FXIcon* bigdocicon;
FXIcon* bigexecicon;
FXIcon* bigfileopenicon;
FXIcon* bigfiltericon;
FXIcon* bigfloppyicon;
FXIcon* bigfoldericon;
FXIcon* bigfolderopenicon;
FXIcon* bigfolderlinkicon;
FXIcon* bigfolderupicon;
FXIcon* bigfoldernewicon;
FXIcon* bigfolderlockedicon;
FXIcon* bigfolderremoteicon;
FXIcon* bigharddriveicon;
FXIcon* bignewfileicon;
FXIcon* bignewlinkicon;
FXIcon* bignetdriveicon;
FXIcon* bignetdriveumticon;
FXIcon* bigpipeicon;
FXIcon* bigsocketicon;
FXIcon* bigzipdiskicon;
FXIcon* bigrenameicon;
FXIcon* bigbookmarkicon;
FXIcon* bigaddbookicon;
FXIcon* bigeditbookicon;
FXIcon* bigremovebookicon;
FXIcon* bigcopyicon;
FXIcon* bigdeletepermicon;
FXIcon* bigdeleteicon;
FXIcon* bigerroricon;
FXIcon* biggotoicon;
FXIcon* biglinktoicon;
FXIcon* biglinkicon;
FXIcon* biginfoicon;
FXIcon* bigmoveicon;
FXIcon* bigprinticon;
FXIcon* bigquestionicon;
FXIcon* bigtrashfullicon;
FXIcon* bigwarningicon;
FXIcon* bigrestoreicon;
FXIcon* bigarchaddicon;
FXIcon* bigarchexticon;
FXIcon* bigkeybindingsicon;
FXIcon* bigsearchicon;
FXIcon* bigreplaceicon;
FXIcon* bigrunicon;
FXIcon* biglinkbadgeicon;
FXIcon* bigsavefileicon;
FXIcon* bigsaveasicon;
FXIcon* bigservericon;

FXIcon* miniarchaddicon;
FXIcon* miniarchexticon;
FXIcon* miniattribicon;
FXIcon* minibigiconsicon;
FXIcon* minicdromicon;
FXIcon* minicharticon;
FXIcon* miniclosefileicon;
FXIcon* minicolltreeicon;
FXIcon* minicopyicon;
FXIcon* minicuticon;
FXIcon* miniunselicon;
FXIcon* minidetailsicon;
FXIcon* minidirupicon;
FXIcon* miniediticon;
FXIcon* miniexptreeicon;
FXIcon* minideletepermicon;
FXIcon* minideleteicon;
FXIcon* minifileopenicon;
FXIcon* miniviewicon;
FXIcon* minifiltericon;
FXIcon* minicompareicon;
FXIcon* minifindagainicon;
FXIcon* minifliplricon;
FXIcon* miniflipudicon;
FXIcon* minifloppyicon;
FXIcon* minifontsicon;
FXIcon* minigotodiricon;
FXIcon* minigotoicon;
FXIcon* miniharddriveicon;
FXIcon* minihelpicon;
FXIcon* minihidehiddenicon;
FXIcon* minihidenumbersicon;
FXIcon* minihidethumbicon;
FXIcon* minihomeicon;
FXIcon* minidesktopicon;
FXIcon* miniinvselicon;
FXIcon* minilowercaseicon;
FXIcon* minimounticon;
FXIcon* miniappicon;
FXIcon* miniblockdevicon;
FXIcon* minibrokenlinkicon;
FXIcon* minichardevicon;
FXIcon* minidocicon;
FXIcon* miniexecicon;
FXIcon* minifoldericon;
FXIcon* minifolderopenicon;
FXIcon* minifolderlockedicon;
FXIcon* minifolderlinkicon;
FXIcon* minifolderupicon;
FXIcon* minifolderremoteicon;
FXIcon* minifolderdownloadicon;
FXIcon* minifoldernewicon;
FXIcon* minifolderhomeicon;
FXIcon* minifolderdocumentsicon;
FXIcon* minifolderimagesicon;
FXIcon* minifoldermusicicon;
FXIcon* minifoldervideosicon;
FXIcon* minilinktoicon;
FXIcon* minilinkicon;
FXIcon* minipipeicon;
FXIcon* minishellicon;
FXIcon* minisocketicon;
FXIcon* minimoveicon;
FXIcon* mininewfileicon;
FXIcon* mininetdriveicon;
FXIcon* mininetdriveumticon;
FXIcon* minionepanelicon;
FXIcon* minipackageicon;
FXIcon* minipasteicon;
FXIcon* miniprefsicon;
FXIcon* miniprinticon;
FXIcon* miniquiticon;
FXIcon* miniredoicon;
FXIcon* minireloadicon;
FXIcon* minirenameicon;
FXIcon* minireplaceicon;
FXIcon* minireverticon;
FXIcon* minireverseicon;
FXIcon* minirotatelefticon;
FXIcon* minirotaterighticon;
FXIcon* minirunicon;
FXIcon* minisaveasicon;
FXIcon* minisavefileicon;
FXIcon* minisearchnexticon;
FXIcon* minisearchicon;
FXIcon* minisearchprevicon;
FXIcon* miniselallicon;
FXIcon* minibookmarkicon;
FXIcon* miniaddbookicon;
FXIcon* minieditbookicon;
FXIcon* miniremovebookicon;
FXIcon* minishowhiddenicon;
FXIcon* minishownumbersicon;
FXIcon* minishowthumbicon;
FXIcon* minismalliconsicon;
FXIcon* minitrashfullicon;
FXIcon* minitreeonepanelicon;
FXIcon* minitreetwopanelsicon;
FXIcon* minitwopanelsicon;
FXIcon* miniundoicon;
FXIcon* miniunmounticon;
FXIcon* miniuppercaseicon;
FXIcon* miniworkicon;
FXIcon* miniwrapofficon;
FXIcon* miniwraponicon;
FXIcon* minizipdiskicon;
FXIcon* minizoom100icon;
FXIcon* minizoominicon;
FXIcon* minizoomouticon;
FXIcon* minizoomwinicon;
FXIcon* minitotrashicon;
FXIcon* minidirbackicon;
FXIcon* minidirforwardicon;
FXIcon* minixferooticon;
FXIcon* minixfeicon;
FXIcon* minifiledialogicon;
FXIcon* miniswitchpanelsicon;
FXIcon* minisyncpanelsicon;
FXIcon* mininewlinkicon;
FXIcon* minigreenbuttonicon;
FXIcon* minigraybuttonicon;
FXIcon* minikeybindingsicon;
FXIcon* minirestoreicon;
FXIcon* minihorzpanelsicon;
FXIcon* minivertpanelsicon;
FXIcon* minitreeicon;
FXIcon* miniplacesicon;
FXIcon* miniupicon;
FXIcon* minidownicon;
FXIcon* miniremovabledeviceicon;
FXIcon* miniclosefiltericon;
FXIcon* minilinkbadgeicon;
FXIcon* minicloseicon;
FXIcon* miniaddicon;
FXIcon* mininewtabicon;
FXIcon* miniremovetabicon;
FXIcon* miniservericon;

FXIcon* xfeicon;
FXIcon* xfaicon;
FXIcon* xfiicon;
FXIcon* xfpicon;
FXIcon* xfwicon;

FXIcon* cmymodeicon;
FXIcon* dialmodeicon;
FXIcon* eyedropicon;
FXIcon* hsvmodeicon;
FXIcon* listmodeicon;
FXIcon* rgbmodeicon;

FXIcon* docktopicon;
FXIcon* docklefticon;
FXIcon* dockrighticon;
FXIcon* dockbottomicon;
FXIcon* dockflipicon;
FXIcon* dockfreeicon;

FXIcon* shutterbug;
FXIcon* tinyshutterbug;
FXIcon* line_0;
FXIcon* line_1;
FXIcon* line_2;
FXIcon* line_3;
FXIcon* line_4;
FXIcon* line_5;
FXIcon* line_6;
FXIcon* line_7;
FXIcon* line_8;

FXIcon* bigcalc;
FXIcon* tinycalc;
FXIcon* constmem;
FXIcon* colors;
FXIcon* information;
FXIcon* question;


// Load all application icons as global variables
FXbool loadAppIcons(FXApp* app, FXuint* iconpathstatus)
{
    *iconpathstatus = ICONPATH_FOUND;
    FXbool success = true;

    // Fractional scaling factor
    FXint res = app->reg().readUnsignedEntry("SETTINGS", "screenres", xf_getscreendpi(app));
    float scalefloat = FXMAX(1.0, res / 100.0);

    // Default icon path
    FXString defaulticonpath = xf_realpath(FXPath::directory(execpath) + "/../Data/xfe/icons/default-theme");

    // Select icon path
    FXString iconpath = xf_realpath(app->reg().readStringEntry("SETTINGS", "iconpath", defaulticonpath.text()));
    if (iconpath[0] == '~')
    {
        iconpath = FXSystem::getHomeDirectory() + iconpath.after('~');
    }

    // Icon path does not exist
    if (!xf_existfile(iconpath))
    {
        *iconpathstatus = ICONPATH_NOT_FOUND;
    
        // Default icon path does not exist
        if (!xf_existfile(defaulticonpath))
        {
            *iconpathstatus = DEFAULTICONPATH_NOT_FOUND;
        }

        // Set icon path to default
        else
        {
            iconpath = defaulticonpath;
            app->reg().writeStringEntry("SETTINGS", "iconpath", iconpath.text());
        }
    }

    // Colors for blending
    FXColor baseColor = app->getBaseColor();
    FXColor backColor = app->getBackColor();

    // Load icons and set the success flag
    FXbool firstpass = true;

load:

    // Big icons with base color background
    success = ((bigattribicon = xf_loadiconfile(app, iconpath, "bigattrib.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigcompareicon = xf_loadiconfile(app, iconpath, "bigcompare.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigfiltericon = xf_loadiconfile(app, iconpath, "bigfilter.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigfoldernewicon = xf_loadiconfile(app, iconpath, "bigfoldernew.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigfolderlinkicon = xf_loadiconfile(app, iconpath, "bigfolderlink.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bignewfileicon = xf_loadiconfile(app, iconpath, "bignewfile.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bignewlinkicon = xf_loadiconfile(app, iconpath, "bignewlink.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigcopyicon = xf_loadiconfile(app, iconpath, "bigcopy.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigdeletepermicon = xf_loadiconfile(app, iconpath, "bigdeleteperm.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigdeleteicon = xf_loadiconfile(app, iconpath, "bigdelete.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigerroricon = xf_loadiconfile(app, iconpath, "bigerror.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigfileopenicon = xf_loadiconfile(app, iconpath, "bigfileopen.png", scalefloat, baseColor)) != NULL) & success;
    success = ((biggotoicon = xf_loadiconfile(app, iconpath, "biggoto.png", scalefloat, baseColor)) != NULL) & success;
    success = ((biglinktoicon = xf_loadiconfile(app, iconpath, "biglinkto.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigmoveicon = xf_loadiconfile(app, iconpath, "bigmove.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigquestionicon = xf_loadiconfile(app, iconpath, "bigquestion.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigprinticon = xf_loadiconfile(app, iconpath, "bigprint.png", scalefloat, baseColor)) != NULL) & success;
    success = ((biginfoicon = xf_loadiconfile(app, iconpath, "biginfo.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigrenameicon = xf_loadiconfile(app, iconpath, "bigrename.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigbookmarkicon = xf_loadiconfile(app, iconpath, "bigbookmark.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigaddbookicon = xf_loadiconfile(app, iconpath, "bigaddbook.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigeditbookicon = xf_loadiconfile(app, iconpath, "bigeditbook.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigremovebookicon = xf_loadiconfile(app, iconpath, "bigremovebook.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigwarningicon = xf_loadiconfile(app, iconpath, "bigwarning.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigtrashfullicon = xf_loadiconfile(app, iconpath, "bigtrashfull.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigrestoreicon = xf_loadiconfile(app, iconpath, "bigrestore.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigarchaddicon = xf_loadiconfile(app, iconpath, "bigarchadd.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigarchexticon = xf_loadiconfile(app, iconpath, "bigarchext.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigkeybindingsicon = xf_loadiconfile(app, iconpath, "bigkeybindings.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigsearchicon = xf_loadiconfile(app, iconpath, "bigsearch.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigreplaceicon = xf_loadiconfile(app, iconpath, "bigreplace.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigrunicon = xf_loadiconfile(app, iconpath, "bigrun.png", scalefloat, baseColor)) != NULL) & success;
    success = ((biglinkbadgeicon = xf_loadiconfile(app, iconpath, "biglinkbadge.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigsavefileicon = xf_loadiconfile(app, iconpath, "bigsavefile.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigsaveasicon = xf_loadiconfile(app, iconpath, "bigsaveas.png", scalefloat, baseColor)) != NULL) & success;
    success = ((bigservericon = xf_loadiconfile(app, iconpath, "bigserver.png", scalefloat, baseColor)) != NULL) & success;

    // Big icons with back color background
    success = ((bigblockdevicon = xf_loadiconfile(app, iconpath, "bigblockdev.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigbrokenlinkicon = xf_loadiconfile(app, iconpath, "bigbrokenlink.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigcdromicon = xf_loadiconfile(app, iconpath, "bigcdrom.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigchardevicon = xf_loadiconfile(app, iconpath, "bigchardev.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigdocicon = xf_loadiconfile(app, iconpath, "bigdoc.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigexecicon = xf_loadiconfile(app, iconpath, "bigexec.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigfloppyicon = xf_loadiconfile(app, iconpath, "bigfloppy.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigfolderlockedicon = xf_loadiconfile(app, iconpath, "bigfolderlocked.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigfoldericon = xf_loadiconfile(app, iconpath, "bigfolder.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigfolderopenicon = xf_loadiconfile(app, iconpath, "bigfolderopen.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigfolderupicon = xf_loadiconfile(app, iconpath, "bigfolderup.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigfolderremoteicon = xf_loadiconfile(app, iconpath, "bigfolderremote.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigharddriveicon = xf_loadiconfile(app, iconpath, "bigharddrive.png", scalefloat, backColor)) != NULL) & success;
    success = ((bignetdriveicon = xf_loadiconfile(app, iconpath, "bignetdrive.png", scalefloat, backColor)) != NULL) & success;
    success = ((bignetdriveumticon = xf_loadiconfile(app, iconpath, "bignetdriveumt.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigpipeicon = xf_loadiconfile(app, iconpath, "bigpipe.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigsocketicon = xf_loadiconfile(app, iconpath, "bigsocket.png", scalefloat, backColor)) != NULL) & success;
    success = ((bigzipdiskicon = xf_loadiconfile(app, iconpath, "bigzipdisk.png", scalefloat, backColor)) != NULL) & success;
    success = ((biglinkicon = xf_loadiconfile(app, iconpath, "biglink.png", scalefloat, backColor)) != NULL) & success;

    // Mini icons with base color background
    success = ((miniarchaddicon = xf_loadiconfile(app, iconpath, "miniarchadd.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniarchexticon = xf_loadiconfile(app, iconpath, "miniarchext.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniattribicon = xf_loadiconfile(app, iconpath, "miniattrib.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minibigiconsicon = xf_loadiconfile(app, iconpath, "minibigicons.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minicharticon = xf_loadiconfile(app, iconpath, "minichart.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniclosefileicon = xf_loadiconfile(app, iconpath, "miniclosefile.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniaddbookicon = xf_loadiconfile(app, iconpath, "miniaddbook.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minieditbookicon = xf_loadiconfile(app, iconpath, "minieditbook.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniremovebookicon = xf_loadiconfile(app, iconpath, "miniremovebook.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minicolltreeicon = xf_loadiconfile(app, iconpath, "minicolltree.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minicopyicon = xf_loadiconfile(app, iconpath, "minicopy.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minicuticon = xf_loadiconfile(app, iconpath, "minicut.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniunselicon = xf_loadiconfile(app, iconpath, "miniunsel.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minidetailsicon = xf_loadiconfile(app, iconpath, "minidetails.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minidirupicon = xf_loadiconfile(app, iconpath, "minidirup.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniediticon = xf_loadiconfile(app, iconpath, "miniedit.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniexptreeicon = xf_loadiconfile(app, iconpath, "miniexptree.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minicompareicon = xf_loadiconfile(app, iconpath, "minicompare.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minideletepermicon = xf_loadiconfile(app, iconpath, "minideleteperm.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minideleteicon = xf_loadiconfile(app, iconpath, "minidelete.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifileopenicon = xf_loadiconfile(app, iconpath, "minifileopen.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniviewicon = xf_loadiconfile(app, iconpath, "miniview.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifiltericon = xf_loadiconfile(app, iconpath, "minifilter.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifindagainicon = xf_loadiconfile(app, iconpath, "minifindagain.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifliplricon = xf_loadiconfile(app, iconpath, "minifliplr.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniflipudicon = xf_loadiconfile(app, iconpath, "miniflipud.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifontsicon = xf_loadiconfile(app, iconpath, "minifonts.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minigotodiricon = xf_loadiconfile(app, iconpath, "minigotodir.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minigotoicon = xf_loadiconfile(app, iconpath, "minigoto.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minihelpicon = xf_loadiconfile(app, iconpath, "minihelp.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minihidehiddenicon = xf_loadiconfile(app, iconpath, "minihidehidden.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minihidenumbersicon = xf_loadiconfile(app, iconpath, "minihidenumbers.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minihidethumbicon = xf_loadiconfile(app, iconpath, "minihidethumb.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minihomeicon = xf_loadiconfile(app, iconpath, "minihome.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniinvselicon = xf_loadiconfile(app, iconpath, "miniinvsel.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minilowercaseicon = xf_loadiconfile(app, iconpath, "minilowercase.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minimounticon = xf_loadiconfile(app, iconpath, "minimount.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifoldernewicon = xf_loadiconfile(app, iconpath, "minifoldernew.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minilinktoicon = xf_loadiconfile(app, iconpath, "minilinkto.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minishellicon = xf_loadiconfile(app, iconpath, "minishell.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minimoveicon = xf_loadiconfile(app, iconpath, "minimove.png", scalefloat, baseColor)) != NULL) & success;
    success = ((mininewfileicon = xf_loadiconfile(app, iconpath, "mininewfile.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minionepanelicon = xf_loadiconfile(app, iconpath, "minionepanel.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minipackageicon = xf_loadiconfile(app, iconpath, "minipackage.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minipasteicon = xf_loadiconfile(app, iconpath, "minipaste.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniprefsicon = xf_loadiconfile(app, iconpath, "miniprefs.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniprinticon = xf_loadiconfile(app, iconpath, "miniprint.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniquiticon = xf_loadiconfile(app, iconpath, "miniquit.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniredoicon = xf_loadiconfile(app, iconpath, "miniredo.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minireloadicon = xf_loadiconfile(app, iconpath, "minireload.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minirenameicon = xf_loadiconfile(app, iconpath, "minirename.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minireplaceicon = xf_loadiconfile(app, iconpath, "minireplace.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minireverticon = xf_loadiconfile(app, iconpath, "minirevert.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minireverseicon = xf_loadiconfile(app, iconpath, "minireverse.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minirotatelefticon = xf_loadiconfile(app, iconpath, "minirotateleft.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minirotaterighticon = xf_loadiconfile(app, iconpath, "minirotateright.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minirunicon = xf_loadiconfile(app, iconpath, "minirun.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minisaveasicon = xf_loadiconfile(app, iconpath, "minisaveas.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minisavefileicon = xf_loadiconfile(app, iconpath, "minisavefile.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minisearchnexticon = xf_loadiconfile(app, iconpath, "minisearchnext.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minisearchicon = xf_loadiconfile(app, iconpath, "minisearch.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minisearchprevicon = xf_loadiconfile(app, iconpath, "minisearchprev.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniselallicon = xf_loadiconfile(app, iconpath, "miniselall.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minishowhiddenicon = xf_loadiconfile(app, iconpath, "minishowhidden.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minishownumbersicon = xf_loadiconfile(app, iconpath, "minishownumbers.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minishowthumbicon = xf_loadiconfile(app, iconpath, "minishowthumb.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minismalliconsicon = xf_loadiconfile(app, iconpath, "minismallicons.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minitrashfullicon = xf_loadiconfile(app, iconpath, "minitrashfull.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minitreeonepanelicon = xf_loadiconfile(app, iconpath, "minitreeonepanel.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minitreetwopanelsicon = xf_loadiconfile(app, iconpath, "minitreetwopanels.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minitwopanelsicon = xf_loadiconfile(app, iconpath, "minitwopanels.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniundoicon = xf_loadiconfile(app, iconpath, "miniundo.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniunmounticon = xf_loadiconfile(app, iconpath, "miniunmount.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniuppercaseicon = xf_loadiconfile(app, iconpath, "miniuppercase.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniworkicon = xf_loadiconfile(app, iconpath, "miniwork.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniwrapofficon = xf_loadiconfile(app, iconpath, "miniwrapoff.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniwraponicon = xf_loadiconfile(app, iconpath, "miniwrapon.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minizoom100icon = xf_loadiconfile(app, iconpath, "minizoom100.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minizoominicon = xf_loadiconfile(app, iconpath, "minizoomin.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minizoomouticon = xf_loadiconfile(app, iconpath, "minizoomout.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minizoomwinicon = xf_loadiconfile(app, iconpath, "minizoomwin.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minitotrashicon = xf_loadiconfile(app, iconpath, "minitotrash.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minidirbackicon = xf_loadiconfile(app, iconpath, "minidirback.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minidirforwardicon = xf_loadiconfile(app, iconpath, "minidirforward.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minixferooticon = xf_loadiconfile(app, iconpath, "minixferoot.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minixfeicon = xf_loadiconfile(app, iconpath, "minixfe.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minifiledialogicon = xf_loadiconfile(app, iconpath, "minifiledialog.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniswitchpanelsicon = xf_loadiconfile(app, iconpath, "miniswitchpanels.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minisyncpanelsicon = xf_loadiconfile(app, iconpath, "minisyncpanels.png", scalefloat, baseColor)) != NULL) & success;
    success = ((mininewlinkicon = xf_loadiconfile(app, iconpath, "mininewlink.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minigreenbuttonicon = xf_loadiconfile(app, iconpath, "minigreenbutton.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minigraybuttonicon = xf_loadiconfile(app, iconpath, "minigraybutton.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minikeybindingsicon = xf_loadiconfile(app, iconpath, "minikeybindings.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minirestoreicon = xf_loadiconfile(app, iconpath, "minirestore.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minihorzpanelsicon = xf_loadiconfile(app, iconpath, "minihorzpanels.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minivertpanelsicon = xf_loadiconfile(app, iconpath, "minivertpanels.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minitreeicon = xf_loadiconfile(app, iconpath, "minitree.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniplacesicon = xf_loadiconfile(app, iconpath, "miniplaces.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniupicon = xf_loadiconfile(app, iconpath, "miniup.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minidownicon = xf_loadiconfile(app, iconpath, "minidown.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniremovabledeviceicon = xf_loadiconfile(app, iconpath, "miniremovabledevice.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniclosefiltericon = xf_loadiconfile(app, iconpath, "miniclosefilter.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minilinkbadgeicon = xf_loadiconfile(app, iconpath, "minilinkbadge.png", scalefloat, baseColor)) != NULL) & success;
    success = ((minicloseicon = xf_loadiconfile(app, iconpath, "miniclose.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniaddicon = xf_loadiconfile(app, iconpath, "miniadd.png", scalefloat, baseColor)) != NULL) & success;
    success = ((mininewtabicon = xf_loadiconfile(app, iconpath, "mininewtab.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniremovetabicon = xf_loadiconfile(app, iconpath, "miniremovetab.png", scalefloat, baseColor)) != NULL) & success;
    success = ((miniservericon = xf_loadiconfile(app, iconpath, "miniserver.png", scalefloat, baseColor)) != NULL) & success;

    // Mini icons with back color background
    success = ((minicdromicon = xf_loadiconfile(app, iconpath, "minicdrom.png", scalefloat, backColor)) != NULL) & success;
    success = ((minibookmarkicon = xf_loadiconfile(app, iconpath, "minibookmark.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifloppyicon = xf_loadiconfile(app, iconpath, "minifloppy.png", scalefloat, backColor)) != NULL) & success;
    success = ((miniharddriveicon = xf_loadiconfile(app, iconpath, "miniharddrive.png", scalefloat, backColor)) != NULL) & success;
    success = ((minidesktopicon = xf_loadiconfile(app, iconpath, "minidesktop.png", scalefloat, backColor)) != NULL) & success;
    success = ((miniblockdevicon = xf_loadiconfile(app, iconpath, "miniblockdev.png", scalefloat, backColor)) != NULL) & success;
    success = ((minibrokenlinkicon = xf_loadiconfile(app, iconpath, "minibrokenlink.png", scalefloat, backColor)) != NULL) & success;
    success = ((minichardevicon = xf_loadiconfile(app, iconpath, "minichardev.png", scalefloat, backColor)) != NULL) & success;
    success = ((minidocicon = xf_loadiconfile(app, iconpath, "minidoc.png", scalefloat, backColor)) != NULL) & success;
    success = ((miniexecicon = xf_loadiconfile(app, iconpath, "miniexec.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderlockedicon = xf_loadiconfile(app, iconpath, "minifolderlocked.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderopenicon = xf_loadiconfile(app, iconpath, "minifolderopen.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifoldericon = xf_loadiconfile(app, iconpath, "minifolder.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderlinkicon = xf_loadiconfile(app, iconpath, "minifolderlink.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderupicon = xf_loadiconfile(app, iconpath, "minifolderup.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderremoteicon = xf_loadiconfile(app, iconpath, "minifolderremote.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderhomeicon = xf_loadiconfile(app, iconpath, "minifolderhome.png", scalefloat, backColor)) != NULL) & success;
    success = ((miniappicon = xf_loadiconfile(app, iconpath, "miniapp.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderdownloadicon = xf_loadiconfile(app, iconpath, "minifolderdownload.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderdocumentsicon = xf_loadiconfile(app, iconpath, "minifolderdocuments.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifoldermusicicon = xf_loadiconfile(app, iconpath, "minifoldermusic.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifolderimagesicon = xf_loadiconfile(app, iconpath, "minifolderimages.png", scalefloat, backColor)) != NULL) & success;
    success = ((minifoldervideosicon = xf_loadiconfile(app, iconpath, "minifoldervideos.png", scalefloat, backColor)) != NULL) & success;
    success = ((minilinkicon = xf_loadiconfile(app, iconpath, "minilink.png", scalefloat, backColor)) != NULL) & success;
    success = ((minipipeicon = xf_loadiconfile(app, iconpath, "minipipe.png", scalefloat, backColor)) != NULL) & success;
    success = ((minisocketicon = xf_loadiconfile(app, iconpath, "minisocket.png", scalefloat, backColor)) != NULL) & success;
    success = ((mininetdriveicon = xf_loadiconfile(app, iconpath, "mininetdrive.png", scalefloat, backColor)) != NULL) & success;
    success = ((mininetdriveumticon = xf_loadiconfile(app, iconpath, "mininetdriveumt.png", scalefloat, backColor)) != NULL) & success;
    success = ((minizipdiskicon = xf_loadiconfile(app, iconpath, "minizipdisk.png", scalefloat, backColor)) != NULL) & success;

    // Mini icons with base color background
    success = ((xfeicon = xf_loadiconfile(app, iconpath, "xfe.png", scalefloat, baseColor)) != NULL) & success;
    success = ((xfaicon = xf_loadiconfile(app, iconpath, "xfa.png", scalefloat, baseColor)) != NULL) & success;
    success = ((xfiicon = xf_loadiconfile(app, iconpath, "xfi.png", scalefloat, baseColor)) != NULL) & success;
    success = ((xfpicon = xf_loadiconfile(app, iconpath, "xfp.png", scalefloat, baseColor)) != NULL) & success;
    success = ((xfwicon = xf_loadiconfile(app, iconpath, "xfw.png", scalefloat, baseColor)) != NULL) & success;

    // Mini icons with base color background
    success = ((cmymodeicon = xf_loadiconfile(app, iconpath, "cmymode.png", scalefloat, baseColor)) != NULL) & success;
    success = ((dialmodeicon = xf_loadiconfile(app, iconpath, "dialmode.png", scalefloat, baseColor)) != NULL) & success;
    success = ((eyedropicon = xf_loadiconfile(app, iconpath, "eyedrop.png", scalefloat, baseColor)) != NULL) & success;
    success = ((hsvmodeicon = xf_loadiconfile(app, iconpath, "hsvmode.png", scalefloat, baseColor)) != NULL) & success;
    success = ((listmodeicon = xf_loadiconfile(app, iconpath, "listmode.png", scalefloat, baseColor)) != NULL) & success;
    success = ((rgbmodeicon = xf_loadiconfile(app, iconpath, "rgbmode.png", scalefloat, baseColor)) != NULL) & success;

    success = ((docktopicon = xf_loadiconfile(app, iconpath, "docktop.png", scalefloat, baseColor)) != NULL) & success;
    success = ((dockbottomicon = xf_loadiconfile(app, iconpath, "dockbottom.png", scalefloat, baseColor)) != NULL) & success;
    success = ((docklefticon = xf_loadiconfile(app, iconpath, "dockleft.png", scalefloat, baseColor)) != NULL) & success;
    success = ((dockrighticon = xf_loadiconfile(app, iconpath, "dockright.png", scalefloat, baseColor)) != NULL) & success;
    success = ((dockflipicon = xf_loadiconfile(app, iconpath, "dockflip.png", scalefloat, baseColor)) != NULL) & success;
    success = ((dockfreeicon = xf_loadiconfile(app, iconpath, "dockfree.png", scalefloat, baseColor)) != NULL) & success;
    
    // ShutterBug icons
    success = ((shutterbug = xf_loadiconfile(app, iconpath, "shutterbug.png", scalefloat, baseColor)) != NULL) & success;
    success = ((tinyshutterbug = xf_loadiconfile(app, iconpath, "tinyshutterbug.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_0 = xf_loadiconfile(app, iconpath, "line_0.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_1 = xf_loadiconfile(app, iconpath, "line_1.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_2 = xf_loadiconfile(app, iconpath, "line_2.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_3 = xf_loadiconfile(app, iconpath, "line_3.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_4 = xf_loadiconfile(app, iconpath, "line_4.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_5 = xf_loadiconfile(app, iconpath, "line_5.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_6 = xf_loadiconfile(app, iconpath, "line_6.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_7 = xf_loadiconfile(app, iconpath, "line_7.png", scalefloat, baseColor)) != NULL) & success;
    success = ((line_8 = xf_loadiconfile(app, iconpath, "line_8.png", scalefloat, baseColor)) != NULL) & success;
    
    // Calculator icons
    success = ((bigcalc = xf_loadiconfile(app, iconpath, "bigcalc.png", scalefloat, baseColor)) != NULL) & success;
    success = ((tinycalc = xf_loadiconfile(app, iconpath, "tinycalc.png", scalefloat, baseColor)) != NULL) & success;
    success = ((constmem = xf_loadiconfile(app, iconpath, "constmem.png", scalefloat, baseColor)) != NULL) & success;
    success = ((colors = xf_loadiconfile(app, iconpath, "colors.png", scalefloat, baseColor)) != NULL) & success;
    success = ((information = xf_loadiconfile(app, iconpath, "information.png", scalefloat, baseColor)) != NULL) & success;
    success = ((question = xf_loadiconfile(app, iconpath, "question.png", scalefloat, baseColor)) != NULL) & success;


    // If some icons from icon path were missing, reload using default icon path 
    if (!success && firstpass)
    {
        *iconpathstatus = ICONPATH_MISSING_ICONS;
        
        // Default icon path does not exist
        if (!xf_existfile(defaulticonpath))
        {
            *iconpathstatus = DEFAULTICONPATH_NOT_FOUND;
        }

        // Set icon path to default
        else
        {
            iconpath = defaulticonpath;
            app->reg().writeStringEntry("SETTINGS", "iconpath", iconpath.text());
        }

        firstpass = false;
        goto load;
    }
    
    return success;
}
