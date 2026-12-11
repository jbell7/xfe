
project('Xfe', ['c', 'cpp'], version: '2.2.0')

cc = meson.get_compiler('cpp')
deps = [
	dependency('xft'), dependency('x11'), dependency('xrandr'), dependency('xrender'),
	dependency('xfixes'), dependency('xcursor'), dependency('xi'),
	dependency('freetype2'), dependency('fontconfig'),
	dependency('libnotify'), dependency('threads'),
	dependency('gl'), dependency('glx'), dependency('glu'),
	dependency('libpng'), dependency('libjpeg'), dependency('libtiff-4'),
	dependency('zlib'), dependency('bzip2'),
	dependency('cups')
]
inc = [ include_directories('Include/'), include_directories('Include/fox-1.6') ]
def = [
	'-DPACKAGE="@0@"'.format(meson.project_name()),
	'-DVERSION="@0@"'.format(meson.project_version()),
	'-DLOCALEDIR="/usr/share/locale"', '-D_ALL_SOURCE', '-D_GNU_SOURCE', '-D_POSIX_PTHREAD_SEMANTICS',
	'-DHAVE_PTHREAD_SETNAME_NP', '-DHAVE_PTHREAD_SETAFFINITY_NP',
	'-DENABLE_NLS=1', '-DGETGROUPS_T gid=t', '-DC_ALLOCA=1', '-DHAVE_ALARM=1', '-DHAVE_CHOWN=1',
	'-DHAVE_DIRENT_H=1', '-DHAVE_ENDGRENT=1', '-DHAVE_ENDPWENT=1', '-DHAVE_FCNTL_H=1', '-DHAVE_FORK=1',
	'-DHAVE_GETGROUPS=1', '-DHAVE_GETHOSTNAME=1', '-DHAVE_GETMNTENT=1', '-DHAVE_GETTIMEOFDAY=1', '-DHAVE_ICONV=1',
	'-DHAVE_INTTYPES_H=1', '-DHAVE_LCHOWN=1', '-DHAVE_LIBFONTCONFIG=1', '-DHAVE_LIBFOX_1_6=1', '-DHAVE_LIBPNG=1',
	'-DHAVE_MEMSET=1', '-DHAVE_MKDIR=1', '-DHAVE_MKFIFO=1', '-DHAVE_MNTENT_H=1', '-DHAVE_PUTENV=1',
	'-DHAVE_RMDIR=1', '-DHAVE_SETLOCALE=1', '-DHAVE_SQRT=1', '-DHAVE_STDBOOL_H=1', '-DHAVE_STDINT_H=1',
	'-DHAVE_STDIO_H=1', '-DHAVE_STDLIB_H=1', '-DHAVE_STRCHR=1', '-DHAVE_STRERROR=1', '-DHAVE_STRINGS_H=1',
	'-DHAVE_STRING_H=1', '-DHAVE_STRSTR=1', '-DHAVE_STRTOLL=1', '-DHAVE_STRTOUL=1', '-DHAVE_STRTOULL=1',
	'-DHAVE_STRUCT_STAT_ST_RDEV=1', '-DHAVE_SYS_DIR_H=1', '-DHAVE_SYS_IOCTL_H=1', '-DHAVE_SYS_STATFS_H=1', '-DHAVE_SYS_STAT_H=1',
	'-DHAVE_SYS_TIME_H=1', '-DHAVE_SYS_TYPES_H=1', '-DHAVE_SYS_WAIT_H=1', '-DHAVE_UNISTD_H=1', '-DHAVE_UTIME=1',
	'-DHAVE_UTIME_H=1', '-DHAVE_UTIME_NULL=1', '-DHAVE_VFORK=1', '-DHAVE_WCHAR_H=1', '-DHAVE_WORKING_FORK=1',
	'-DHAVE_WORKING_VFORK=1', '-DHAVE_XFT_H=1', '-DHAVE_XRANDR_H=1', '-DHAVE__BOOL=1', '-DHAVE_PNG_H=1',
	'-DHAVE_JPEG_H=1', '-DHAVE_TIFF_H=1',
	'-O3', '-march=core-avx2', '-mtune=znver3'
]

