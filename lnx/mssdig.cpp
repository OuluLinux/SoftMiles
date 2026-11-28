//############################################################################
//##                                                                        ##
//##  Miles Sound System                                                    ##
//##                                                                        ##
//##  mssdig.C: Digital Sound module for OpenAL Soft output               ##
//##                                                                        ##
//##  16-bit protected-mode source compatible with MSC 7.0                  ##
//##  32-bit protected-mode source compatible with MSC 9.0                  ##
//##                                                                        ##
//##  Version 1.00 of 15-Feb-95: Derived from AILSS.C V1.03                 ##
//##          1.01 of 19-Jun-95: Stereo tracks panned for mono output       ##
//##                             Use multiply/shift for 16-bit scaling      ##
//##                             Digital master volume added                ##
//##                             AIL_resume_sample() restarts driver        ##
//##          1.02 of 16-Jul-95: Win95 thread synchronization added         ##
//##          1.03 of 21-Nov-95: API brought up to DOS 3.03C level          ##
//##                             Changed synchronization methods            ##
//##          1.04 of 15-Feb-96: Fixes for optimization and multiple        ##
//##                             16 bit loads (JKR)                         ##
//##          1.05 of 11-Apr-96: Added background thread checking (JKR)     ##
//##          1.06 of 11-May-97: Added IMA ADPCM support (Serge Plagnol)    ##
//##          1.10 of 10-Jun-98: Adapted for use with new mixer, many       ##
//##                             changes (JM)                               ##
//##          1.20 of 10-May-02: Massive changes for new reverb, many       ##
//##                             functions moved to wavefile.cpp (JKR)      ##
//##                                                                        ##
//##  Author: John Miles and Jeff Roberts                                   ##
//##                                                                        ##
//############################################################################
//##                                                                        ##
//##  Copyright (C) RAD Game Tools, Inc.                                    ##
//##                                                                        ##
//##  Contact RAD Game Tools at 425-893-4300 for technical support.         ##
//##                                                                        ##
//############################################################################

#include "mss.h"
#include "imssapi.h"

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#include <AL/al.h>
#include <AL/alc.h>
#include <AL/efx.h>

// ------------------------------------------------------------------
// OpenAL device and context (global for the lifetime of the driver)
// ------------------------------------------------------------------

static ALCdevice *dig_device = NULL;
static ALCcontext *dig_context = NULL;

// ------------------------------------------------------------------
// OpenAL buffer and source for the digital driver
// ------------------------------------------------------------------

//
// Two OpenAL buffers used for streaming playback (double buffering)
//

static ALuint dig_buffers[2] = {0, 0};
static ALuint dig_source = 0;
static pthread_t dig_play_thread = 0;
static void *dig_scratch = NULL;

static void *dig_play_thread_proc(void *user);

static void SS_fill(HDIGDRIVER dig, void FAR *lpData);

//
// OpenAL EFX function pointers and state
//

typedef ALboolean (AL_APIENTRY *PFN_AL_IsAuxiliaryEffectSlot)(ALuint effectslot);
typedef void (AL_APIENTRY *PFN_AL_AuxiliaryEffectSlotI)(ALuint effectslot, ALenum param, ALint iValue);
typedef void (AL_APIENTRY *PFN_AL_AuxiliaryEffectSlotIV)(ALuint effectslot, ALenum param, const ALint *piValues);
typedef void (AL_APIENTRY *PFN_AL_AuxiliaryEffectSlotF)(ALuint effectslot, ALenum param, ALfloat flValue);
typedef void (AL_APIENTRY *PFN_AL_AuxiliaryEffectSlotFV)(ALuint effectslot, ALenum param, const ALfloat *pflValues);
typedef void (AL_APIENTRY *PFN_AL_GetAuxiliaryEffectSlotF)(ALuint effectslot, ALenum param, ALfloat *flValue);

typedef void (AL_APIENTRY *PFN_AL_GenAuxiliaryEffectSlots)(ALsizei n, ALuint *effectslots);
typedef void (AL_APIENTRY *PFN_AL_DeleteAuxiliaryEffectSlots)(ALsizei n, const ALuint *effectslots);

