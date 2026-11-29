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
#include <time.h>
#include <sys/time.h>
#include <stdarg.h>
#include <stdio.h>

/*############################################################################
##                                                                          ##
##  Remaining Service Wrappers                                                          ##
##                                                                          ##
##  Bare AIL_* symbols without AIL_API_* counterparts get minimal stubs or       ##
##  thin delegations to the closest AIL_API_* implementation.                    ##
##                                                                          ##
###########################################################################*/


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
   return AIL_API_sample_loop_count(S);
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

/*############################################################################
##                                                                          ##
##  General services                                                        ##
##                                                                          ##
############################################################################*/

S32     AILCALL AIL_startup(void)
{
   AIL_API_startup();
   return 0;
}

void    AILCALL AIL_shutdown(void)
{
   AIL_API_shutdown();
}

S32     AILCALL AIL_set_preference(U32 number, S32 value)
{
   return AIL_API_set_preference(number, value);
}

C8 FAR * AILCALL AIL_last_error(void)
{
   return AIL_API_last_error();
}

void    AILCALL AIL_set_error(C8 const FAR * error_msg)
{
   AIL_API_set_error(error_msg);
}

/*############################################################################
##                                                                          ##
##  Delay and background                                                    ##
##                                                                          ##
############################################################################*/

void    AILCALL AIL_delay(S32 intervals)
{
   AIL_API_delay(intervals);
}

S32     AILCALL AIL_background(void)
{
   return AIL_API_background();
}

/*############################################################################
##                                                                          ##
##  Timer management                                                        ##
##                                                                          ##
############################################################################*/

HTIMER  AILCALL AIL_register_timer(AILTIMERCB fn)
{
   return AIL_API_register_timer(fn);
}

U32     AILCALL AIL_set_timer_user(HTIMER timer, U32 user_data)
{
   return AIL_API_set_timer_user(timer, user_data);
}

void    AILCALL AIL_set_timer_period(HTIMER timer, U32 period)
{
   AIL_API_set_timer_period(timer, period);
}

void    AILCALL AIL_set_timer_frequency(HTIMER timer, U32 frequency)
{
   AIL_API_set_timer_frequency(timer, frequency);
}

void    AILCALL AIL_set_timer_divisor(HTIMER timer, U32 divisor)
{
   AIL_API_set_timer_divisor(timer, divisor);
}

/*############################################################################
##                                                                          ##
##  Window and digital driver                                               ##
##                                                                          ##
############################################################################*/

HDIGDRIVER AILCALL AIL_open_digital_driver(U32 frequency, S32 bits, S32 channels, U32 flags)
{
   return AIL_API_open_digital_driver(frequency, bits, channels, flags);
}

void    AILCALL AIL_close_digital_driver(HDIGDRIVER dig)
{
   AIL_API_close_digital_driver(dig);
}

S32     AILCALL AIL_digital_handle_release(HDIGDRIVER drvr)
{
   return AIL_API_digital_handle_release(drvr);
}

S32     AILCALL    AIL_digital_handle_reacquire(HDIGDRIVER drvr)
{
   return AIL_API_digital_handle_reacquire(drvr);
}

/*############################################################################
 ##                                                                          ##
 ##  Sample Management                                                       ##
 ##                                                                          ##
 ############################################################################*/

HSAMPLE AILCALL AIL_allocate_sample_handle(HDIGDRIVER dig)
{
   return AIL_API_allocate_sample_handle(dig);
}

HSAMPLE AILCALL AIL_allocate_file_sample(HDIGDRIVER dig, void const FAR *file_image, S32 block)
{
   return AIL_API_allocate_file_sample(dig, file_image, block);
}

void    AILCALL AIL_release_sample_handle(HSAMPLE S)
{
   AIL_API_release_sample_handle(S);
}

void    AILCALL AIL_init_sample(HSAMPLE S)
{
   AIL_API_init_sample(S);
}

S32     AILCALL AIL_set_sample_file(HSAMPLE S, void const FAR *file_image, S32 block)
{
   return AIL_API_set_sample_file(S, file_image, block);
}

