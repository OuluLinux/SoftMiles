bin_PROGRAMS =

lib_LTLIBRARIES = libmss.la

libmss_la_SOURCES = \
  lnx/mss.cpp \
  lnx/mssdig.cpp \
  lnx/msscd.c \
  lnx/mssxmidi.c \
  lnx/msssys.c \
  lnx/msscore.c \
  lnx/mssinput.cpp \
  lnx/cleanup.c \
  shared/rib.cpp \
  shared/m3d.cpp \
  shared/flt.cpp \
  shared/synth.cpp \
  shared/midi2xmi.c \
  shared/mixbuild.c \
  shared/mssutil.cpp \
  shared/miscutil.cpp \
  shared/mssqapi.c \
  shared/wavefile.cpp \
  shared/dlslist.cpp \
  shared/dlshl.c \
  shared/dls1pars.cpp \
  shared/dlsfile.cpp \
  shared/mssadpcm.cpp \
  shared/mssmix.c \
  shared/mssmflush.c \
  shared/mssstrm.cpp \
  shared/dls1syn.cpp \
  shared/mssmmmx.c \
  shared/mssminit.c \
  shared/mssmmerge.c \
  shared/decodapcm.c

libmss_la_CPPFLAGS = $(OPENAL_CFLAGS) $(FLUIDSYNTH_CFLAGS) -I$(top_srcdir)/shared -I$(top_srcdir)/include
libmss_la_LIBADD = $(OPENAL_LIBS)
if HAVE_FLUIDSYNTH
libmss_la_LIBADD += $(FLUIDSYNTH_LIBS)
endif

include_HEADERS = include/mss.h

pkgconfig_DATA = mss.pc

pkgconfigdir = $(libdir)/pkgconfig

EXTRA_DIST = \
  m3d/a3d2/ia3dapi.h \
  m3d/a3d2/ia3dutil.h \
  m3d/ds3dbase/eax.h \
  m3d/ds3dbase/eax2.h \
  m3d/ds3dbase/eax3.h \
  m3d/ds3dbase/ia3d.h \
  m3d/qsound/qapi.h \
  m3d/qsound/qmixer.h \
  m3d/Rsx/rsx.h