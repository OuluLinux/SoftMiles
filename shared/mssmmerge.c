/*############################################################################
##                                                                          ##
##  MSSMmerge.C                                                             ##
##                                                                          ##
##  Miles Sound System                                                      ##
##                                                                          ##
##  Portable C fallback for MSS_mixer_merge                                 ##
##  Mirrors the MASM Merge_* handlers from mssa32.asm / mssmixer.asm          ##
##                                                                          ##
############################################################################*/

#include "mss.h"
#include "imssapi.h"
#include <stdint.h>

/*
 * Operation flag bits (from mssa32.asm):
 *   bit 0  M_DEST_STEREO    1  -> stereo destination buffer
 *   bit 1  M_SRC_16         2  -> 16-bit source samples
 *   bit 2  M_FILTER         4  -> resampling filter (Down/UpFiltered)
 *   bit 3  M_SRC_STEREO     8  -> stereo source samples
 *   bit 4  M_VOL_SCALING    16 -> apply volume scaling
 *   bit 5  M_RESAMPLE      32 -> fixed-point resampling
 *   bit 6  M_ORDER         64 -> order (src flipped) mode
 *   bit 7  M_UP_FILTER     128 -> upsampling filter variant
 *
 * DownFiltered/UpFiltered paths are approximated with the same
 * fixed-point resampling used for the plain Resample case;
 * exact coefficient matching can be added later without
 * changing the API.
 */

/*---------------------------------- helpers ---------------------------------*/

static inline S32 s32_from_u8(U8 b)
{
    return (S32)b - 0x80;
}

static inline S32 s32_from_s16(S16 s)
{
    return (S32)(S16)s;
}

/*---------------------------------- MSS_mixer_merge ----------------------------------*/