typedef void (AL_APIENTRY *PFN_AL_GenEffects)(ALsizei n, ALuint *effects);
typedef void (AL_APIENTRY *PFN_AL_DeleteEffects)(ALsizei n, const ALuint *effects);
typedef void (AL_APIENTRY *PFN_AL_EffectI)(ALuint effect, ALenum param, ALint iValue);
typedef void (AL_APIENTRY *PFN_AL_EffectF)(ALuint effect, ALenum param, ALfloat flValue);

static PFN_AL_IsAuxiliaryEffectSlot PFN_alIsEffectiveSlot = NULL;
static PFN_AL_AuxiliaryEffectSlotI PFN_alAuxiliaryEffectSlotI = NULL;
static PFN_AL_AuxiliaryEffectSlotIV PFN_alAuxiliaryEffectSlotIV = NULL;
static PFN_AL_AuxiliaryEffectSlotF PFN_alAuxiliaryEffectSlotF = NULL;
static PFN_AL_AuxiliaryEffectSlotFV PFN_alAuxiliaryEffectSlotFV = NULL;
static PFN_AL_GetAuxiliaryEffectSlotF PFN_alGetAuxiliaryEffectSlotF = NULL;

static PFN_AL_GenAuxiliaryEffectSlots PFN_alGenAuxiliaryEffectSlots = NULL;
static PFN_AL_DeleteAuxiliaryEffectSlots PFN_alDeleteAuxiliaryEffectSlots = NULL;

static PFN_AL_GenEffects PFN_alGenEffects = NULL;
static PFN_AL_DeleteEffects PFN_alDeleteEffects = NULL;
static PFN_AL_EffectI PFN_alEffectI = NULL;
static PFN_AL_EffectF PFN_alEffectF = NULL;

static ALuint dig_aux_slot = 0;
static ALuint dig_reverb_effect = 0;
static ALboolean dig_efx_available = AL_FALSE;

//
// Assembly-language functions
//

#define SETTAG(var,tag) AIL_memcpy(var,tag,4);

//
// Flag to disable background and foreground callbacks
//

static volatile S32 disable_callbacks = 0;


//
// Flag to keep SS_serve from reentering
//

static volatile S32 SS_servicing = 0;

//
// Primary digital driver (the one used with 3D providers and other
// future single-driver extensions)
//

extern "C"
{
HDIGDRIVER primary_digital_driver = NULL;
}

// ------------------------------------------------------------------
// DIG_closeAudio
// ------------------------------------------------------------------

void DIG_closeAudio(HDIGDRIVER dig)
{
   MSSLockedIncrement(disable_callbacks);

   dig->playing=0;
   dig->released=1;

   /* OpenAL backend will close device here */
   MSSLockedDecrement(disable_callbacks);
}

//############################################################################
//##                                                                        ##
//## Start driver-based DMA buffer playback                                 ##
//##                                                                        ##
//############################################################################

void AILCALL SS_start_DIG_driver_playback(HDIGDRIVER dig)
{
   //
   // Return if playback already active
   //

   if (dig->playing)
      {
      return;
      }

   //
   // Allocate scratch output buffer if not present
   //

   if (dig_scratch == NULL)
      {
      dig_scratch = malloc(dig->buffer_size);

      if (dig_scratch == NULL)
         {
         AIL_set_error("Could not allocate OpenAL scratch buffer.");

         dig->playing = 0;

         return;
         }
      }

   //
   // Start playback
   //

   dig->playing = 1;

   pthread_create(&dig_play_thread, NULL, dig_play_thread_proc, dig);
}

//############################################################################
//##                                                                        ##
//## Background playback thread: mix and feed OpenAL                        ##
//##                                                                        ##
//############################################################################