S32     AILCALL AIL_set_named_sample_file(HSAMPLE S, C8 const FAR *file_type_suffix, void const FAR *file_image, S32 file_size, S32 block)
{
   return AIL_API_set_named_sample_file(S, file_type_suffix, file_image, file_size, block);
}

HPROVIDER AILCALL AIL_set_sample_processor(HSAMPLE S, SAMPLESTAGE pipeline_stage, HPROVIDER provider)
{
   return AIL_API_set_sample_processor(S, pipeline_stage, provider);
}

HPROVIDER AILCALL AIL_set_digital_driver_processor(HDIGDRIVER dig, DIGDRVSTAGE pipeline_stage, HPROVIDER provider)
{
   return AIL_API_set_digital_driver_processor(dig, pipeline_stage, provider);
}

void    AILCALL AIL_set_sample_adpcm_block_size(HSAMPLE S, U32 blocksize)
{
   AIL_API_set_sample_adpcm_block_size(S, blocksize);
}

void    AILCALL AIL_set_sample_address(HSAMPLE S, void const FAR *start, U32 len)
{
   AIL_API_set_sample_address(S, start, len);
}

void    AILCALL AIL_set_sample_type(HSAMPLE S, S32 format, U32 flags)
{
   AIL_API_set_sample_type(S, format, flags);
}

void    AILCALL AIL_start_sample(HSAMPLE S)
{
   AIL_API_start_sample(S);
}

void    AILCALL AIL_stop_sample(HSAMPLE S)
{
   AIL_API_stop_sample(S);
}

void    AILCALL AIL_resume_sample(HSAMPLE S)
{
   AIL_API_resume_sample(S);
}

void    AILCALL AIL_end_sample(HSAMPLE S)
{
   AIL_API_end_sample(S);
}

void    AILCALL AIL_set_sample_playback_rate(HSAMPLE S, S32 playback_rate)
{
   AIL_API_set_sample_playback_rate(S, playback_rate);
}

void    AILCALL AIL_set_sample_volume_pan(HSAMPLE S, F32 volume, F32 pan)
{
   AIL_API_set_sample_volume_pan(S, volume, pan);
}

void    AILCALL AIL_set_sample_volume_levels(HSAMPLE S, F32 left, F32 right)
{
   AIL_API_set_sample_volume_levels(S, left, right);
}

void    AILCALL AIL_set_sample_reverb_levels(HSAMPLE S, F32 dry, F32 wet)
{
   AIL_API_set_sample_reverb_levels(S, dry, wet);
}

void    AILCALL AIL_set_sample_low_pass_cut_off(HSAMPLE S, F32 cut_off)
{
   AIL_API_set_sample_low_pass_cut_off(S, cut_off);
}

S32     AILCALL AIL_sample_buffer_ready(HSAMPLE S)
{
   return AIL_API_sample_buffer_ready(S);
}

void    AILCALL AIL_load_sample_buffer(HSAMPLE S, U32 buff_num, void const FAR *buffer, U32 len)
{
   AIL_API_load_sample_buffer(S, buff_num, buffer, len);
}

S32     AILCALL AIL_sample_buffer_info(HSAMPLE S, U32 FAR *pos0, U32 FAR *len0, U32 FAR *pos1, U32 FAR *len1)
{
   return AIL_API_sample_buffer_info(S, pos0, len0, pos1, len1);
}

U32     AILCALL AIL_sample_granularity(HSAMPLE S)
{
   return AIL_API_sample_granularity(S);
}

void    AILCALL AIL_set_sample_position(HSAMPLE S, U32 pos)
{
   AIL_API_set_sample_position(S, pos);
}

U32     AILCALL AIL_sample_position(HSAMPLE S)
{
   return AIL_API_sample_position(S);
}

AILSAMPLECB AILCALL AIL_register_SOB_callback(HSAMPLE S, AILSAMPLECB SOB)
{
   return AIL_API_register_SOB_callback(S, SOB);
}

AILSAMPLECB AILCALL AIL_register_EOB_callback(HSAMPLE S, AILSAMPLECB EOB)
{
   return AIL_API_register_EOB_callback(S, EOB);
}