check_functions = [
	['localtime_r', 'time.h', '#include<time.h>'],
	['gmtime_r', 'time.h', '#include<time.h>'],
	['getpwnam_r', 'pwd.h', '#include<sys/types.h>\n#include<pwd.h>'],
	['getpwuid_r', 'pwd.h', '#include<sys/types.h>\n#include<pwd.h>'],
	['getgrgid_r', 'grp.h', '#include<sys/types.h>\n#include<grp.h>'],
	['sched_getcpu','sched.h', '#include<sched.h>'],
	['epoll_create1', 'sys/epoll.h', '#include<sys/epoll.h>'],
	['timerfd_create', 'sys/timerfd.h', '#include<sys/timerfd.h>'],
	['pipe2', 'unistd.h', '#include<unistd.h>'],
	['statvfs', 'sys/statvfs.h', '#include<sys/statvfs.h>'],
	['getrlimit', 'sys/resource.h', '#include<sys/resource.h>'],
	['inotify_init1', 'sys/inotify.h', '#include<sys/inotify.h>'],
	['alloca', 'alloca.h', '#include<alloca.h>'],
]

foreach f : check_functions
    if cc.has_header(f[1]) and cc.has_function(f[0], prefix: f[2])
        def += '-DHAVE_@0@'.format(f[0].to_upper())
    endif
endforeach