static void *dig_play_thread_proc(void *user)
{
   HDIGDRIVER dig = (HDIGDRIVER) user;
   S32        size = dig->buffer_size;
   ALenum     format;

   switch (dig->hw_format)
      {
      case DIG_F_STEREO_16:
         format = AL_FORMAT_STEREO16;
         break;

      case DIG_F_MONO_16:
         format = AL_FORMAT_MONO16;
         break;

      case DIG_F_STEREO_8:
         format = AL_FORMAT_STEREO8;
         break;

      default:
         format = AL_FORMAT_MONO8;
         break;
      }

   //
   // Prime the queue: fill both buffers with the initial mix and queue them
   //

   for (S32 b = 0; b < 2; b++)
      {
      SS_fill(dig, dig_scratch);

      alBufferData(dig_buffers[b],
                   format,
                   dig_scratch,
                   size,
                   dig->DMA_rate);
      }

   alSourceQueueBuffers(dig_source, 2, dig_buffers);
   alSourcePlay(dig_source);

   while (dig->playing && !dig->released)
   {
      ALint processed = 0;
      ALuint buf;
      ALenum state;

      //
      // Sleep ~half buffer duration between refills so we never starve the
      // queue; the exact amount is not critical because we react to
      // AL_BUFFERS_PROCESSED below.
      //

      usleep((size * 1000000) /
             (dig->DMA_rate * dig->channels_per_sample * dig->bytes_per_channel) / 2);

      alGetSourcei(dig_source, AL_BUFFERS_PROCESSED, &processed);

      //
      // If a buffer has finished, refill and re-queue it
      //

      while (processed > 0)
         {
         alSourceUnqueueBuffers(dig_source, 1, &buf);
         --processed;

         SS_fill(dig, dig_scratch);

         alBufferData(buf,
                      format,
                      dig_scratch,
                      size,
                      dig->DMA_rate);

         alSourceQueueBuffers(dig_source, 1, &buf);
         }

      //
      // Make sure the source is still playing (it may have stopped if the
      // queue ran dry between refills)
      //

      alGetSourcei(dig_source, AL_SOURCE_STATE, &state);

      if (state != AL_PLAYING)
         {
         alSourcePlay(dig_source);
         }
   }

   //
   // Stop playback and discard any buffers still queued
   //

   alSourceStop(dig_source);

   ALint queued = 0;
   alGetSourcei(dig_source, AL_BUFFERS_QUEUED, &queued);
   if (queued > 0)
      {
      ALuint bufs[8];
      alSourceUnqueueBuffers(dig_source, queued, bufs);
      }

   return NULL;
}

//############################################################################
//##                                                                        ##
//## Stop driver-based DMA buffer playback                                  ##
//##                                                                        ##
//############################################################################

static void SS_stop_DIG_driver_playback(HDIGDRIVER dig)
{
    if (!dig->playing)
       {
       return;
       }

    //
    // Stop playback ASAP and return all buffers
    //

    dig->playing = 0;

    if (dig_play_thread != 0)
       {
       pthread_join(dig_play_thread, NULL);
       dig_play_thread = 0;
       }

    if (dig_source != 0)
       {
       alSourceStop(dig_source);
       }

    if (dig_scratch != NULL)
       {
       free(dig_scratch);
       dig_scratch = NULL;
       }
}

//############################################################################
//##                                                                        ##
//## Fill output buffer with mixed data and/or silence                      ##
//##                                                                        ##
//############################################################################

static void SS_fill(HDIGDRIVER dig, void FAR *lpData)
{
   static S32        cnt,n;
   static HSAMPLE    S;

   U32 start_us = AIL_us_count();
   S32 current_ms = start_us/1000;

   //
   // Flush build buffer with silence
   //

   SS_flush(dig);

   //
   // Merge active samples (if any) into build buffer
   //

   cnt = 0;

   for (n = dig->n_samples,S = &dig->samples[0]; n; --n,++S)
      {
      //
      // Skip sample if stopped, finished, or not allocated
      //

      if (S->status != SMP_PLAYING)
         {
         continue;
         }

      ++cnt;

      //
      // Convert sample to 16-bit signed format and mix with
      // contents of build buffer
      //
      // Note that SS_stream_to_buffer() may invoke user callback functions
      // which may free or otherwise alter the sample being merged
      //
      // If ASI codec is in use, buffer maintenance can take place within
      // either SS_stream_to_buffer() or the ASI fetch callback
      //

      SS_stream_to_buffer(S);
      }

   //
   // Set number of active samples
   //

   dig->n_active_samples = cnt;

   //
   // Copy build buffer contents to DMA buffer
   //

   SS_copy(dig, lpData);

   //
   // keep the profiling information
   //

   U32 end_us=AIL_us_count();

   start_us=(end_us<start_us)?(end_us+(0xffffffff-start_us)):(end_us-start_us);

   dig->us_count+=start_us;
   if (dig->us_count>10000000) {
     dig->ms_count+=(dig->us_count/1000);
     dig->us_count=dig->us_count%1000;
   }
}

