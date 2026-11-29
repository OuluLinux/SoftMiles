AC_PREREQ([2.69])
AC_INIT([SoftMiles],[6.5c])
AM_INIT_AUTOMAKE([foreign subdir-objects])

m4_ifdef([PKG_PROG_PKG_CONFIG],
  [PKG_PROG_PKG_CONFIG([0.15])],
  [m4_fatal([pkg-config m4 macros not found; install pkg-config before running autoreconf])])

LT_INIT
AC_PROG_CC
AC_PROG_CXX
AC_CANONICAL_HOST

AC_MSG_CHECKING([for Linux host])
case "$host_os" in
  linux*|gnu*)
    AC_DEFINE([IS_LINUX], [1], [Define to 1 when building on Linux/GNU])
    AC_MSG_RESULT([yes])
    ;;
  *)
    AC_MSG_RESULT([no])
    ;;
esac

PKG_CHECK_MODULES([OPENAL],[openal >= 1.19],
  [],
  [AC_MSG_ERROR([OpenAL Soft required for Linux build])])

AC_ARG_WITH([fluidsynth],
  [AS_HELP_STRING([--without-fluidsynth], [disable FluidSynth MIDI support])],
  [],
  [with_fluidsynth=check])

AS_IF([test "x$with_fluidsynth" != "xno"], [
  PKG_CHECK_MODULES([FLUIDSYNTH],[fluidsynth >= 2.0],
    [have_fluidsynth=yes],
    [have_fluidsynth=no
     AS_IF([test "x$with_fluidsynth" = "xyes"],
       [AC_MSG_ERROR([FluidSynth requested but not found])])
    ])
], [have_fluidsynth=no])

AM_CONDITIONAL([HAVE_FLUIDSYNTH],[test "$have_fluidsynth" = yes])
if test "$have_fluidsynth" = yes; then
  AC_DEFINE([HAVE_FLUIDSYNTH], [1], [Define to 1 if FluidSynth >= 2.0 is available])
fi

AC_CONFIG_FILES([Makefile mss.pc])
AC_OUTPUT
