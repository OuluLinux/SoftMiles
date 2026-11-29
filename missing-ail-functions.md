# Missing Bare `AIL_*` Functions — Implementation Task List

**Source:** `include/mss.h` public declarations vs. `lnx/msscore.c` current wrappers  
**Goal:** Export every bare `AIL_*` symbol required by gta2 (and general MSS API users) from `libmss.so`.

## Already Implemented (9 wrappers in `lnx/msscore.c`)

- `AIL_start_timer`
- `AIL_start_all_timers`
- `AIL_stop_timer`
- `AIL_stop_all_timers`
- `AIL_release_timer_handle`
- `AIL_release_all_timers`
- `AIL_sample_loop_count`
- `AIL_set_digital_master_reverb`
- `AIL_set_digital_master_reverb_levels`

## Missing — Core / Startup / Shutdown

- `AIL_startup`
- `AIL_shutdown`
- `AIL_quick_halt`
- `AIL_serve`
- `AIL_get_preference`
- `AIL_set_preference`
- `AIL_last_error`
- `AIL_set_error`
- `AIL_delay`
- `AIL_background`
- `AIL_register_timer`
- `AIL_set_timer_user`
- `AIL_set_timer_period`
- `AIL_set_timer_frequency`
- `AIL_set_timer_divisor`
- `AIL_HWND`
- `AIL_MMX_available`
- `AIL_lock` / `AIL_unlock`
- `AIL_lock_mutex` / `AIL_unlock_mutex`
- `AIL_set_redist_directory`
- `AIL_startup_reg` / `AIL_startup_stack`

## Missing — Memory / File I/O

- `AIL_mem_alloc_lock`
- `AIL_mem_free_lock`
- `AIL_mem_use_malloc`
- `AIL_mem_use_free`
- `AIL_mem_alloc_DOS`
- `AIL_mem_free_DOS`
- `AIL_vmm_lock_range`
- `AIL_vmm_unlock_range`
- `AIL_vmm_lock`
- `AIL_vmm_unlock`
- `AIL_sel_base`
- `AIL_sel_set_limit`
- `AIL_file_error`
- `AIL_file_size`
- `AIL_file_read`
- `AIL_file_write`
- `AIL_WAV_file_write`
- `AIL_file_append`
- `AIL_file_fss_size`
- `AIL_file_fss_read`
- `AIL_file_fss_write`
- `AIL_file_fss_attrib_write`
- `AIL_WAV_file_fss_write`

## Missing — Digital Driver / Output

- `AIL_open_digital_driver`
- `AIL_close_digital_driver`
- `AIL_digital_handle_release`
- `AIL_digital_handle_reacquire`
- `AIL_waveOutOpen`
- `AIL_waveOutClose`
- `AIL_get_IO_environment`
- `AIL_install_driver`
- `AIL_uninstall_driver`
- `AIL_install_DIG_INI`
- `AIL_install_DIG_driver_file`
- `AIL_uninstall_DIG_driver`
- `AIL_install_DIG_driver_image`
- `AIL_digital_CPU_percent`
- `AIL_digital_latency`
- `AIL_digital_configuration`
- `AIL_set_digital_master_volume_level`
- `AIL_digital_master_volume_level`
- `AIL_set_digital_master_room_type`
- `AIL_digital_master_reverb`
- `AIL_digital_master_reverb_levels`
- `AIL_minimum_sample_buffer_size`
- `AIL_active_sample_count`
- `AIL_set_direct_buffer_control`
- `AIL_get_DirectSound_info`
- `AIL_size_processed_digital_audio`

## Missing — Sample Management

- `AIL_allocate_sample_handle`
- `AIL_allocate_file_sample`
- `AIL_release_sample_handle`
- `AIL_init_sample`
- `AIL_set_sample_file`
- `AIL_set_named_sample_file`
- `AIL_set_sample_processor`
- `AIL_set_digital_driver_processor`
- `AIL_set_sample_adpcm_block_size`
- `AIL_set_sample_address`
- `AIL_set_sample_type`
- `AIL_start_sample`
- `AIL_stop_sample`
- `AIL_resume_sample`
- `AIL_end_sample`
- `AIL_set_sample_playback_rate`
- `AIL_set_sample_volume_pan`
- `AIL_set_sample_volume_levels`
- `AIL_set_sample_reverb_levels`
- `AIL_set_sample_low_pass_cut_off`
- `AIL_set_sample_loop_count`
- `AIL_set_sample_loop_block`
- `AIL_sample_status`
- `AIL_sample_playback_rate`
- `AIL_sample_volume_pan`
- `AIL_sample_volume_levels`
- `AIL_sample_reverb_levels`
- `AIL_sample_low_pass_cut_off`
- `AIL_sample_buffer_ready`
- `AIL_load_sample_buffer`
- `AIL_request_EOB_ASI_reset`
- `AIL_sample_buffer_info`
- `AIL_sample_granularity`
- `AIL_set_sample_position`
- `AIL_sample_position`
- `AIL_register_SOB_callback`
- `AIL_register_EOB_callback`
- `AIL_register_EOS_callback`
- `AIL_register_EOF_callback`
- `AIL_set_sample_user_data`
- `AIL_sample_user_data`

## Missing — Stream

