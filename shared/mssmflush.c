/*############################################################################
##                                                                          ##
##  MSSMFLUSH.C                                                             ##
##                                                                          ##
##  Miles Sound System                                                      ##
##                                                                          ##
##  Mixer Flush - Portable C Implementation                                 ##
##                                                                          ##
##  Replaces MASM assembly routine from mssa32.asm                          ##
##                                                                          ##
##  Version 1.00                                                            ##
##                                                                          ##
##  Author: SoftMiles Port                                                  ##
##                                                                          ##
############################################################################*/

#include "mss.h"
#include "imssapi.h"
#include <stdint.h>
#include <string.h>

void AILCALL MSS_mixer_flush(S32 FAR *dest, S32 len)
{
    if (dest == 0) return;
    if (len > 0) memset((void *)dest, 0, (size_t)len * sizeof(S32));
}