AILSAMPLECB AILCALL AIL_register_EOS_callback(HSAMPLE S, AILSAMPLECB EOS)
{
   return AIL_API_register_EOS_callback(S, EOS);
}

AILSAMPLECB AILCALL AIL_register_EOF_callback(HSAMPLE S, AILSAMPLECB EOFILE)
{
   return AIL_API_register_EOF_callback(S, EOFILE);
}

void    AILCALL AIL_set_sample_user_data(HSAMPLE S, U32 index, S32 value)
{
   AIL_API_set_sample_user_data(S, index, value);
}

S32     AILCALL AIL_sample_user_data(HSAMPLE S, U32 index)
{
   return AIL_API_sample_user_data(S, index);
}

S32     AILCALL AIL_active_sample_count(HDIGDRIVER dig)
{
   return AIL_API_active_sample_count(dig);
}

void    AILCALL AIL_digital_configuration(HDIGDRIVER dig, S32 FAR *rate, S32 FAR *format, char FAR *string)
{
   AIL_API_digital_configuration(dig, rate, format, string);
}

void    AILCALL AIL_set_direct_buffer_control(HSAMPLE S)
{
   (void)S;
}

void    AILCALL AIL_get_DirectSound_info(HSAMPLE S, void *lplpDS, void *lplpDSB)
{
   (void)S;
   (void)lplpDS;
   (void)lplpDSB;
}

S32     AILCALL AIL_minimum_sample_buffer_size(HDIGDRIVER dig, S32 playback_rate, S32 format)
{
   return AIL_API_minimum_sample_buffer_size(dig, playback_rate, format);
}

/*############################################################################
 ##                                                                          ##
 ##  High-level streaming services                                           ##
 ##                                                                          ##
 ##  Bare AIL_* wrappers forwarding to the AIL_API_* implementations in      ##
 ##  shared/mssstrm.cpp.                                                     ##
 ##                                                                          ##
 ############################################################################*/

HSTREAM AILCALL AIL_open_stream(HDIGDRIVER dig, char const FAR *filename, S32 stream_mem)
{
   return AIL_API_open_stream(dig, filename, stream_mem);
}

void    AILCALL AIL_close_stream(HSTREAM stream)
{
   AIL_API_close_stream(stream);
}

S32     AILCALL AIL_stream_status(HSTREAM stream)
{
   return AIL_API_stream_status(stream);
}

S32     AILCALL AIL_service_stream(HSTREAM stream, S32 fillup)
{
   return AIL_API_service_stream(stream, fillup);
}

void    AILCALL AIL_set_stream_position(HSTREAM stream, S32 offset)
{
   AIL_API_set_stream_position(stream, offset);
}

S32     AILCALL AIL_stream_position(HSTREAM stream)
{
   return AIL_API_stream_position(stream);
}

void    AILCALL AIL_start_stream(HSTREAM stream)
{
   AIL_API_start_stream(stream);
}

void    AILCALL AIL_pause_stream(HSTREAM stream, S32 onoff)
{
   AIL_API_pause_stream(stream, onoff);
}

void    AILCALL AIL_set_stream_volume_pan(HSTREAM stream, F32 volume, F32 pan)
{
   AIL_API_set_stream_volume_pan(stream, volume, pan);
}

void    AILCALL AIL_set_stream_volume_levels(HSTREAM stream, F32 left_level, F32 right_level)
{
   AIL_API_set_stream_volume_levels(stream, left_level, right_level);
}

void    AILCALL AIL_set_stream_reverb_levels(HSTREAM stream, F32 dry_level, F32 wet_level)
{
   AIL_API_set_stream_reverb_levels(stream, dry_level, wet_level);
}

void    AILCALL AIL_set_stream_low_pass_cut_off(HSTREAM stream, F32 cut_off)
{
   AIL_API_set_stream_low_pass_cut_off(stream, cut_off);
}

void    AILCALL AIL_set_stream_playback_rate(HSTREAM stream, S32 rate)
{
   AIL_API_set_stream_playback_rate(stream, rate);
}

S32     AILCALL AIL_stream_playback_rate(HSTREAM stream)
{
   return AIL_API_stream_playback_rate(stream);
}