//############################################################################
//##                                                                        ##
//## Timer callback function to mix data into output buffers                ##
//##                                                                        ##
//############################################################################

static void SS_serve(HDIGDRIVER dig, void FAR *lpData)
{
   //
   // Return immediately if callbacks disabled or driver not actively playing
   //

   if (disable_callbacks)
      {
      return;
      }

   if (!dig->playing)
      {
      return;
      }

   //
   // Increment background count so callback functions will run in
   // background
   //

   MSSLockedIncrement(SS_servicing);

   if (SS_servicing==1)
   {
      //
      // Mix data into audio stream
      //

      SS_fill(dig, lpData);
   }

   MSSLockedDecrement(SS_servicing);
}

//############################################################################
//##                                                                        ##
//## SetTimer timer to periodically call the foreground servicing routine   ##
//##                                                                        ##
//############################################################################

extern "C" void stream_background(void); // background service for streaming

void SS_SDLAudioMix(void *userdata, unsigned char *stream, int len)
{
   HDIGDRIVER dig=primary_digital_driver;

   // Check the size of the audio stream
   if(!dig || len != dig->buffer_size)
     return;

   stream_background();

// check all the buffer status's
    SS_serve(dig, stream);
 }


//############################################################################
//##                                                                        ##
//## OpenAL EFX initialization and shutdown                                ##
//##                                                                        ##
//############################################################################

static S32 EFX_LoadFunctionPointers(void)
{
    if (!alcIsExtensionPresent(dig_device, "ALC_EXT_EFX"))
    {
        return 0;
    }

    if (!alIsExtensionPresent("AL_EXT_EFX"))
    {
        return 0;
    }

    PFN_alIsEffectiveSlot = (PFN_AL_IsAuxiliaryEffectSlot) alGetProcAddress("alIsAuxiliaryEffectSlot");
    PFN_alAuxiliaryEffectSlotI = (PFN_AL_AuxiliaryEffectSlotI) alGetProcAddress("alAuxiliaryEffectSloti");
    PFN_alAuxiliaryEffectSlotIV = (PFN_AL_AuxiliaryEffectSlotIV) alGetProcAddress("alAuxiliaryEffectSlotiv");
    PFN_alAuxiliaryEffectSlotF = (PFN_AL_AuxiliaryEffectSlotF) alGetProcAddress("alAuxiliaryEffectSlotf");
    PFN_alAuxiliaryEffectSlotFV = (PFN_AL_AuxiliaryEffectSlotFV) alGetProcAddress("alAuxiliaryEffectSlotfv");
    PFN_alGetAuxiliaryEffectSlotF = (PFN_AL_GetAuxiliaryEffectSlotF) alGetProcAddress("alGetAuxiliaryEffectSlotf");

    PFN_alGenAuxiliaryEffectSlots = (PFN_AL_GenAuxiliaryEffectSlots) alGetProcAddress("alGenAuxiliaryEffectSlots");
    PFN_alDeleteAuxiliaryEffectSlots = (PFN_AL_DeleteAuxiliaryEffectSlots) alGetProcAddress("alDeleteAuxiliaryEffectSlots");
    PFN_alGenEffects = (PFN_AL_GenEffects) alGetProcAddress("alGenEffects");
    PFN_alDeleteEffects = (PFN_AL_DeleteEffects) alGetProcAddress("alDeleteEffects");
    PFN_alEffectI = (PFN_AL_EffectI) alGetProcAddress("alEffecti");
    PFN_alEffectF = (PFN_AL_EffectF) alGetProcAddress("alEffectf");

    if (!PFN_alIsEffectiveSlot || !PFN_alAuxiliaryEffectSlotI || !PFN_alAuxiliaryEffectSlotIV ||
        !PFN_alAuxiliaryEffectSlotF || !PFN_alAuxiliaryEffectSlotFV || !PFN_alGetAuxiliaryEffectSlotF)
    {
        return 0;
    }

    if (!PFN_alGenAuxiliaryEffectSlots || !PFN_alDeleteAuxiliaryEffectSlots ||
        !PFN_alGenEffects || !PFN_alDeleteEffects || !PFN_alEffectI || !PFN_alEffectF)
    {
        return 0;
    }

    return 1;
}