- `AIL_open_stream`
- `AIL_close_stream`
- `AIL_stream_status`
- `AIL_service_stream`
- `AIL_set_stream_position`
- `AIL_stream_position`
- `AIL_start_stream`
- `AIL_pause_stream`
- `AIL_set_stream_volume_pan`
- `AIL_set_stream_volume_levels`
- `AIL_set_stream_reverb_levels`
- `AIL_set_stream_low_pass_cut_off`
- `AIL_stream_volume_pan`
- `AIL_stream_volume_levels`
- `AIL_stream_reverb_levels`
- `AIL_stream_low_pass_cut_off`
- `AIL_set_stream_playback_rate`
- `AIL_stream_playback_rate`
- `AIL_set_stream_loop_count`
- `AIL_set_stream_loop_block`
- `AIL_stream_loop_count`
- `AIL_stream_info`
- `AIL_register_stream_callback`
- `AIL_set_stream_user_data`
- `AIL_stream_user_data`
- `AIL_auto_service_stream`
- `AIL_stream_ms_position`
- `AIL_set_stream_ms_position`

## Missing — MIDI / XMIDI / Sequence

- `AIL_open_XMIDI_driver`
- `AIL_close_XMIDI_driver`
- `AIL_MIDI_handle_release`
- `AIL_MIDI_handle_reacquire`
- `AIL_allocate_sequence_handle`
- `AIL_release_sequence_handle`
- `AIL_init_sequence`
- `AIL_start_sequence`
- `AIL_stop_sequence`
- `AIL_resume_sequence`
- `AIL_end_sequence`
- `AIL_set_sequence_loop_count`
- `AIL_set_sequence_tempo`
- `AIL_set_sequence_volume`
- `AIL_sequence_status`
- `AIL_sequence_loop_count`
- `AIL_set_XMIDI_master_volume`
- `AIL_XMIDI_master_volume`
- `AIL_sequence_tempo`
- `AIL_sequence_volume`
- `AIL_active_sequence_count`
- `AIL_controller_value`
- `AIL_channel_notes`
- `AIL_sequence_position`
- `AIL_branch_index`
- `AIL_register_prefix_callback`
- `AIL_register_trigger_callback`
- `AIL_register_sequence_callback`
- `AIL_register_beat_callback`
- `AIL_register_event_callback`
- `AIL_register_timbre_callback`
- `AIL_set_sequence_user_data`
- `AIL_sequence_user_data`
- `AIL_register_ICA_array`
- `AIL_lock_channel`
- `AIL_release_channel`
- `AIL_map_sequence_channel`
- `AIL_true_sequence_channel`
- `AIL_send_channel_voice_message`
- `AIL_send_sysex_message`
- `AIL_sequence_ms_position`
- `AIL_set_sequence_ms_position`
- `AIL_timbre_status`
- `AIL_install_timbre`
- `AIL_protect_timbre`
- `AIL_unprotect_timbre`
- `AIL_install_MDI_driver_file`
- `AIL_install_MDI_driver_image`
- `AIL_install_MDI_INI`
- `AIL_uninstall_MDI_driver`
- `AIL_MDI_driver_type`
- `AIL_set_GTL_filename_prefix`

## Missing — Redbook / CD

- `AIL_redbook_open_drive`
- `AIL_redbook_open`
- `AIL_redbook_close`
- `AIL_redbook_eject`
- `AIL_redbook_retract`
- `AIL_redbook_status`
- `AIL_redbook_tracks`
- `AIL_redbook_track_info`
- `AIL_redbook_id`
- `AIL_redbook_position`
- `AIL_redbook_track`
- `AIL_redbook_play`
- `AIL_redbook_stop`
- `AIL_redbook_pause`
- `AIL_redbook_resume`
- `AIL_redbook_volume_level`
- `AIL_redbook_set_volume_level`

## Missing — DLS / Filters

- `AIL_DLS_open`
- `AIL_DLS_close`
- `AIL_DLS_load`
- `AIL_DLS_free`
- `AIL_DLS_get_info`
- `AIL_DLS_set_preference`
- `AIL_DLS_get_preference`
- `AIL_install_DLS`
- `AIL_uninstall_DLS`
- `AIL_enumerate_filters`
- `AIL_open_filter`
- `AIL_close_filter`
- `AIL_enumerate_filter_attributes`
- `AIL_filter_attribute`
- `AIL_set_filter_preference`
- `AIL_enumerate_filter_sample_attributes`
- `AIL_filter_sample_attribute`
- `AIL_set_filter_sample_preference`
- `AIL_extract_DLS`
- `AIL_find_DLS`
- `AIL_file_type`

## Missing — Input

- `AIL_open_input`
- `AIL_close_input`
- `AIL_get_input_info`
- `AIL_set_input_state`

## Missing — Misc / Utility

- `AIL_get_timer_highest_delay`
- `AIL_get_real_vect`
- `AIL_set_real_vect`
- `AIL_set_USE16_ISR`
- `AIL_restore_USE16_ISR`
- `AIL_disable_interrupts`
- `AIL_restore_interrupts`
- `AIL_switch_stack`
- `AIL_restore_stack`
- `AIL_call_driver`
- `AIL_read_INI`
- `AIL_interrupt_divisor`

---

**Total missing:** ~180 bare `AIL_*` symbols

**Implementation strategy:**
1. Most are thin wrappers delegating to existing `AIL_API_*` implementations in `lnx/*.cpp/.c`.
2. Some (`AIL_quick_halt`, `AIL_DLS_*`, `AIL_extract_DLS`) may need real implementations or stubs.
3. Add all to `lnx/msscore.c` (or split into `lnx/msscore_dig.c`, `lnx/msscore_sample.c`, etc. for maintainability).
4. Rebuild and verify with `nm -D .libs/libmss.so | grep ' T AIL_' | grep -v AIL_API`.