fox = library('FOX-1.6', [
	'Source/fox-1.6/FX88591Codec.cpp', 'Source/fox-1.6/FX88592Codec.cpp', 'Source/fox-1.6/FX88593Codec.cpp', 'Source/fox-1.6/FX88594Codec.cpp',
	'Source/fox-1.6/FX88595Codec.cpp', 'Source/fox-1.6/FX88596Codec.cpp', 'Source/fox-1.6/FX88597Codec.cpp', 'Source/fox-1.6/FX88598Codec.cpp',
	'Source/fox-1.6/FX88599Codec.cpp', 'Source/fox-1.6/FX885910Codec.cpp', 'Source/fox-1.6/FX885911Codec.cpp', 'Source/fox-1.6/FX885913Codec.cpp',
	'Source/fox-1.6/FX885914Codec.cpp', 'Source/fox-1.6/FX885915Codec.cpp', 'Source/fox-1.6/FX885916Codec.cpp', 'Source/fox-1.6/FXCP437Codec.cpp',
	'Source/fox-1.6/FXCP850Codec.cpp', 'Source/fox-1.6/FXCP852Codec.cpp', 'Source/fox-1.6/FXCP855Codec.cpp', 'Source/fox-1.6/FXCP856Codec.cpp',
	'Source/fox-1.6/FXCP857Codec.cpp', 'Source/fox-1.6/FXCP860Codec.cpp', 'Source/fox-1.6/FXCP861Codec.cpp', 'Source/fox-1.6/FXCP862Codec.cpp',
	'Source/fox-1.6/FXCP863Codec.cpp', 'Source/fox-1.6/FXCP864Codec.cpp', 'Source/fox-1.6/FXCP865Codec.cpp', 'Source/fox-1.6/FXCP866Codec.cpp',
	'Source/fox-1.6/FXCP869Codec.cpp', 'Source/fox-1.6/FXCP874Codec.cpp', 'Source/fox-1.6/FXCP1250Codec.cpp', 'Source/fox-1.6/FXCP1251Codec.cpp',
	'Source/fox-1.6/FXCP1252Codec.cpp', 'Source/fox-1.6/FXCP1253Codec.cpp', 'Source/fox-1.6/FXCP1254Codec.cpp', 'Source/fox-1.6/FXCP1255Codec.cpp',
	'Source/fox-1.6/FXCP1256Codec.cpp', 'Source/fox-1.6/FXCP1257Codec.cpp', 'Source/fox-1.6/FXCP1258Codec.cpp', 'Source/fox-1.6/FXKOI8RCodec.cpp',
	'Source/fox-1.6/FXUTF8Codec.cpp', 'Source/fox-1.6/FXUTF16Codec.cpp', 'Source/fox-1.6/FXUTF32Codec.cpp',
	'Source/fox-1.6/FX4Splitter.cpp', 'Source/fox-1.6/FX7Segment.cpp', 'Source/fox-1.6/FXAccelTable.cpp',
	'Source/fox-1.6/FXApp.cpp', 'Source/fox-1.6/FXArrowButton.cpp', 'Source/fox-1.6/FXBMPIcon.cpp',
	'Source/fox-1.6/FXBMPImage.cpp', 'Source/fox-1.6/FXBitmap.cpp', 'Source/fox-1.6/FXBitmapFrame.cpp',
	'Source/fox-1.6/FXBitmapView.cpp', 'Source/fox-1.6/FXButton.cpp', 'Source/fox-1.6/FXBZFileStream.cpp',
	'Source/fox-1.6/FXCURCursor.cpp', 'Source/fox-1.6/FXCanvas.cpp', 'Source/fox-1.6/FXCheckButton.cpp',
	'Source/fox-1.6/FXChoiceBox.cpp', 'Source/fox-1.6/FXColorBar.cpp', 'Source/fox-1.6/FXColorDialog.cpp',
	'Source/fox-1.6/FXColorList.cpp', 'Source/fox-1.6/FXColorNames.cpp', 'Source/fox-1.6/FXColorRing.cpp',
	'Source/fox-1.6/FXColorSelector.cpp', 'Source/fox-1.6/FXColorWell.cpp', 'Source/fox-1.6/FXColorWheel.cpp',
	'Source/fox-1.6/FXComboBox.cpp', 'Source/fox-1.6/FXComposeContext.cpp', 'Source/fox-1.6/FXComposite.cpp',
	'Source/fox-1.6/FXCursor.cpp', 'Source/fox-1.6/FXDataTarget.cpp', 'Source/fox-1.6/FXDate.cpp',
	'Source/fox-1.6/FXDC.cpp', 'Source/fox-1.6/FXDCPrint.cpp', 'Source/fox-1.6/FXDCWindow.cpp',
	'Source/fox-1.6/FXDLL.cpp', 'Source/fox-1.6/FXDebugTarget.cpp', 'Source/fox-1.6/FXDelegator.cpp',
	'Source/fox-1.6/FXDial.cpp', 'Source/fox-1.6/FXDialogBox.cpp', 'Source/fox-1.6/FXDict.cpp',
	'Source/fox-1.6/FXDir.cpp', 'Source/fox-1.6/FXDirBox.cpp', 'Source/fox-1.6/FXDirDialog.cpp',
	'Source/fox-1.6/FXDirList.cpp', 'Source/fox-1.6/FXDirSelector.cpp', 'Source/fox-1.6/FXDockBar.cpp',
	'Source/fox-1.6/FXDockSite.cpp', 'Source/fox-1.6/FXDockHandler.cpp', 'Source/fox-1.6/FXDockTitle.cpp',
	'Source/fox-1.6/FXDocument.cpp', 'Source/fox-1.6/FXDragCorner.cpp', 'Source/fox-1.6/FXDrawable.cpp',
	'Source/fox-1.6/FXDriveBox.cpp', 'Source/fox-1.6/FXException.cpp', 'Source/fox-1.6/FXExpression.cpp',
	'Source/fox-1.6/FXExtentd.cpp', 'Source/fox-1.6/FXExtentf.cpp', 'Source/fox-1.6/FXFile.cpp',
	'Source/fox-1.6/FXFileDialog.cpp', 'Source/fox-1.6/FXFileDict.cpp', 'Source/fox-1.6/FXFileList.cpp',
	'Source/fox-1.6/FXFileSelector.cpp', 'Source/fox-1.6/FXFileStream.cpp', 'Source/fox-1.6/FXFoldingList.cpp',
	'Source/fox-1.6/FXFont.cpp', 'Source/fox-1.6/FXFontDialog.cpp', 'Source/fox-1.6/FXFontSelector.cpp',
	'Source/fox-1.6/FXFrame.cpp', 'Source/fox-1.6/FXGIFCursor.cpp', 'Source/fox-1.6/FXGIFIcon.cpp',
	'Source/fox-1.6/FXGIFImage.cpp', 'Source/fox-1.6/FXGLCanvas.cpp', 'Source/fox-1.6/FXGLCone.cpp',
	'Source/fox-1.6/FXGLContext.cpp', 'Source/fox-1.6/FXGLCube.cpp', 'Source/fox-1.6/FXGLCylinder.cpp',
	'Source/fox-1.6/FXGLObject.cpp', 'Source/fox-1.6/FXGLShape.cpp', 'Source/fox-1.6/FXGLSphere.cpp',
	'Source/fox-1.6/FXGLTriangleMesh.cpp', 'Source/fox-1.6/FXGLViewer.cpp', 'Source/fox-1.6/FXGLVisual.cpp',
	'Source/fox-1.6/FXGradientBar.cpp', 'Source/fox-1.6/FXGroupBox.cpp', 'Source/fox-1.6/FXGUISignal.cpp',
	'Source/fox-1.6/FXGZFileStream.cpp', 'Source/fox-1.6/FXHash.cpp', 'Source/fox-1.6/FXHeader.cpp',
	'Source/fox-1.6/FXHorizontalFrame.cpp', 'Source/fox-1.6/FXICOIcon.cpp', 'Source/fox-1.6/FXICOImage.cpp',
	'Source/fox-1.6/FXIFFIcon.cpp', 'Source/fox-1.6/FXIFFImage.cpp', 'Source/fox-1.6/FXIcon.cpp',
	'Source/fox-1.6/FXIconDict.cpp', 'Source/fox-1.6/FXIconList.cpp', 'Source/fox-1.6/FXIconSource.cpp',
	'Source/fox-1.6/FXId.cpp', 'Source/fox-1.6/FXImage.cpp', 'Source/fox-1.6/FXImageFrame.cpp',
	'Source/fox-1.6/FXImageView.cpp', 'Source/fox-1.6/FXInputDialog.cpp', 'Source/fox-1.6/FXIO.cpp',
	'Source/fox-1.6/FXJPGIcon.cpp', 'Source/fox-1.6/FXJPGImage.cpp', 'Source/fox-1.6/FXKnob.cpp',
	'Source/fox-1.6/FXLabel.cpp', 'Source/fox-1.6/FXList.cpp', 'Source/fox-1.6/FXListBox.cpp',
	'Source/fox-1.6/FXMDIButton.cpp', 'Source/fox-1.6/FXMDIChild.cpp', 'Source/fox-1.6/FXMDIClient.cpp',
	'Source/fox-1.6/FXMainWindow.cpp', 'Source/fox-1.6/FXMat3d.cpp', 'Source/fox-1.6/FXMat4d.cpp',
	'Source/fox-1.6/FXMat3f.cpp', 'Source/fox-1.6/FXMat4f.cpp', 'Source/fox-1.6/FXMatrix.cpp',
	'Source/fox-1.6/FXMemMap.cpp', 'Source/fox-1.6/FXMemoryStream.cpp', 'Source/fox-1.6/FXMenuBar.cpp',
	'Source/fox-1.6/FXMenuButton.cpp', 'Source/fox-1.6/FXMenuCaption.cpp', 'Source/fox-1.6/FXMenuCascade.cpp',
	'Source/fox-1.6/FXMenuCheck.cpp', 'Source/fox-1.6/FXMenuRadio.cpp', 'Source/fox-1.6/FXMenuCommand.cpp',
	'Source/fox-1.6/FXMenuPane.cpp', 'Source/fox-1.6/FXMenuSeparator.cpp', 'Source/fox-1.6/FXMenuTitle.cpp',
	'Source/fox-1.6/FXMessageBox.cpp', 'Source/fox-1.6/FXObject.cpp', 'Source/fox-1.6/FXObjectList.cpp',
	'Source/fox-1.6/FXOptionMenu.cpp', 'Source/fox-1.6/FXPCXIcon.cpp', 'Source/fox-1.6/FXPCXImage.cpp',
	'Source/fox-1.6/FXPNGIcon.cpp', 'Source/fox-1.6/FXPNGImage.cpp', 'Source/fox-1.6/FXPPMIcon.cpp',
	'Source/fox-1.6/FXPPMImage.cpp', 'Source/fox-1.6/FXPacker.cpp', 'Source/fox-1.6/FXPath.cpp',
	'Source/fox-1.6/FXPicker.cpp', 'Source/fox-1.6/FXPipe.cpp', 'Source/fox-1.6/FXPopup.cpp',
	'Source/fox-1.6/FXPoint.cpp', 'Source/fox-1.6/FXPrintDialog.cpp', 'Source/fox-1.6/FXProgressBar.cpp',
	'Source/fox-1.6/FXProgressDialog.cpp', 'Source/fox-1.6/FXQuatd.cpp', 'Source/fox-1.6/FXQuatf.cpp',
	'Source/fox-1.6/FXRASIcon.cpp', 'Source/fox-1.6/FXRASImage.cpp', 'Source/fox-1.6/FXRGBIcon.cpp',
	'Source/fox-1.6/FXRGBImage.cpp', 'Source/fox-1.6/FXRadioButton.cpp', 'Source/fox-1.6/FXRangef.cpp',
	'Source/fox-1.6/FXRanged.cpp', 'Source/fox-1.6/FXRealSlider.cpp', 'Source/fox-1.6/FXRealSpinner.cpp',
	'Source/fox-1.6/FXRecentFiles.cpp', 'Source/fox-1.6/FXRectangle.cpp', 'Source/fox-1.6/FXRegion.cpp',
	'Source/fox-1.6/FXRegistry.cpp', 'Source/fox-1.6/FXReplaceDialog.cpp', 'Source/fox-1.6/FXRex.cpp',
	'Source/fox-1.6/FXRootWindow.cpp', 'Source/fox-1.6/FXRuler.cpp', 'Source/fox-1.6/FXRulerView.cpp',
	'Source/fox-1.6/FXScrollArea.cpp', 'Source/fox-1.6/FXScrollBar.cpp', 'Source/fox-1.6/FXScrollPane.cpp',
	'Source/fox-1.6/FXScrollWindow.cpp', 'Source/fox-1.6/FXSearchDialog.cpp', 'Source/fox-1.6/FXSeparator.cpp',
	'Source/fox-1.6/FXSettings.cpp', 'Source/fox-1.6/FXShell.cpp', 'Source/fox-1.6/FXShutter.cpp',
	'Source/fox-1.6/FXSize.cpp', 'Source/fox-1.6/FXSlider.cpp', 'Source/fox-1.6/FXSocket.cpp',
	'Source/fox-1.6/FXSpinner.cpp', 'Source/fox-1.6/FXSpheref.cpp', 'Source/fox-1.6/FXSphered.cpp',
	'Source/fox-1.6/FXSplashWindow.cpp', 'Source/fox-1.6/FXSplitter.cpp', 'Source/fox-1.6/FXSpring.cpp',
	'Source/fox-1.6/FXStat.cpp', 'Source/fox-1.6/FXStatusBar.cpp', 'Source/fox-1.6/FXStatusLine.cpp',
	'Source/fox-1.6/FXStream.cpp', 'Source/fox-1.6/FXString.cpp', 'Source/fox-1.6/FXStringDict.cpp',
	'Source/fox-1.6/FXSwitcher.cpp', 'Source/fox-1.6/FXSystem.cpp', 'Source/fox-1.6/FXTGAIcon.cpp',
	'Source/fox-1.6/FXTGAImage.cpp', 'Source/fox-1.6/FXTIFIcon.cpp', 'Source/fox-1.6/FXTIFImage.cpp',
	'Source/fox-1.6/FXTabBar.cpp', 'Source/fox-1.6/FXTabBook.cpp', 'Source/fox-1.6/FXTabItem.cpp',
	'Source/fox-1.6/FXTable.cpp', 'Source/fox-1.6/FXText.cpp', 'Source/fox-1.6/FXTextCodec.cpp',
	'Source/fox-1.6/FXTextField.cpp', 'Source/fox-1.6/FXThread.cpp', 'Source/fox-1.6/FXToggleButton.cpp',
	'Source/fox-1.6/FXToolBar.cpp', 'Source/fox-1.6/FXToolBarGrip.cpp', 'Source/fox-1.6/FXToolBarShell.cpp',
	'Source/fox-1.6/FXToolBarTab.cpp', 'Source/fox-1.6/FXToolTip.cpp', 'Source/fox-1.6/FXTopWindow.cpp',
	'Source/fox-1.6/FXTranslator.cpp', 'Source/fox-1.6/FXTreeList.cpp', 'Source/fox-1.6/FXTreeListBox.cpp',
	'Source/fox-1.6/FXTriStateButton.cpp', 'Source/fox-1.6/FXUndoList.cpp', 'Source/fox-1.6/FXURL.cpp',
	'Source/fox-1.6/FXVec2d.cpp', 'Source/fox-1.6/FXVec2f.cpp', 'Source/fox-1.6/FXVec3d.cpp',
	'Source/fox-1.6/FXVec3f.cpp', 'Source/fox-1.6/FXVec4d.cpp', 'Source/fox-1.6/FXVec4f.cpp',
	'Source/fox-1.6/FXVerticalFrame.cpp', 'Source/fox-1.6/FXVisual.cpp', 'Source/fox-1.6/FXWindow.cpp',
	'Source/fox-1.6/FXWizard.cpp', 'Source/fox-1.6/FXXBMIcon.cpp', 'Source/fox-1.6/FXXBMImage.cpp',
	'Source/fox-1.6/FXXPMIcon.cpp', 'Source/fox-1.6/FXXPMImage.cpp', 'Source/fox-1.6/fxascii.cpp',
	'Source/fox-1.6/fxbmpio.cpp', 'Source/fox-1.6/fxfilematch.cpp', 'Source/fox-1.6/fxgifio.cpp',
	'Source/fox-1.6/fxicoio.cpp', 'Source/fox-1.6/fxiffio.cpp', 'Source/fox-1.6/fxjpegio.cpp',
	'Source/fox-1.6/fxkeyboard.cpp', 'Source/fox-1.6/fxkeysym.cpp', 'Source/fox-1.6/fxparsegeometry.cpp',
	'Source/fox-1.6/fxpcxio.cpp', 'Source/fox-1.6/fxpngio.cpp', 'Source/fox-1.6/fxppmio.cpp',
	'Source/fox-1.6/fxpriv.cpp', 'Source/fox-1.6/fxpsio.cpp', 'Source/fox-1.6/fxfsquantize.cpp',
	'Source/fox-1.6/fxezquantize.cpp', 'Source/fox-1.6/fxwuquantize.cpp', 'Source/fox-1.6/fxrasio.cpp',
	'Source/fox-1.6/fxrgbio.cpp', 'Source/fox-1.6/fxtargaio.cpp', 'Source/fox-1.6/fxtifio.cpp',
	'Source/fox-1.6/fxunicode.cpp', 'Source/fox-1.6/fxutils.cpp', 'Source/fox-1.6/fxxbmio.cpp',
	'Source/fox-1.6/fxxpmio.cpp', 'Source/fox-1.6/icons.cpp', 'Source/fox-1.6/strtoll.cpp',
	'Source/fox-1.6/vsscanf.cpp',
	],
	include_directories: inc,
	dependencies: deps,
	cpp_args: def,
	install: true
)