static void EFX_Configure(HDIGDRIVER dig);

static S32 EFX_Initialize(HDIGDRIVER dig)
{
    if (!EFX_LoadFunctionPointers())
    {
        dig_efx_available = AL_FALSE;
        return 0;
    }

    ALenum error = alGetError();
    (void)error;

    PFN_alGenAuxiliaryEffectSlots(1, &dig_aux_slot);
    if (alGetError() != AL_NO_ERROR || dig_aux_slot == 0)
    {
        dig_efx_available = AL_FALSE;
        return 0;
    }

    PFN_alGenEffects(1, &dig_reverb_effect);
    if (alGetError() != AL_NO_ERROR || dig_reverb_effect == 0)
    {
        PFN_alDeleteAuxiliaryEffectSlots(1, &dig_aux_slot);
        dig_aux_slot = 0;
        dig_efx_available = AL_FALSE;
        return 0;
    }

    PFN_alEffectI(dig_reverb_effect, AL_EFFECT_TYPE, AL_EFFECT_REVERB);
    if (alGetError() != AL_NO_ERROR)
    {
        PFN_alDeleteEffects(1, &dig_reverb_effect);
        PFN_alDeleteAuxiliaryEffectSlots(1, &dig_aux_slot);
        dig_reverb_effect = 0;
        dig_aux_slot = 0;
        dig_efx_available = AL_FALSE;
        return 0;
    }

    PFN_alAuxiliaryEffectSlotI(dig_aux_slot, AL_EFFECTSLOT_EFFECT, (ALint)dig_reverb_effect);
    if (alGetError() != AL_NO_ERROR)
    {
        PFN_alDeleteEffects(1, &dig_reverb_effect);
        PFN_alDeleteAuxiliaryEffectSlots(1, &dig_aux_slot);
        dig_reverb_effect = 0;
        dig_aux_slot = 0;
        dig_efx_available = AL_FALSE;
        return 0;
    }

    dig_efx_available = AL_TRUE;

    if (dig != NULL)
    {
        EFX_Configure(dig);
    }

    return 1;
}

static void EFX_Configure(HDIGDRIVER dig)
{
    if (!dig_efx_available)
    {
        return;
    }

    if (dig == NULL)
    {
        return;
    }

    ALfloat decay_time = dig->reverb_time > 0.0f ? dig->reverb_time : 1.49f;
    ALfloat damping = dig->reverb_damping > 0.0f ? dig->reverb_damping : 0.5f;
    ALfloat predelay = dig->reverb_predelay > 0.0f ? dig->reverb_predelay : 0.007f;
    ALfloat gain = dig->master_wet > 0.0f ? dig->master_wet : 1.0f;

    PFN_alEffectF(dig_reverb_effect, AL_REVERB_DECAY_TIME, decay_time);
    PFN_alEffectF(dig_reverb_effect, AL_REVERB_DECAY_HFRATIO, damping);
    PFN_alEffectF(dig_reverb_effect, AL_REVERB_REFLECTIONS_DELAY, predelay);
    PFN_alEffectF(dig_reverb_effect, AL_REVERB_GAIN, gain);

    PFN_alAuxiliaryEffectSlotF(dig_aux_slot, AL_EFFECTSLOT_GAIN, gain);
}

