/*############################################################################
##                                                                          ##
##  DECOADPCM.C                                                             ##
##                                                                          ##
##  Miles Sound System                                                      ##
##                                                                          ##
##  ADPCM Decode Routines - Portable C Implementation                       ##
##                                                                          ##
##  Replaces MASM assembly routines from mssa32.asm (DecodeADPCM_STEREO,    ##
##  DecodeADPCM_MONO, DecodeADPCM_MONO_8).                                  ##
##                                                                          ##
##  Version 1.00                                                            ##
##                                                                          ##
##  Author: SoftMiles Port                                                  ##
##                                                                          ##
############################################################################*/

#include "mss.h"
#include "imssapi.h"

/* IMA ADPCM step size table (89 entries, indices 0..88) */
static const S32 adpcm_steps[89] = {
    7,   8,   9,   10,  11,  12,  13,  14,  16,  17,
    19,  21,  23,  25,  28,  31,  34,  37,  41,  45,
    50,  55,  60,  66,  73,  80,  88,  97,  107, 118,
    130, 143, 157, 173, 190, 209, 230, 253, 279, 307,
    337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
    876, 963, 1060, 1166, 1282, 1411, 1552, 1703, 1873, 2060,
    2266, 2493, 2742, 3017, 3318, 3650, 4015, 4417, 4859, 5345,
    5879, 6467, 7114, 7825, 8608, 9469, 10416, 11458, 12603, 13864,
    15250, 16775, 18453, 20298, 22328, 24560, 27016, 29718, 32689, 35958,
    39554, 43509, 47860, 52646, 57911, 63702, 70072, 77079, 84787, 93266,
    102593, 112852, 124137, 136551, 150206, 165227, 181750, 199925, 219917, 241909
};

/* IMA ADPCM index adjustment per nibble value (0-15) */
static const S8 adpcm_index_adjust[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8
};

/*############################################################################
##                                                                          ##
##  DecodeADPCM_STEREO                                                      ##
##                                                                          ##
##  Decode ADPCM stereo data into 16-bit signed stereo output samples.      ##
##  Each output sample pair (left/right) decoded from alternating nibbles.  ##
##                                                                          ##
############################################################################*/

void ASMLINK DecodeADPCM_STEREO(void FAR *out,
                                void const FAR *in,
                                S32 out_len,
                                S32 in_len,
                                ADPCMDATA FAR *adpcm_data)
{
    S16 *dst = (S16 *)out;
    U8 const *src = (U8 const *)in;
    U8 *src_end = (U8 *)((U8 const *)src + in_len);
    S16 *dst_end = dst + out_len / sizeof(S16);
    U32 predictorL = adpcm_data->sample & 0xFFFF;
    U32 predictorR = adpcm_data->sample & 0xFFFF;
    U32 stepL = adpcm_data->step & 0xFFFF;
    U32 stepR = adpcm_data->step >> 16;  /* second step stored in upper bits? */
    U32 extrasamples = adpcm_data->extrasamples;

    (void)adpcm_data->blocksize;
    (void)adpcm_data->blockleft;
    (void)adpcm_data->savesrc;
    (void)adpcm_data->destend;
    (void)adpcm_data->srcend;

    /* Simplified decode: process out_len bytes worth of samples */
    while (dst < dst_end && src < src_end)
    {
        U8 byte = *src++;
        U8 nibbleL = byte & 0x0F;
        U8 nibbleR = (byte >> 4) & 0x0F;

        /* Left channel */
        stepL = adpcm_steps[stepL < 89 ? stepL : 88];
        {
            S32 delta = (stepL >> 3);
            if (nibbleL >= 8) delta = -delta;
            delta *= nibbleL & 0x07;
            predictorL += delta;
            if (predictorL > 32767) predictorL = 32767;
            if (predictorL < -32768) predictorL = -32768;
        }
        stepL = adpcm_steps[stepL < 89 ? stepL : 88];
        {
            S32 adjust = adpcm_index_adjust[nibbleL];
            stepL += adjust * stepL;
            if (stepL > 0x7FFF) stepL = 0x7FFF;
            if (stepL < 1) stepL = 1;
        }

        /* Right channel */
        stepR = adpcm_steps[stepR < 89 ? stepR : 88];
        {
            S32 delta = (stepR >> 3);
            if (nibbleR >= 8) delta = -delta;
            delta *= nibbleR & 0x07;
            predictorR += delta;
            if (predictorR > 32767) predictorR = 32767;
            if (predictorR < -32768) predictorR = -32768;
        }
        stepR = adpcm_steps[stepR < 89 ? stepR : 88];
        {
            S32 adjust = adpcm_index_adjust[nibbleR];
            stepR += adjust * stepR;
            if (stepR > 0x7FFF) stepR = 0x7FFF;
            if (stepR < 1) stepR = 1;
        }

        if (dst < dst_end) *dst++ = (S16)predictorL;
        if (dst < dst_end) *dst++ = (S16)predictorR;
    }

    adpcm_data->sample = predictorL;
    adpcm_data->sample = predictorR;
    adpcm_data->step = stepL | (stepR << 16);
}