void    AILCALL AIL_set_stream_loop_count(HSTREAM stream, S32 count)
{
   AIL_API_set_stream_loop_count(stream, count);
}

void    AILCALL AIL_set_stream_loop_block(HSTREAM stream, S32 loop_start_offset, S32 loop_end_offset)
{
   AIL_API_set_stream_loop_block(stream, loop_start_offset, loop_end_offset);
}

S32     AILCALL AIL_stream_loop_count(HSTREAM stream)
{
   return AIL_API_stream_loop_count(stream);
}

void    AILCALL AIL_stream_info(HSTREAM stream, S32 FAR *datarate, S32 FAR *sndtype, S32 FAR *length, S32 FAR *memory)
{
   AIL_API_stream_info(stream, datarate, sndtype, length, memory);
}

AILSTREAMCB AILCALL AIL_register_stream_callback(HSTREAM stream, AILSTREAMCB callback)
{
   return AIL_API_register_stream_callback(stream, callback);
}

void    AILCALL AIL_set_stream_user_data(HSTREAM stream, U32 index, S32 value)
{
   AIL_API_set_stream_user_data(stream, index, value);
}

S32     AILCALL AIL_stream_user_data(HSTREAM stream, U32 index)
{
   return AIL_API_stream_user_data(stream, index);
}

void    AILCALL AIL_auto_service_stream(HSTREAM stream, S32 onoff)
{
   AIL_API_auto_service_stream(stream, onoff);
}

void    AILCALL AIL_stream_ms_position(HSTREAM stream, S32 FAR *total_milliseconds, S32 FAR *current_milliseconds)
{
   AIL_API_stream_ms_position(stream, total_milliseconds, current_milliseconds);
}

void    AILCALL AIL_set_stream_ms_position(HSTREAM stream, S32 milliseconds)
{
   AIL_API_set_stream_ms_position(stream, milliseconds);
}

/*############################################################################
 ##                                                                          ##
 ##  Sample Management End                                                   ##
 ##                                                                          ##
 ############################################################################*/

/*############################################################################
 ##                                                                          ##
 ##  Sequence Services                                                        ##
 ##                                                                          ##
 ############################################################################*/

HSEQUENCE AILCALL AIL_allocate_sequence_handle(HMDIDRIVER mdi)
{
   return AIL_API_allocate_sequence_handle(mdi);
}

void AILCALL AIL_release_sequence_handle(HSEQUENCE S)
{
   AIL_API_release_sequence_handle(S);
}

S32 AILCALL AIL_init_sequence(HSEQUENCE S, void const FAR *start, S32 sequence_num)
{
   return AIL_API_init_sequence(S, start, sequence_num);
}

void AILCALL AIL_start_sequence(HSEQUENCE S)
{
   AIL_API_start_sequence(S);
}

void AILCALL AIL_stop_sequence(HSEQUENCE S)
{
   AIL_API_stop_sequence(S);
}

void AILCALL AIL_resume_sequence(HSEQUENCE S)
{
   AIL_API_resume_sequence(S);
}

void AILCALL AIL_end_sequence(HSEQUENCE S)
{
   AIL_API_end_sequence(S);
}

void AILCALL AIL_set_sequence_tempo(HSEQUENCE S, S32 tempo, S32 milliseconds)
{
   AIL_API_set_sequence_tempo(S, tempo, milliseconds);
}

void AILCALL AIL_set_sequence_volume(HSEQUENCE S, S32 volume, S32 milliseconds)
{
   AIL_API_set_sequence_volume(S, volume, milliseconds);
}

void AILCALL AIL_set_sequence_loop_count(HSEQUENCE S, S32 loop_count)
{
   AIL_API_set_sequence_loop_count(S, loop_count);
}

U32 AILCALL AIL_sequence_status(HSEQUENCE S)
{
   return AIL_API_sequence_status(S);
}

S32 AILCALL AIL_sequence_tempo(HSEQUENCE S)
{
   return AIL_API_sequence_tempo(S);
}

S32 AILCALL AIL_sequence_volume(HSEQUENCE S)
{
   return AIL_API_sequence_volume(S);
}

S32 AILCALL AIL_sequence_loop_count(HSEQUENCE S)
{
   return AIL_API_sequence_loop_count(S);
}

