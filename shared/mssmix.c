/*############################################################################
##                                                                          ##
##  MSSMIX.C                                                                ##
##                                                                          ##
##  Miles Sound System                                                      ##
##                                                                          ##
##  Digital Sound Mixer - Portable C Implementation                         ##
##                                                                          ##
##  Replaces MASM assembly routines from mssa32.asm / mssmixer.asm          ##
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

/* Operation flag bits (from mssa32.asm) */
#define DIG_F_16BITS_MASK  1          /* 1 = 16-bit output, 0 = 8-bit output */
#define M_DEST_STEREO      1          /* Destination is stereo */
#define M_SRC_16           2          /* Source is 16-bit */
#define M_FILTER           4          /* Filtering enabled */
#define M_SRC_STEREO       8          /* Source is stereo */
#define M_VOL_SCALING      16         /* Volume scaling enabled */
#define M_RESAMPLE         32         /* Resampling enabled */
#define M_ORDER            64         /* Order flag */

/* Clip to 16-bit signed range */
static inline int16_t clip16(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32768) return -32768;
    return (int16_t)x;
}

/* Convert signed 16-bit to unsigned 8-bit (clip + bias) */
static inline uint8_t clip8(int32_t x)
{
    if (x > 32767) return 0xFF;
    if (x < -32768) return 0x00;
    return (uint8_t)((x >> 8) ^ 0x80);
}

/*############################################################################
##                                                                          ##
##  MSS_mixer_copy                                                          ##
##                                                                          ##
##  Clip and copy build buffer data to output sample buffer                 ##
##  Portable C fallback for MASM MSS_mixer_copy                             ##
##                                                                          ##
##  Parameters (Linux non-x86 or IS_X86 not defined):                       ##
##    src           - source buffer (32-bit signed samples, interleaved)    ##
##    src_len       - source length in bytes                                ##
##    dest          - destination buffer                                     ##
##    operation     - operation flags (DIG_F_16BITS_MASK, M_DEST_STEREO,    ##
##                      M_SRC_STEREO, etc.)                                 ##
##                                                                          ##
############################################################################*/

void AILCALL MSS_mixer_copy(void const FAR *src, S32 src_len, void FAR *dest, U32 operation)
{
    (void)operation; /* unused beyond flag checks below; kept for API compat */

    if (src_len <= 0)
        return;

    /* Determine output format from DIG_F_16BITS_MASK flag */
    int is_16bit = (operation & DIG_F_16BITS_MASK) != 0;

    const int32_t *src_ptr = (const int32_t *)src;
    S32 sample_count = src_len / (int)sizeof(int32_t);

    if (is_16bit)
    {
        int16_t *dst = (int16_t *)dest;

        /* Simple mono-to-mono or straight copy; stereo/mono handling
           can be added later if profiling shows a need. */
        for (S32 i = 0; i < sample_count; i++)
        {
            dst[i] = clip16(src_ptr[i] >> 11);
        }
    }
    else
    {
        uint8_t *dst = (uint8_t *)dest;

        for (S32 i = 0; i < sample_count; i++)
        {
            dst[i] = clip8(src_ptr[i] >> 11);
        }
    }
}

/* End of MSSMIX.C */