static void EFX_Shutdown(void)
{
    if (!dig_efx_available)
    {
        return;
    }

    if (dig_reverb_effect != 0)
    {
        PFN_alDeleteEffects(1, &dig_reverb_effect);
        dig_reverb_effect = 0;
    }

    if (dig_aux_slot != 0)
    {
        PFN_alDeleteAuxiliaryEffectSlots(1, &dig_aux_slot);
        dig_aux_slot = 0;
    }

    dig_efx_available = AL_FALSE;

    PFN_alIsEffectiveSlot = NULL;
    PFN_alAuxiliaryEffectSlotI = NULL;
    PFN_alAuxiliaryEffectSlotIV = NULL;
    PFN_alAuxiliaryEffectSlotF = NULL;
    PFN_alAuxiliaryEffectSlotFV = NULL;
    PFN_alGetAuxiliaryEffectSlotF = NULL;
}

//############################################################################
//##                                                                        ##
//## Initialize Windows waveOut driver and allocate output buffers          ##
//##                                                                        ##
//############################################################################

HDIGDRIVER AILCALL AIL_API_open_digital_driver(U32 frequency, S32 bits, S32 channels, U32 flags)
{
   S32           i;
   HDIGDRIVER    dig;

   //
   // Allocate memory for DIG_DRIVER structure
   //

dig = (HDIGDRIVER) AIL_mem_alloc_lock(sizeof(struct _DIG_DRIVER));

    if (dig == NULL)
       {
       AIL_set_error("Could not allocate memory for driver descriptor.");

       return NULL;
       }

    //
    // OpenAL device and context setup (initialize once per process)
    //

    if (dig_device == NULL)
       {
       dig_device = alcOpenDevice(NULL);

       if (dig_device == NULL)
          {
          AIL_set_error("Could not open OpenAL device.");

          AIL_mem_free_lock(dig);

          return NULL;
          }

       dig_context = alcCreateContext(dig_device, NULL);

       if (dig_context == NULL)
          {
          AIL_set_error("Could not create OpenAL context.");

          alcCloseDevice(dig_device);
          dig_device = NULL;

          AIL_mem_free_lock(dig);

          return NULL;
          }

alcMakeContextCurrent(dig_context);

        // Create two OpenAL buffers for double-buffered streaming
        alGenBuffers(2, dig_buffers);
        alGenSources(1, &dig_source);

        //
        // Initialize EFX auxiliary effect resources if available
        //
        EFX_Initialize(dig);

        //
        // Attach EFX auxiliary effect slot to the source if EFX is available
        //
        if (dig_efx_available)
        {
            alSource3i(dig_source, AL_AUXILIARY_SEND_FILTER, (ALint)dig_aux_slot, 0, AL_FILTER_NULL);
        }
        }

    // OpenAL device and context are active
    

   //
   // Explicitly initialize all DIG_DRIVER fields to NULL/0
   //

   AIL_memset(dig,
          0,
          sizeof(*dig));

   SETTAG(dig->tag,"HDIG");

   //
   // Set buffer size (OpenAL backend will configure actual device)
   // Estimate: ~50ms buffer at given frequency/channels/bits
   //

    dig->buffer_size = frequency * channels * (bits / 8) / 20;

    if (dig->buffer_size < 512)
       dig->buffer_size = 512;

   //
   // Init miscellaneous buffer variables
   //

   dig->playing          = 0;
   dig->released         = 0;
   dig->quiet            = 0;

   //
   // Set sample rate and size values and calling params
   //

   dig->DMA_rate            = frequency;
   dig->channels_per_sample = channels;
   dig->bytes_per_channel   = bits / 8;

   if (dig->bytes_per_channel == 1)
      {
      dig->hw_mode_flags = 0;

      if (dig->channels_per_sample == 1)
         {
         dig->hw_format = DIG_F_MONO_8;
         }
      else
         {
         dig->hw_format = DIG_F_STEREO_8;
         }
      }
   else
      {
      dig->hw_mode_flags = DIG_PCM_SIGN;

      if (dig->channels_per_sample == 1)
         {
         dig->hw_format = DIG_F_MONO_16;
         }
      else
         {
         dig->hw_format = DIG_F_STEREO_16;
         }
      }

   //
   // Exact buffer size is already known
   //

   dig->channels_per_buffer = dig->buffer_size / dig->bytes_per_channel;

   dig->samples_per_buffer = dig->channels_per_buffer / dig->channels_per_sample;

   //
   // Allocate build buffer
   //

   dig->build_size = sizeof(S32) * dig->channels_per_buffer;

   dig->build_buffer = (S32 FAR *) AIL_mem_alloc_lock(dig->build_size);

   if (dig->build_buffer == NULL)
      {
      AIL_set_error("Could not allocate build buffer.");

      DIG_closeAudio(dig);
      AIL_mem_free_lock(dig);

      return NULL;
      }

   if (AIL_allocate_reverb_buffers( dig ) == 0 )
   {
      AIL_set_error("Could not allocate reverb build buffer.");

      DIG_closeAudio(dig);
      AIL_mem_free_lock(dig->build_buffer);
      AIL_mem_free_lock(dig);

      return NULL;
   }

   //
   // Allocate physical SAMPLE structures for driver
   //

   dig->n_samples        = AIL_get_preference(DIG_MIXER_CHANNELS);
   dig->n_active_samples = 0;

   dig->master_volume    = 1.0F;
   dig->master_dry       = 1.0F;
   dig->master_wet       = 1.0F;

   dig->samples = (HSAMPLE) AIL_mem_alloc_lock(sizeof(struct _SAMPLE) * dig->n_samples);

   if (dig->samples == NULL)
      {
      AIL_set_error("Could not allocate SAMPLE structures.");

      AIL_mem_free_lock(dig->build_buffer);
      AIL_mem_free_lock(dig->reverb_build_buffer);
      DIG_closeAudio(dig);
      AIL_mem_free_lock(dig);

      return NULL;
      }

   for (i=0; i < dig->n_samples; i++)
      {
      AIL_memset(&dig->samples[i],
                  0,
                  sizeof(struct _SAMPLE));

      SETTAG(dig->samples[i].tag,"HSAM");

      dig->samples[i].status = SMP_FREE;
      dig->samples[i].driver = dig;
      }

   //
   // Link HDIGDRIVER into chain used by timers
   //

   AIL_primary_digital_driver(dig);

   //
   // Init driver pipeline stages
   //

   for (i=0; i < N_DIGDRV_STAGES; i++)
      {
      dig->pipeline[i].active = 0;
      }

   //
   // Select default mixer flush/copy providers
   //

   HPROVIDER HP;

   RIB_enumerate_providers("MSS mixer services",
                            NULL,
                           &HP);

   AIL_set_digital_driver_processor(dig,
                                    DP_DEFAULT_FILTER,
                                    0);

   AIL_set_digital_driver_processor(dig,
                                    DP_DEFAULT_MERGE,
                                    HP);

   AIL_set_digital_driver_processor(dig,
                                    DP_FLUSH,
                                    HP);

   AIL_set_digital_driver_processor(dig,
                                    DP_COPY,
                                    HP);

   //
   // Return normally
   //

   return dig;
}

