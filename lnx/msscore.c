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