executable('zoo', [
		'Source/zoo/Zoo.cpp',
		'Source/common/icons.cpp', 'Source/common/xfeutils.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp', 'Source/common/startupnotification.cpp',
		'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def
)

executable('xfe-automount', 'Source/automount/xfe-automount.cpp',
	dependencies: dependency('udisks2'), include_directories: inc, install: true)

executable('xfe', [
	'Source/xfe/main.cpp', 'Source/xfe/XFileExplorer.cpp', 'Source/xfe/File.cpp', 'Source/xfe/FilePanel.cpp',
	'Source/xfe/DirPanel.cpp', 'Source/xfe/KeyBindings.cpp', 'Source/xfe/Properties.cpp', 'Source/xfe/RenameDialog.cpp',
	'Source/xfe/MessageBox.cpp', 'Source/xfe/SearchPanel.cpp', 'Source/xfe/SearchWindow.cpp',
	'Source/xfe/Preferences.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp',
	'Source/common/icons.cpp', 'Source/common/ArchInputDialog.cpp', 'Source/common/BookmarkDialog.cpp',
	'Source/common/BrowseInputDialog.cpp', 'Source/common/ColorSelector.cpp', 'Source/common/ComboBox.cpp',
	'Source/common/CommandWindow.cpp', 'Source/common/ConnectDialog.cpp', 'Source/common/DialogBox.cpp',
	'Source/common/DirHistBox.cpp', 'Source/common/DirList.cpp', 'Source/common/ExecuteBox.cpp',
	'Source/common/FileDialog.cpp', 'Source/common/FileDict.cpp', 'Source/common/FileList.cpp',
	'Source/common/FontDialog.cpp', 'Source/common/HistInputDialog.cpp', 'Source/common/IconList.cpp',
	'Source/common/InputDialog.cpp', 'Source/common/KeyBindingsDialog.cpp', 'Source/common/startupnotification.cpp',
	'Source/common/OverwriteBox.cpp', 'Source/common/PathLinker.cpp', 'Source/common/Places.cpp',
	'Source/common/StringList.cpp', 'Source/common/TabButtons.cpp', 'Source/common/TextLabel.cpp',
	'Source/common/TextWindow.cpp',  'Source/common/xfeutils.cpp',
	'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def,
	install: true
)

executable('xfw', [
	'Source/xfw/XFileWrite.cpp', 'Source/xfw/WriteWindow.cpp', 'Source/xfe/File.cpp', 'Source/xfe/MessageBox.cpp',
	'Source/common/icons.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp',
	'Source/common/startupnotification.cpp', 'Source/common/xfeutils.cpp', 'Source/common/ComboBox.cpp',
	'Source/common/ColorSelector.cpp', 'Source/common/CommandWindow.cpp', 'Source/common/DialogBox.cpp',
	'Source/common/DirHistBox.cpp', 'Source/common/DirList.cpp', 'Source/common/FileDialog.cpp',
	'Source/common/FileDict.cpp', 'Source/common/FileList.cpp', 'Source/common/FontDialog.cpp', 'Source/common/HistInputDialog.cpp',
	'Source/common/IconList.cpp', 'Source/common/InputDialog.cpp', 'Source/common/OverwriteBox.cpp',
	'Source/common/PathLinker.cpp', 'Source/common/StringList.cpp', 'Source/common/TextLabel.cpp',
	'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def,
	install: true
)

executable('xfi', [
	'Source/xfi/XFileImage.cpp', 'Source/xfe/File.cpp', 'Source/xfe/MessageBox.cpp',
	'Source/common/startupnotification.cpp', 'Source/common/xfeutils.cpp', 'Source/common/ComboBox.cpp',
	'Source/common/CommandWindow.cpp', 'Source/common/DialogBox.cpp', 'Source/common/DirList.cpp', 'Source/common/DirHistBox.cpp',
	'Source/common/FileDialog.cpp', 'Source/common/FileDict.cpp', 'Source/common/FileList.cpp',
	'Source/common/HistInputDialog.cpp', 'Source/common/IconList.cpp', 'Source/common/InputDialog.cpp',
	'Source/common/OverwriteBox.cpp', 'Source/common/PathLinker.cpp', 'Source/common/StringList.cpp',
	'Source/common/icons.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp', 'Source/common/TextLabel.cpp',
	'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def,
	install: true
)

executable('xfa', [
	'Source/xfa/XFileArchive.cpp', 'Source/xfe/File.cpp', 'Source/xfe/MessageBox.cpp',
	'Source/common/icons.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp', 'Source/common/startupnotification.cpp',
	'Source/common/xfeutils.cpp', 'Source/common/ComboBox.cpp', 'Source/common/CommandWindow.cpp', 'Source/common/DialogBox.cpp',
	'Source/common/DirHistBox.cpp', 'Source/common/DirList.cpp', 'Source/common/FileDialog.cpp',
	'Source/common/FileDict.cpp', 'Source/common/FileList.cpp', 'Source/common/HistInputDialog.cpp', 'Source/common/IconList.cpp',
	'Source/common/InputDialog.cpp', 'Source/common/OverwriteBox.cpp', 'Source/common/PathLinker.cpp',
	'Source/common/StringList.cpp', 'Source/common/TextLabel.cpp',
	'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def,
	install: true
)

executable('calculator', [
	'Source/calculator/main.cpp', 'Source/calculator/Calculator.cpp',
	'Source/calculator/help.cpp', 'Source/calculator/HelpWindow.cpp', 'Source/calculator/Preferences.cpp',
	'Source/common/icons.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp',
	'Source/common/xfeutils.cpp',
	'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def,
	install: true
)

executable('shutterbug', [
	'Source/shutterbug/ShutterBug.cpp', 'Source/shutterbug/Snapper.cpp',
	'Source/common/icons.cpp', 'Source/common/ThemeEngine.cpp', 'Source/common/ModernEngine.cpp',
	'Source/common/xfeutils.cpp',
	'Source/common/FileDialog.cpp', 'Source/common/IconList.cpp', 'Source/common/DialogBox.cpp', 'Source/common/FileDict.cpp',
	'Source/common/FileList.cpp', 'Source/common/HistInputDialog.cpp', 'Source/common/IconList.cpp', 'Source/common/DirList.cpp',
	'Source/xfe/MessageBox.cpp', 'Source/common/TextLabel.cpp', 'Source/common/CommandWindow.cpp', 'Source/common/OverwriteBox.cpp',
	'Source/common/InputDialog.cpp', 'Source/common/DirHistBox.cpp', 'Source/common/ComboBox.cpp', 'Source/xfe/File.cpp',
	'Source/common/PathLinker.cpp', 'Source/common/StringList.cpp', 'Source/common/startupnotification.cpp',
	'Source/st/x.c', 'Source/st/st.c'
	],
	include_directories: inc,
	dependencies: deps,
	link_with: fox,
	cpp_args: def,
	install: true
)

install_subdir('Data/', strip_directory: true, install_dir: get_option('datadir'))