//############################################################################
//##                                                                        ##
//## Shut down Windows waveOut driver and free output buffers               ##
//##                                                                        ##
//############################################################################

void AILCALL AIL_API_close_digital_driver(HDIGDRIVER dig)
{
   S32        i;

   if (dig == NULL)
      {
      return;
      }

   AILSTRM_shutdown(dig);

   MSSLockedIncrement( SS_servicing );

   //
   // Disable callback processing
   //

   MSSLockedIncrement(disable_callbacks);

   //
   // Stop playback
   //

   if (!dig->released)
     SS_stop_DIG_driver_playback(dig);

   //
   // Release any open sample handles (to ensure that pipeline resources
   // are deallocated properly)
   //

   for (i=0; i < dig->n_samples; i++)
      {
      if (dig->samples[i].status != SMP_FREE)
         {
         AIL_release_sample_handle(&dig->samples[i]);
         }
      }


   //
   // Release any filters associated with this driver
   //

   FLT_disconnect_driver(dig);

   //
   // Unlink from foreground service chain
   //

   AIL_primary_digital_driver(NULL);

   //
   // Clean up EFX auxiliary effect resources if available
   //
   if (dig_efx_available)
   {
      alSourceStop(dig_source);
      alDeleteSources(1, &dig_source);
      dig_source = 0;
      
      PFN_alDeleteEffects(1, &dig_reverb_effect);
      dig_reverb_effect = 0;
      
      PFN_alDeleteAuxiliaryEffectSlots(1, &dig_aux_slot);
      dig_aux_slot = 0;
      
      dig_efx_available = AL_FALSE;
    }

    //
    // OpenAL cleanup
    //

    if (dig_source != 0)
       {
       alSourceStop(dig_source);
       alDeleteSources(1, &dig_source);
       dig_source = 0;
       }

    if (dig_buffers[0] != 0 || dig_buffers[1] != 0)
       {
       alDeleteBuffers(2, dig_buffers);
       dig_buffers[0] = 0;
       dig_buffers[1] = 0;
       }

    if (dig_context != NULL)
       {
       alcMakeContextCurrent(NULL);
       alcDestroyContext(dig_context);
       dig_context = NULL;
       }

    if (dig_device != NULL)
       {
       alcCloseDevice(dig_device);
       dig_device = NULL;
       }

    //
    // Close driver and free resources
    //

    AIL_mem_free_lock((void FAR *) dig->samples);
    AIL_mem_free_lock((void FAR *) dig->build_buffer);
    AIL_mem_free_lock((void FAR *) dig->reverb_build_buffer);

    MSSLockedDecrement( SS_servicing );

    MSSLockedDecrement(disable_callbacks);

    AIL_mem_free_lock(dig);
    // Close driver and free resources
    //

   AIL_mem_free_lock((void FAR *) dig->samples);
   AIL_mem_free_lock((void FAR *) dig->build_buffer);
   AIL_mem_free_lock((void FAR *) dig->reverb_build_buffer);

   MSSLockedDecrement( SS_servicing );

   MSSLockedDecrement(disable_callbacks);

   AIL_mem_free_lock(dig);
}