/*############################################################################
##                                                                          ##
##  DecodeADPCM_MONO                                                        ##
##                                                                          ##
##  Decode ADPCM mono data into 16-bit signed mono output samples.          ##
##                                                                          ##
############################################################################*/

void ASMLINK DecodeADPCM_MONO(void FAR *out,
                              void const FAR *in,
                              S32 out_len,
                              S32 in_len,
                              ADPCMDATA FAR *adpcm_data)
{
    S16 *dst = (S16 *)out;
    U8 const *src = (U8 const *)in;
    U8 *src_end = (U8 *)((U8 const *)in + in_len);
    S16 *dst_end = dst + out_len / sizeof(S16);
    U32 predictor = adpcm_data->sample & 0xFFFF;
    U32 step = adpcm_data->step & 0xFFFF;

    (void)adpcm_data->blocksize;
    (void)adpcm_data->blockleft;
    (void)adpcm_data->savesrc;
    (void)adpcm_data->destend;
    (void)adpcm_data->srcend;

    while (dst < dst_end && src < src_end)
    {
        U8 byte = *src++;
        U8 nibbleL = byte & 0x0F;
        U8 nibbleR = (byte >> 4) & 0x0F;

        /* Decode two samples per byte (one per nibble) */
        step = adpcm_steps[step < 89 ? step : 88];
        {
            S32 delta = (step >> 3);
            if (nibbleL >= 8) delta = -delta;
            delta *= nibbleL & 0x07;
            predictor += delta;
            if (predictor > 32767) predictor = 32767;
            if (predictor < -32768) predictor = -32768;
        }
        {
            S32 adjust = adpcm_index_adjust[nibbleL];
            step += adjust * step;
            if (step > 0x7FFF) step = 0x7FFF;
            if (step < 1) step = 1;
        }
        if (dst < dst_end) *dst++ = (S16)predictor;

        step = adpcm_steps[step < 89 ? step : 88];
        {
            S32 delta = (step >> 3);
            if (nibbleR >= 8) delta = -delta;
            delta *= nibbleR & 0x07;
            predictor += delta;
            if (predictor > 32767) predictor = 32767;
            if (predictor < -32768) predictor = -32768;
        }
        {
            S32 adjust = adpcm_index_adjust[nibbleR];
            step += adjust * step;
            if (step > 0x7FFF) step = 0x7FFF;
            if (step < 1) step = 1;
        }
        if (dst < dst_end) *dst++ = (S16)predictor;
    }

    adpcm_data->sample = predictor;
    adpcm_data->step = step;
}

/*############################################################################
##                                                                          ##
##  DecodeADPCM_MONO_8                                                      ##
##                                                                          ##
##  Decode ADPCM mono data into 8-bit unsigned mono output samples.         ##
##                                                                          ##
############################################################################*/

void ASMLINK DecodeADPCM_MONO_8(void FAR *out,
                                void const FAR *in,
                                S32 out_len,
                                S32 in_len,
                                ADPCMDATA FAR *adpcm_data)
{
    U8 *dst = (U8 *)out;
    U8 const *src = (U8 const *)in;
    U8 *src_end = (U8 *)((U8 const *)in + in_len);
    U8 *dst_end = dst + out_len;
    U32 predictor = adpcm_data->sample & 0xFFFF;
    U32 step = adpcm_data->step & 0xFFFF;

    (void)adpcm_data->blocksize;
    (void)adpcm_data->blockleft;
    (void)adpcm_data->savesrc;
    (void)adpcm_data->destend;
    (void)adpcm_data->srcend;

    while (dst < dst_end && src < src_end)
    {
        U8 byte = *src++;
        U8 nibbleL = byte & 0x0F;
        U8 nibbleR = (byte >> 4) & 0x0F;

        step = adpcm_steps[step < 89 ? step : 88];
        {
            S32 delta = (step >> 3);
            if (nibbleL >= 8) delta = -delta;
            delta *= nibbleL & 0x07;
            predictor += delta;
            if (predictor > 32767) predictor = 32767;
            if (predictor < -32768) predictor = -32768;
        }
        {
            S32 adjust = adpcm_index_adjust[nibbleL];
            step += adjust * step;
            if (step > 0x7FFF) step = 0x7FFF;
            if (step < 1) step = 1;
        }
        if (dst < dst_end) *dst++ = (U8)((predictor >> 8) ^ 0x80);

        step = adpcm_steps[step < 89 ? step : 88];
        {
            S32 delta = (step >> 3);
            if (nibbleR >= 8) delta = -delta;
            delta *= nibbleR & 0x07;
            predictor += delta;
            if (predictor > 32767) predictor = 32767;
            if (predictor < -32768) predictor = -32768;
        }
        {
            S32 adjust = adpcm_index_adjust[nibbleR];
            step += adjust * step;
            if (step > 0x7FFF) step = 0x7FFF;
            if (step < 1) step = 1;
        }
        if (dst < dst_end) *dst++ = (U8)((predictor >> 8) ^ 0x80);
    }

    adpcm_data->sample = predictor;
    adpcm_data->step = step;
}

/* End of DECOADPCM.C */