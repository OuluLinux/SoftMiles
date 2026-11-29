/*############################################################################
##                                                                          ##
##  MSSCORE.C                                                               ##
##                                                                          ##
##  Miles Sound System                                                      ##
##                                                                          ##
##  Core API stub implementations for bare AIL_* symbols                    ##
##  on Linux.  Delegates to AIL_API_* counterparts where available,         ##
##  otherwise provides minimal implementations so that external linkers     ##
##  can resolve all bare AIL_* symbols declared in mss.h.                   ##
##                                                                          ##
##  Version 1.00                                                            ##
##                                                                          ##
##  Author: SoftMiles Port                                                  ##
##                                                                          ##
############################################################################*/

#include "mss.h"
#include "imssapi.h"

/*############################################################################
##                                                                          ##
##  Timer wrappers                                                          ##
##                                                                          ##
##  The bare AIL_start_timer / AIL_stop_timer / etc. are deprecated public  ##
##  names that map onto the AIL_API_* versions implemented in lnx/mss.cpp.  ##
##                                                                          ##
############################################################################*/

void    AILCALL AIL_start_timer               (HTIMER      timer)
{
   AIL_API_start_timer(timer);
}

void    AILCALL AIL_start_all_timers          (void)
{
   AIL_API_start_all_timers();
}

void    AILCALL AIL_stop_timer                (HTIMER      timer)
{
   AIL_API_stop_timer(timer);
}

void    AILCALL AIL_stop_all_timers           (void)
{
   AIL_API_stop_all_timers();
}

void    AILCALL AIL_release_timer_handle      (HTIMER      timer)
{
   AIL_API_release_timer_handle(timer);
}

void    AILCALL AIL_release_all_timers        (void)
{
   AIL_API_release_all_timers();
}

/*############################################################################
##                                                                          ##
##  Sample loop count                                                       ##
##                                                                          ##
############################################################################*/

S32     AILCALL AIL_sample_loop_count         (HSAMPLE     S)
{
   (void)S;
   return 0; /* loop count tracking not implemented for minimal port */
}

/*############################################################################
##                                                                          ##
##  Digital master reverb                                                   ##
##                                                                          ##
##  Minimal stubs.  Actual DSP reverb configuration is handled by the       ##
##  OpenAL EFX backend (lnx/mssdig.cpp) and SoftMiles FLT pipeline.         ##
##                                                                          ##
############################################################################*/

void    AILCALL AIL_set_digital_master_reverb    (HDIGDRIVER dig, F32 rt, F32 pd, F32 rd)
{
   (void)dig;
   (void)rt;
   (void)pd;
   (void)rd;
}

void    AILCALL AIL_set_digital_master_reverb_levels (HDIGDRIVER dig, F32 dry_level, F32 wet_level)
{
   (void)dig;
   (void)dry_level;
   (void)wet_level;
}

/* End of MSSCORE.C */