//############################################################################
//##                                                                        ##
//## Temporarily release the Windows HWAVEOUT device                        ##
//##                                                                        ##
//############################################################################

S32 AILCALL AIL_API_digital_handle_release(HDIGDRIVER dig)
{
   if (dig == NULL)
      {
      dig = primary_digital_driver;
      }

   if (dig == NULL)
      {
      return(0);
      }

   if (dig->released)
     return(1);

   //
   // Disable callback processing
   //

   MSSLockedIncrement(disable_callbacks);

   //
   // Stop playback
   //

   SS_stop_DIG_driver_playback(dig);

   //
   // Close driver
   //

   dig->playing=0;

   dig->released=1;

   MSSLockedDecrement(disable_callbacks);

   return(1);
}

//############################################################################
//##                                                                        ##
//## Reacquire the Windows HWAVEOUT device                                  ##
//##                                                                        ##
//############################################################################

S32 AILCALL AIL_API_digital_handle_reacquire(HDIGDRIVER dig)
{
   S32 i;
   S32 playing=0;

   if (dig == NULL)
      {
      dig = primary_digital_driver;
      }

   if (dig == NULL)
      {
      return(0);
      }

   if (!dig->released)
     return(1);

   //
   // Disable callback processing
   // 

   MSSLockedIncrement(disable_callbacks);

   dig->released=0;

   if (playing)
     SS_start_DIG_driver_playback(dig);

   dig->released=0;

   MSSLockedDecrement(disable_callbacks);

   return(1);
}

//############################################################################
//##                                                                        ##
//## Externally-callable service function for foreground timer              ##
//##                                                                        ##
//############################################################################

void AILCALL AIL_API_serve()
{
}


//############################################################################
//##                                                                        ##
//## Get digital driver configuration                                       ##
//##                                                                        ##
//############################################################################

void     AILCALL AIL_API_digital_configuration     (HDIGDRIVER dig, //)
                                            S32    FAR*rate,
                                            S32    FAR*format,
                                            char   FAR*config)
{
   if (dig==NULL)
     return;

   if (rate != NULL)
      {
      *rate = dig->DMA_rate;
      }

   if (format != NULL)
      {
      *format = dig->hw_format;
      }
    if (config != NULL)
       {
      *config = '\0';
      }
}

S32 AILCALL AIL_API_digital_latency(HDIGDRIVER dig)
{
printf("FIXME: AIL_API_digital_latency\n");
  return(0);
}