void AILCALL MSS_mixer_merge(void const FAR * FAR *src,
                              U32        FAR *src_fract,
                              void FAR       *src_end,
                              S32  FAR * FAR *dest,
                              void FAR       *dest_end,
                              S32  FAR       *left_val,
                              S32  FAR       *right_val,
                              S32             playback_ratio,
                              S32             scale_left,
                              S32             scale_right,
                              U32             operation)
{
    const U8   *src_ptr;
    S32        *dest_ptr;
    const U8   *src_end_ptr = (const U8 *)src_end;
    S32        *dest_end_ptr = (S32 *)dest_end;

    U32        src_fract_val;
    S32        cur_l, cur_r;

    /* Decode operation flags */
    int        dest_stereo = (operation & 0x0001);
    int        src_16      = (operation & 0x0002);
    int        use_filter  = (operation & 0x0004);
    int        src_stereo  = (operation & 0x0008);
    int        vol_scaling = (operation & 0x0010);
    int        resample    = (operation & 0x0020);
    int        up_filter   = (operation & 0x0080);

    S32        step_whole;
    S32        step_whole_plus1;
    U32        step_frac;
    S32        scale_l, scale_r;

    S32        sample_l, sample_r;

    /*---------------------------------- load initial state ----------------------*/

    src_ptr    = *(const U8 * const *)src;
    dest_ptr   = *(S32 * *)dest;
    src_fract_val = *src_fract;
    cur_l      = *left_val;
    cur_r      = *right_val;

    /*---------------------------------- build step tables ----------------------*/

    step_whole    = playback_ratio >> 16;            /* whole part                    */
    step_frac     = (U32)playback_ratio << 16;       /* fract part (16.16 fixed)      */
    step_whole_plus1 = step_whole + 1;

    if (src_stereo) {     /* stereo src advances 2 bytes per sample   */
        step_whole      <<= 1;
        step_whole_plus1 <<= 1;
    }
    if (src_16) {         /* 16-bit samples are 2 bytes each          */
        step_whole      <<= 1;
        step_whole_plus1 <<= 1;
    }

    scale_l = scale_left;
    scale_r = scale_right;

    if (vol_scaling && !src_16) {    /* incorporate 8->16 upscale into volume */
        scale_l <<= 8;
        scale_r <<= 8;
    }

    /*---------------------------------- quick exit if nothing to do --------*/

    if (src_ptr >= src_end_ptr || dest_ptr >= dest_end_ptr) {
        *src           = src_ptr;
        *dest          = dest_ptr;
        *src_fract     = src_fract_val;
        *left_val      = cur_l;
        *right_val     = cur_r;
        return;
    }

    /*---------------------------------- main merge loops ----------------------*/

    if (!resample) {
        /*----------------------- No resampling -----------------------*/

        if (!vol_scaling) {
            /*----------------------- No volume -----------------------*/

            if (src_16) {
                /*---------------- 16-bit src, no volume ----------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 16-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 3 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_l <<= 11;
                            sample_r <<= 11;
                            *dest_ptr++ += sample_l;
                            *dest_ptr++ += sample_r;
                        }
                    } else {
                        /* Stereo src, mono dest, 16-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 3 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += (sample_l + sample_r) << 11;
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 16-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_l <<= 11;
                            *dest_ptr++ += sample_l;
                            *dest_ptr++ += sample_l;
                        }
                    } else {
                        /* Mono src, mono dest, 16-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l << 11;
                        }
                    }
                }
            } else {
                /*---------------- 8-bit src, no volume -----------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 8-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++); sample_r = s32_from_u8(*src_ptr++);
                            *dest_ptr++ += sample_l << 19;
                            *dest_ptr++ += sample_r << 19;
                        }
                    } else {
                        /* Stereo src, mono dest, 8-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++); sample_r = s32_from_u8(*src_ptr++);
                            *dest_ptr++ += (sample_l + sample_r) << 19;
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 8-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr < src_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++);
                            *dest_ptr++ += sample_l << 19;
                            *dest_ptr++ += sample_l << 19;
                        }
                    } else {
                        /* Mono src, mono dest, 8-bit, no volume */
                        while (dest_ptr < dest_end_ptr && src_ptr < src_end_ptr) {
                            *dest_ptr++ += s32_from_u8(*src_ptr++) << 19;
                        }
                    }
                }
            }
        } else {
            /*----------------------- Volume scaling --------------------*/

            if (src_16) {
                /*---------------- 16-bit src, volume -----------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 16-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 3 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l * scale_l;
                            *dest_ptr++ += sample_r * scale_r;
                        }
                    } else {
                        /* Stereo src, mono dest, 16-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 3 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l * scale_l + sample_r * scale_r;
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 16-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_l *= scale_l;
                            sample_r = sample_l; sample_r *= scale_r;
                            *dest_ptr++ += sample_l;
                            *dest_ptr++ += sample_r;
                        }
                    } else {
                        /* Mono src, mono dest, 16-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l * scale_l;
                        }
                    }
                }
            } else {
                /*---------------- 8-bit src, volume --------------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 8-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++) * scale_l;
                            sample_r = s32_from_u8(*src_ptr++) * scale_r;
                            *dest_ptr++ += sample_l << 19;
                            *dest_ptr++ += sample_r << 19;
                        }
                    } else {
                        /* Stereo src, mono dest, 8-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr + 1 < src_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++) * scale_l;
                            sample_r = s32_from_u8(*src_ptr++) * scale_r;
                            *dest_ptr++ += (sample_l + sample_r) << 19;
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 8-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr < src_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++) * scale_l;
                            *dest_ptr++ += sample_l << 19;
                            sample_r = s32_from_u8(*(src_ptr - 1)) * scale_r;
                            *dest_ptr++ += sample_r << 19;
                        }
                    } else {
                        /* Mono src, mono dest, 8-bit, volume */
                        while (dest_ptr < dest_end_ptr && src_ptr < src_end_ptr) {
                            *dest_ptr++ += s32_from_u8(*src_ptr++) * scale_l;
                        }
                    }
                }
            }
        }
    } else {
        /*----------------------- Resampling -----------------------*/

        /* Maintain a 32-bit fractional accumulator.  Each iteration we
         * add step_frac (playback_ratio << 16).  If the accumulator
         * overflows past 32 bits we advance the source pointer by one
         * extra whole sample (step_whole_plus1), matching the MASM
         * sbb eax,eax / step_whole[4+eax*4] sequence. */
        U32 frac = src_fract_val;

        if (!vol_scaling) {
            /*----------------------- No volume -----------------------*/

            if (src_16) {
                /*---------------- 16-bit src, no volume ----------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 16-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_l <<= 11;
                            sample_r <<= 11;
                            *dest_ptr++ += sample_l;
                            *dest_ptr++ += sample_r;
                            if (src_ptr + 3 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {      /* overflow */
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Stereo src, mono dest, 16-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += ((sample_l + sample_r) << 11);
                            if (src_ptr + 3 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 16-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_l <<= 11;
                            *dest_ptr++ += sample_l;
                            *dest_ptr++ += sample_l;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Mono src, mono dest, 16-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l << 11;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                }
            } else {
                /*---------------- 8-bit src, no volume -----------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 8-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++);
                            sample_r = s32_from_u8(*src_ptr++);
                            *dest_ptr++ += sample_l << 19;
                            *dest_ptr++ += sample_r << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Stereo src, mono dest, 8-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++);
                            sample_r = s32_from_u8(*src_ptr++);
                            *dest_ptr++ += (sample_l + sample_r) << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 8-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++);
                            *dest_ptr++ += sample_l << 19;
                            *dest_ptr++ += sample_l << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Mono src, mono dest, 8-bit, resample */
                        while (dest_ptr < dest_end_ptr) {
                            *dest_ptr++ += s32_from_u8(*src_ptr++) << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                }
            }
        } else {
            /*----------------------- Volume scaling --------------------*/

            if (src_16) {
                /*---------------- 16-bit src, volume, resample ---------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 16-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l * scale_l;
                            *dest_ptr++ += sample_r * scale_r;
                            if (src_ptr + 3 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Stereo src, mono dest, 16-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_r = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l * scale_l + sample_r * scale_r;
                            if (src_ptr + 3 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 16-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            sample_l *= scale_l;
                            sample_r = sample_l;
                            sample_r *= scale_r;
                            *dest_ptr++ += sample_l;
                            *dest_ptr++ += sample_r;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Mono src, mono dest, 16-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_s16(*(const S16 *)src_ptr); src_ptr += 2;
                            *dest_ptr++ += sample_l * scale_l;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                }
            } else {
                /*---------------- 8-bit src, volume, resample ------------*/

                if (src_stereo) {
                    if (dest_stereo) {
                        /* Stereo src, stereo dest, 8-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++) * scale_l;
                            sample_r = s32_from_u8(*src_ptr++) * scale_r;
                            *dest_ptr++ += sample_l << 19;
                            *dest_ptr++ += sample_r << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Stereo src, mono dest, 8-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++) * scale_l;
                            sample_r = s32_from_u8(*src_ptr++) * scale_r;
                            *dest_ptr++ += (sample_l + sample_r) << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                } else {
                    /* Mono src */
                    if (dest_stereo) {
                        /* Mono src, stereo dest, 8-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            sample_l = s32_from_u8(*src_ptr++) * scale_l;
                            *dest_ptr++ += sample_l << 19;
                            sample_r = s32_from_u8(*(src_ptr - 1)) * scale_r;
                            *dest_ptr++ += sample_r << 19;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    } else {
                        /* Mono src, mono dest, 8-bit, volume, resample */
                        while (dest_ptr < dest_end_ptr) {
                            *dest_ptr++ += s32_from_u8(*src_ptr++) * scale_l;
                            if (src_ptr + 1 >= src_end_ptr) break;
                            frac += step_frac;
                            if (frac < step_frac) {
                                src_ptr += step_whole_plus1;
                            } else {
                                src_ptr += step_whole;
                            }
                        }
                    }
                }
            }
        }

        /*----------------------- update fractional position ------------*/
        src_fract_val = frac >> 16;
    }

    /*--------------------- update application state ---------------------*/

    *src           = src_ptr;
    *dest          = dest_ptr;
    *src_fract     = src_fract_val;
    *left_val      = cur_l;
    *right_val     = cur_r;
}