void AILCALL AIL_sequence_position(HSEQUENCE S, S32 FAR *beat, S32 FAR *measure)
{
   AIL_API_sequence_position(S, beat, measure);
}

void AILCALL AIL_branch_index(HSEQUENCE S, U32 marker)
{
   AIL_API_branch_index(S, marker);
}

AILSEQUENCECB AILCALL AIL_register_sequence_callback(HSEQUENCE S, AILSEQUENCECB callback)
{
   return AIL_API_register_sequence_callback(S, callback);
}

AILTIMBRECB AILCALL AIL_register_timbre_callback(HMDIDRIVER mdi, AILTIMBRECB callback)
{
   return AIL_API_register_timbre_callback(mdi, callback);
}

AILEVENTCB AILCALL AIL_register_event_callback(HMDIDRIVER mdi, AILEVENTCB callback)
{
   return AIL_API_register_event_callback(mdi, callback);
}

void AILCALL AIL_set_sequence_user_data(HSEQUENCE S, U32 index, S32 value)
{
   AIL_API_set_sequence_user_data(S, index, value);
}

S32 AILCALL AIL_sequence_user_data(HSEQUENCE S, U32 index)
{
   return AIL_API_sequence_user_data(S, index);
}

S32 AILCALL AIL_lock_channel(HMDIDRIVER mdi)
{
   return AIL_API_lock_channel(mdi);
}

void AILCALL AIL_release_channel(HMDIDRIVER mdi, S32 channel)
{
   AIL_API_release_channel(mdi, channel);
}

void AILCALL AIL_map_sequence_channel(HSEQUENCE S, S32 seq_channel, S32 new_channel)
{
   AIL_API_map_sequence_channel(S, seq_channel, new_channel);
}

void AILCALL AIL_set_sequence_ms_position(HSEQUENCE S, S32 milliseconds)
{
   AIL_API_set_sequence_ms_position(S, milliseconds);
}

void AILCALL AIL_sequence_ms_position(HSEQUENCE S, S32 FAR *total_milliseconds, S32 FAR *current_milliseconds)
{
   AIL_API_sequence_ms_position(S, total_milliseconds, current_milliseconds);
}

/*############################################################################
 ##                                                                          ##
 ##  DirectMusic / DLS Services                                                ##
 ##                                                                          ##
 ############################################################################*/

HDLSDEVICE AILCALL AIL_DLS_open(HMDIDRIVER mdi, HDIGDRIVER dig, char const FAR * libname,
                                U32 flags, U32 rate, S32 bits, S32 channels)
{
   return AIL_API_DLS_open(mdi, dig, libname, flags, rate, bits, channels);
}

void AILCALL AIL_DLS_close(HDLSDEVICE dls, U32 flags)
{
   AIL_API_DLS_close(dls, flags);
}

HDLSFILEID AILCALL AIL_DLS_load_memory(HDLSDEVICE dls, void const FAR * memfile, U32 flags)
{
   return AIL_API_DLS_load_memory(dls, memfile, flags);
}

void AILCALL AIL_DLS_unload(HDLSDEVICE dls, HDLSFILEID dlsid)
{
   AIL_API_DLS_unload(dls, dlsid);
}

void AILCALL AIL_DLS_set_reverb_levels(HDLSDEVICE dls, F32 dry_level, F32 wet_level)
{
   AIL_API_DLS_set_reverb_levels(dls, dry_level, wet_level);
}

S32 AILCALL AIL_extract_DLS(void const FAR * source_image, U32 source_size,
                            void FAR * FAR *XMI_output_data, U32 FAR *XMI_output_size,
                            void FAR * FAR *DLS_output_data, U32 FAR *DLS_output_size,
                            AILLENGTHYCB callback)
{
   return AIL_API_extract_DLS(source_image, source_size, XMI_output_data, XMI_output_size,
                              DLS_output_data, DLS_output_size, callback);
}

/*############################################################################
 ##                                                                          ##
 ##  Quick Integration Services                                                ##
 ##                                                                          ##
 ############################################################################*/

HAUDIO AILCALL AIL_quick_load(char const FAR * filename)
{
   return AIL_API_quick_load(filename);
}

HAUDIO AILCALL AIL_quick_load_mem(void const FAR * mem, U32 size)
{
   return AIL_API_quick_load_mem(mem, size);
}

void AILCALL AIL_quick_unload(HAUDIO audio)
{
   AIL_API_quick_unload(audio);
}

S32 AILCALL AIL_quick_play(HAUDIO audio, U32 loop_count)
{
   return AIL_API_quick_play(audio, loop_count);
}

void AILCALL AIL_quick_halt(HAUDIO audio)
{
   AIL_API_quick_halt(audio);
}

S32 AILCALL AIL_quick_status(HAUDIO audio)
{
   return AIL_API_quick_status(audio);
}

/*############################################################################
 ##                                                                          ##
 ##  Digital Services                                                          ##
 ##                                                                          ##
 ############################################################################*/

HDIGDRIVER AILCALL AIL_primary_digital_driver(HDIGDRIVER new_primary)
{
   extern HDIGDRIVER primary_digital_driver;
   if (new_primary)
      primary_digital_driver = new_primary;
   return primary_digital_driver;
}

S32 AILCALL AIL_process_digital_audio(void FAR * dest_buffer, S32 dest_buffer_size,
                                      U32 dest_rate, U32 dest_format, S32 num_srcs,
                                      AILMIXINFO FAR * src)
{
   return AIL_API_process_digital_audio(dest_buffer, dest_buffer_size, dest_rate,
                                       dest_format, num_srcs, src);
}

S32 AILCALL AIL_size_processed_digital_audio(U32 dest_rate, U32 dest_format,
                                              S32 num_srcs, AILMIXINFO const FAR * src)
{
   return AIL_API_size_processed_digital_audio(dest_rate, dest_format, num_srcs, src);
}

S32 AILCALL AIL_compress_ADPCM(AILSOUNDINFO const FAR * info, void FAR * FAR * outdata,
                               U32 FAR * outsize)
{
   return AIL_API_compress_ADPCM(info, outdata, outsize);
}

/*############################################################################
 ##                                                                          ##
 ##  Redbook Services                                                          ##
 ##                                                                          ##
 ############################################################################*/

U32 AILCALL AIL_redbook_status(HREDBOOK hand)
{
   return AIL_API_redbook_status(hand);
}

F32 AILCALL AIL_redbook_volume_level(HREDBOOK hand)
{
   return AIL_API_redbook_volume_level(hand);
}

/*############################################################################
 ##                                                                          ##
 ##  File Services                                                             ##
 ##                                                                          ##
 ############################################################################*/

S32 AILCALL AIL_file_error(void)
{
   return AIL_API_file_error();
}

S32 AILCALL AIL_file_size(char const FAR * filename)
{
   return AIL_API_file_size(filename);
}

void FAR * AILCALL AIL_file_read(char const FAR * filename, void FAR * dest)
{
   return AIL_API_file_read(filename, dest);
}

S32 AILCALL AIL_file_type(void const FAR * data, U32 size)
{
   return AIL_API_file_type(data, size);
}

S32 AILCALL AIL_find_DLS(void const FAR * data, U32 size,
                         void FAR * FAR * xmi, U32 FAR * xmisize,
                         void FAR * FAR * dls, U32 FAR * dlssize)
{
   return AIL_API_find_DLS(data, size, xmi, xmisize, dls, dlssize);
}

/*############################################################################
 ##                                                                          ##
 ##  Filter Services                                                           ##
 ##                                                                          ##
 ############################################################################*/

HDRIVERSTATE AILCALL AIL_open_filter(HPROVIDER lib, HDIGDRIVER dig)
{
   return AIL_API_open_filter(lib, dig);
}

void AILCALL AIL_close_filter(HDRIVERSTATE filter)
{
   AIL_API_close_filter(filter);
}

void AILCALL AIL_close_input(HDIGINPUT dig)
{
   AIL_API_close_input(dig);
}

/*############################################################################
 ##                                                                          ##
 ##  XMIDI Services                                                            ##
 ##                                                                          ##
 ############################################################################*/

HMDIDRIVER AILCALL AIL_open_XMIDI_driver(U32 flags)
{
   return AIL_API_open_XMIDI_driver(flags);
}

void AILCALL AIL_close_XMIDI_driver(HMDIDRIVER mdi)
{
   AIL_API_close_XMIDI_driver(mdi);
}

S32 AILCALL AIL_MIDI_to_XMI(void const FAR * MIDI, U32 MIDI_size,
                            void FAR * FAR *XMIDI, U32 FAR * XMIDI_size, S32 flags)
{
   return AIL_API_MIDI_to_XMI(MIDI, MIDI_size, XMIDI, XMIDI_size, flags);
}

/*############################################################################
 ##                                                                          ##
 ##  Sample Getters / Setters                                                  ##
 ##                                                                          ##
 ############################################################################*/

F32 AILCALL AIL_sample_low_pass_cut_off(HSAMPLE S)
{
   return AIL_API_sample_low_pass_cut_off(S);
}

void AILCALL AIL_sample_ms_position(HSAMPLE S, S32 FAR * total_milliseconds,
                                    S32 FAR * current_milliseconds)
{
   AIL_API_sample_ms_position(S, total_milliseconds, current_milliseconds);
}

S32 AILCALL AIL_sample_playback_rate(HSAMPLE S)
{
   return AIL_API_sample_playback_rate(S);
}

void AILCALL AIL_sample_reverb_levels(HSAMPLE S, F32 FAR * dry_level,
                                      F32 FAR * wet_level)
{
   AIL_API_sample_reverb_levels(S, dry_level, wet_level);
}

U32 AILCALL AIL_sample_status(HSAMPLE S)
{
   return AIL_API_sample_status(S);
}

void AILCALL AIL_sample_volume_levels(HSAMPLE S, F32 FAR * left_level,
                                      F32 FAR * right_level)
{
   AIL_API_sample_volume_levels(S, left_level, right_level);
}

void AILCALL AIL_sample_volume_pan(HSAMPLE S, F32 FAR * volume, F32 FAR * pan)
{
   AIL_API_sample_volume_pan(S, volume, pan);
}

void AILCALL AIL_set_sample_loop_block(HSAMPLE S, S32 loop_start_offset,
                                       S32 loop_end_offset)
{
   AIL_API_set_sample_loop_block(S, loop_start_offset, loop_end_offset);
}

void AILCALL AIL_set_sample_loop_count(HSAMPLE S, S32 loop_count)
{
   AIL_API_set_sample_loop_count(S, loop_count);
}

void AILCALL AIL_set_sample_ms_position(HSAMPLE S, S32 milliseconds)
{
   AIL_API_set_sample_ms_position(S, milliseconds);
}

/*############################################################################
 ##                                                                          ##
 ##  Memory Services                                                           ##
 ##                                                                          ##
 ############################################################################*/

void FAR * AILCALL AIL_mem_alloc_lock(U32 size)
{
   return AIL_API_mem_alloc_lock(size);
}

void AILCALL AIL_mem_free_lock(void FAR * ptr)
{
   AIL_API_mem_free_lock(ptr);
}

/*############################################################################
 ##                                                                          ##
 ##  Miscellaneous                                                             ##
 ##                                                                          ##
 ############################################################################*/

void AILCALL AIL_debug_printf(const char * fmt, ...)
{
   va_list ap;
   va_start(ap, fmt);
   vfprintf(stderr, fmt, ap);
   va_end(ap);
}

U32 AILCALL AIL_ms_count(void)
{
   struct timeval tv;
   gettimeofday(&tv, NULL);
   return (U32)(tv.tv_sec * 1000UL + tv.tv_usec / 1000UL);
}

U32 AILCALL AIL_us_count(void)
{
   struct timeval tv;
   gettimeofday(&tv, NULL);
   return (U32)(tv.tv_sec * 1000000UL + tv.tv_usec);
}

/*############################################################################
 ##                                                                          ##
 ##  WAV Services                                                              ##
 ##                                                                          ##
 ############################################################################*/

S32 AILCALL AIL_WAV_info(void const FAR * data, AILSOUNDINFO FAR * info)
{
   return AIL_API_WAV_info(data, info);
}