# SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
# SPDX-License-Identifier: GPL-3.0-or-later

# SPDX-FileCopyrightText: 2018 yuzu Emulator Project
# SPDX-License-Identifier: GPL-2.0-or-later

add_executable(tests
    core/kernel_core_fibers.cpp
    core/filesystem_buffer_bounds.cpp
    audio_core/audio_command_layout.cpp
    frontend_common/game_list_control_metadata.cpp
    core/album_png.cpp
    core/window_system.cpp
    video_core/maxwell_fmz.cpp
    video_core/vulkan_color_blend_formats.cpp
    video_core/vulkan_pipeline_maintenance.cpp
    video_core/frame_dump_readback_ownership.cpp
    video_core/astc_bcn_batches.cpp
    video_core/astc_decompress.cpp
    core/orphaned_profiles.cpp
    video_core/boot_driver_cache.cpp
    core/isolated_keys.cpp
    core/expired_timing.cpp
    common/log_isolation.cpp
    core/profile_manager_reset.cpp
    core/launch_user.cpp
    core/unmapped_write_logging.cpp
    video_core/draw_template.cpp
    video_core/oot_perf_texture_landing.cpp
    video_core/oot_perf_stream_wrap.cpp
    video_core/oot_perf_submapped_runs.cpp
    video_core/oot_perf_upload_lifetime.cpp
    video_core/oot_perf_deferred_staging.cpp
    video_core/oot_perf_network_input.cpp
    video_core/oot_tonemap_epoch.cpp
    video_core/oot_perf_descriptor_boundary.cpp
    video_core/oot_perf_retirement_ownership.cpp
    video_core/native60_global_routing.cpp
    video_core/native60_workgroup_memory.cpp
    video_core/native60_qmd_alias.cpp
    video_core/native60_list_lifetime.cpp
    video_core/native60_dma_shadow.cpp
    video_core/native60_dma_gather.cpp
    video_core/native60_mapping_remap.cpp
    video_core/native60_host1x_actions.cpp
    video_core/command_read_snapshots.cpp
    video_core/frame_gen_choice.cpp
    video_core/lsfg_model.cpp
    video_core/nx2_backx.cpp
    video_core/shader_reuse.cpp
    video_core/vertex_input_cache.cpp
    core/nx2_fence_action.cpp
    core/nx2_present_queue.cpp
    core/nx2_syncpoint_allocator.cpp
    core/nx2_syncpoint_poll.cpp
    core/nsp_loader.cpp
    common/nvidia_shader_cache.cpp
    common/memory_detect.cpp
    video_core/ngx_runtime_path.cpp
    video_core/driver_cache_stats.cpp
    video_core/image_layout_guards.cpp
    video_core/mip_chain_overlap.cpp
    video_core/vulkan_device_order.cpp
    video_core/query_stream.cpp
    common/rtc_offset.cpp
    video_core/neural_rendering_model.cpp
    common/addon_config.cpp
    common/thread_worker.cpp
    video_core/vulkan_overlay_filter.cpp
    video_core/occlusion_query_budget.cpp
    video_core/buffer_cache_ports.cpp
    video_core/unswizzle_workers.cpp
    video_core/block_linear_swizzle.cpp
    video_core/aftermath_dump.cpp
    video_core/frame_dump_schedule.cpp
    video_core/spirv_inline_control.cpp
    video_core/spirv_reemit.cpp
    video_core/nx2_stutter_trace.cpp
    video_core/nx2_profile_scope.cpp
    video_core/pipeline_build_trace.cpp
    video_core/host_mip_limits.cpp
    video_core/texture_gc_age.cpp
    video_core/retained_spirv.cpp
    core/zero_page_trim.cpp
    video_core/gpu_timestamp.cpp
    video_core/semaphore_waiters.cpp
    video_core/unbacked_image_policy.cpp
    video_core/host_logic_op.cpp
    video_core/hdr_output.cpp
    core/nx2_streamplay.cpp
    core/nx2_video_ready.cpp
    core/nvdrv_video_bounds.cpp
    core/nx2_debug_server.cpp
    core/general_channel.cpp
    core/nx2_auto_resolution.cpp
    core/nx2_present_pacer.cpp
    core/perf_stats.cpp
    common/display_hdr.cpp
    common/dkb_cpu_trace.cpp
    common/dkb_frame_trace.cpp
    audio_core/nx2_sysmix.cpp
    audio_core/nx2_input_service.cpp
    audio_core/audio_in.cpp
    audio_core/sysmix_sink.cpp
    audio_core/sysmix_queue.cpp
    audio_core/sysmix_test_context.h
    video_core/ampere_starfox_test10.cpp
    video_core/ampere_yoshi_title.cpp
    video_core/ampere_yoshi_compute.cpp
    video_core/texture_rect_descriptor.cpp
    video_core/join_whole_copy.cpp
    audio_core/batch_decoder.cpp
    audio_core/adpcm_decode.cpp
    audio_core/microphone.cpp
    audio_core/hardware_audio_codec.cpp
    core/gpu_dirty_memory.cpp
    core/memory_acquire.cpp
    core/oot_memory_span.cpp
    core/device_kept_memory.cpp
    core/nx2_movie_vsync.cpp
    core/builtin_patches.cpp
    core/nso_layout.cpp
    core/upstream_loader_bounds.cpp
    core/oot_ultrawide.cpp
    video_core/oot_ultrawide.cpp
    core/builtin_font_glyphs.cpp
    core/system_test_context.cpp
    core/system_test_context.h
    video_core/ampere_branch_modifiers.cpp
    video_core/ampere_fast_fusion_logged.cpp
    video_core/fast_fusion_surface_store.cpp
    video_core/fast_fusion_byte_store.cpp
    video_core/vk_byte_addressed_shadow.cpp
    video_core/canonical_native_key.cpp
    video_core/global_memory_coherence.cpp
    video_core/storage_buffer_pointer_tracking.cpp
    video_core/storage_write_extent.cpp
    video_core/storage_buffer_control_flow.cpp
    video_core/storage_buffer_shared_tracking.cpp
    core/nup_validation.cpp
    core/nx_archive.cpp
    frontend_common/nx_archive.cpp
    frontend_common/install_keys.cpp
    frontend_common/data_manager.cpp
    frontend_common/mod_manager.cpp
    core/vfs_vector.cpp
    core/vfs_real_lifetime.cpp
    core/ncz_io_guards.cpp
    core/file_sys_parsers.cpp
    core/aes_ctr_decryptor.cpp
    input_common/calibration_lifetime.cpp
    video_core/ampere_logged_numeric.cpp
    video_core/ampere_logged_textures.cpp
    video_core/native_texture_header_index.cpp
    video_core/texture_cache_address_space.cpp
    video_core/texture_alias_ticks.cpp
    video_core/sampled_views.cpp
    video_core/texture_handles.cpp
    video_core/ampere_selevet_modes.cpp
    video_core/ampere_selevet_spills.cpp
    video_core/blit_dither.cpp
    video_core/maxwell_numeric.cpp
    video_core/maxwell_permute_lod.cpp
    video_core/submission_policy.cpp
    video_core/native_pending_policy.cpp
    video_core/framebuffer_clear_layers.cpp
    video_core/framebuffer_limits.cpp
    video_core/unbacked_fallback.cpp
    video_core/host_memory_limit.cpp
    video_core/upload_batch.cpp
    video_core/fire_emblem_upscale.cpp
    video_core/dlss_contract.cpp
    video_core/dlss_mode.cpp
    video_core/ampere_fast_fusion.cpp
    video_core/ampere_async_copy.cpp
    video_core/ampere_trap_guards.cpp
    video_core/async_draw_policy.cpp
    video_core/bounded_store.cpp
    video_core/pipeline_eviction_policy.cpp
    video_core/async_shader_emission.cpp
    video_core/oot_network.cpp
    video_core/precache_journal.cpp
    video_core/page_filter.cpp
    video_core/mesh_warm_builder.cpp
    video_core/query_copy.cpp
    video_core/pipeline_optimization.cpp
    video_core/graphics_pipeline_library_policy.cpp
    video_core/graphics_warm_policy.cpp
    video_core/precache_threads.cpp
    video_core/spirv_atomic_retry.cpp
    video_core/spirv_storage_alignment.cpp
    video_core/spirv_fragment_shuffle.cpp
    video_core/phi_identity_operand.cpp
    video_core/spirv_frag_depth_d24.cpp
    video_core/mesh_fallback.cpp
    video_core/mesh_fallback_distribution.cpp
    video_core/multi_range_refresh.cpp
    video_core/command_fetch_order.cpp
    video_core/gpu_written_pages.cpp
    video_core/nx2_semaphore_mirror.cpp
    video_core/async_report_wait.cpp
    video_core/command_writer.cpp
    video_core/dma_split_resume.cpp
    video_core/split_fence_wait.cpp
    video_core/nx2_written_pages.cpp
    video_core/command_snapshot_suspensions.cpp
    video_core/pending_maps.cpp
    video_core/maxwell_fast_method.cpp
    video_core/maxwell_dma_const_a.cpp
    hid_core/n64_vibration.cpp
    hid_core/sensor_info.cpp
    common/paged_scalar.cpp
    common/queue_lifetime.cpp
    common/queue_timed_wait.cpp
    common/range_set_move.cpp
    common/range_set_subtract.cpp
    video_core/uniform_cache_history.cpp
    video_core/x8d24_conversion.cpp
    video_core/ampere_ported_half_compare.cpp
    video_core/ampere_geometry_capture.cpp
    video_core/ampere_geometry_exit.cpp
    video_core/ampere_geometry_lowering.cpp
    video_core/ampere_ported_conversions.cpp
    video_core/ampere_ported_uniform_vote.cpp
    video_core/ampere_ported_textures.cpp
    video_core/ampere_tennis_i2f.cpp
    video_core/ampere_tennis_tessellation.cpp
    video_core/pipeline_cache_files.cpp
    video_core/vp9_range_encoder.cpp
    video_core/shader_cache_v2.cpp
    video_core/evicted_pointer_slots.cpp
    video_core/shader_cache_v2_programs.cpp
    video_core/shader_cache_v2_driver.cpp
    video_core/vulkan_pipeline_binaries.cpp
    video_core/native_preparation.cpp
    video_core/shader_precache.cpp
    video_core/shader_object_pool.cpp
    video_core/storage_binding_capacity.cpp
    video_core/native_indirect_reset.cpp
    video_core/native_qmd.cpp
    video_core/fast_draw.cpp
    video_core/gpu_argument_draws.cpp
    video_core/gpu_command_safety.cpp
    video_core/syncpoint_actions.cpp
    video_core/nx2_video_av1.cpp
    video_core/nx2_video_render.cpp
    video_core/ampere_matrix.cpp
    video_core/spirv_software_matrix.cpp
    video_core/spirv_builtin_capabilities.cpp
    video_core/spirv_noperspective.cpp
    video_core/spirv_min_max_denorms.cpp
    video_core/spirv_nan_safe_min_max.cpp
    video_core/spirv_scalar_constants.cpp
    video_core/ssa_fixed_variables.cpp
    video_core/virtual_range_cache.cpp
    video_core/ocarina_upscale.cpp
    video_core/ocarina_camera.cpp
    video_core/upscaler_fallback_log.cpp
    video_core/mesh_raster_topology.cpp
    video_core/fsr4_support.cpp
    common/bit_field.cpp
    common/bit_util.cpp
    common/cityhash.cpp
    common/container_hash.cpp
    common/core_pinning.cpp
    common/data_directories.cpp
    common/event.cpp
    common/fibers.cpp
    common/fs_iterate.cpp
    common/game_presets.cpp
    common/host_memory.cpp
    common/host_memory_failure.cpp
    common/host_memory_test_access.h
    core/host_memory_failure.cpp
    common/multi_level_page_table.cpp
    common/mapped_file.cpp
    common/page_table.cpp
    common/param_package.cpp
    common/parent_of_member.cpp
    core/kernel_thread_context_guard.cpp
    core/filesystem_rename.cpp
    common/range_map.cpp
    common/ring_buffer.cpp
    common/scratch_buffer.cpp
    common/slot_vector.cpp
    common/sparse_large_vector.cpp
    common/undefined_fix.cpp
    common/unique_function.cpp
    common/zstd_compression.cpp
    core/core_timing.cpp
    core/thread_startup_policy.cpp
    core/nup_writer.cpp
    core/nup_metadata.cpp
    core/nup_read_bench.cpp
    core/nup_zstd_read.cpp
    core/nx2_image_layout.cpp
    core/nx2_movie_clock.cpp
    core/nx2_video_input_queue.cpp
    core/font_merge.cpp
    core/ldn.cpp
    core/internal_network/socket_proxy.cpp
    core/priority_queue.cpp
    core/internal_network/network.cpp
    video_core/memory_tracker.cpp
    video_core/invalidation_accumulator.cpp
    video_core/memory_manager_runs.cpp
    video_core/nx2_perf_draw_binds.cpp
    video_core/nx2_perf_texture_writes.cpp
    video_core/h264_packet.cpp
    video_core/nx2_gpu_mapping.cpp
    video_core/vertex_repack.cpp
    video_core/ampere_lowering.cpp
    video_core/ampere_geometry.cpp
    video_core/ampere_i2f.cpp
    video_core/ampere_returns.cpp
    video_core/ampere_guarded_ulea.cpp
    video_core/ampere_compute_lowering.cpp
    video_core/ampere_uniform_immediate_shift.cpp
    video_core/ampere_bindless_surfaces.cpp
    video_core/native_macro_fifo.cpp
    video_core/turing_macro_effects.cpp
    video_core/turing_macro_ram.cpp
    video_core/uniform_stream_reuse.cpp
    video_core/upload_order.cpp
    video_core/usage_tracker.cpp
    video_core/shader_invalidation.cpp
    video_core/descriptor_table.cpp
    video_core/initial_contents.cpp
    video_core/descriptor_payload_growth.cpp
    video_core/global_address_tracking.cpp
    video_core/global_atomic_routing.cpp
    video_core/nvn_storage_descriptor.cpp
    video_core/ampere_f2i.cpp
    video_core/ampere_ldc.cpp
    video_core/ampere_vote.cpp
    video_core/shader_attributes.cpp
    video_core/indirect_reset.cpp
    video_core/stale_pages.cpp
    input_common/calibration_configuration_job.cpp
)

create_target_directory_groups(tests)

target_link_libraries(tests PRIVATE common core audio_core input_common video_core frontend_common)
target_link_libraries(tests PRIVATE ${PLATFORM_LIBRARIES} Catch2::Catch2WithMain Threads::Threads)
if (MSVC)
    target_link_libraries(tests PRIVATE getopt)
endif()

if (TARGET dynarmic::dynarmic)
    target_sources(tests PRIVATE core/window_trace.cpp)
    target_link_libraries(tests PRIVATE dynarmic::dynarmic)
endif()

target_compile_definitions(tests PRIVATE
    LICHII_NX_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/core/nx_fixtures")

add_test(NAME tests COMMAND tests)
# KeyManager intentionally retains loaded keys. Keep missing-key diagnostics and
# synthetic encrypted-header fixtures in separate processes from install tests.
add_test(NAME nca_discovery COMMAND tests "[nca_discovery]")
add_test(NAME nca_missing_keys COMMAND tests "[nca_missing_keys]")
add_test(NAME unmapped_write_logging COMMAND tests "[unmapped_write_logging]")
add_test(NAME test_log_isolation COMMAND tests "[test_log_isolation]")
add_test(NAME test_system_directory_isolation COMMAND tests "[test_system_directory_isolation]")
add_test(NAME nup_spill_lifetime COMMAND tests "[nup_spill_lifetime]")
add_test(NAME ampere_noinc_capture COMMAND tests "[ampere_noinc_capture]")
add_test(NAME ampere_surface_order COMMAND tests "[ampere_surface_order]")
add_test(NAME data_directory_size COMMAND tests "[data_directory_size]")
add_test(NAME n64_vibration COMMAND tests "[n64_vibration]")
add_test(NAME sampled_subresource_guard COMMAND tests "[sampled_subresource_guard]")
add_test(NAME ssa_opaque_phi COMMAND tests "[ssa_opaque_phi]")
add_test(NAME split_fence_wait COMMAND tests "[split_fence_wait]")
add_test(NAME oot_tonemap_copy COMMAND tests
    "OOT network bypass copies a fresh known tonemap instead of its HDR scene input")
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(GPFIFO_SUBMIT_DIR "${CMAKE_CURRENT_BINARY_DIR}/gpfifo-submit")
set(GPFIFO_SUBMIT_BODIES
    "${GPFIFO_SUBMIT_DIR}/gpfifo_serialization.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_command_types.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_fixed.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_constants.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_base1.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_base2.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_route1.inc"
    "${GPFIFO_SUBMIT_DIR}/gpfifo_route2.inc")
add_custom_command(OUTPUT ${GPFIFO_SUBMIT_BODIES}
    COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/core/gpfifo_submit_source.py"
        "${PROJECT_SOURCE_DIR}" "${GPFIFO_SUBMIT_DIR}"
    DEPENDS core/gpfifo_submit_source.py
        "${PROJECT_SOURCE_DIR}/src/core/hle/service/nvdrv/devices/ioctl_serialization.h"
        "${PROJECT_SOURCE_DIR}/src/core/hle/service/nvdrv/devices/nvhost_gpu.cpp"
        "${PROJECT_SOURCE_DIR}/src/core/hle/service/nvdrv/devices/nvhost_gpu.h"
        "${PROJECT_SOURCE_DIR}/src/video_core/dma_pusher.h"
    VERBATIM)
add_executable(gpfifo_submit_tests core/gpfifo_submit.cpp ${GPFIFO_SUBMIT_BODIES})
target_compile_features(gpfifo_submit_tests PRIVATE cxx_std_20)
target_include_directories(gpfifo_submit_tests PRIVATE "${PROJECT_SOURCE_DIR}/src" "${GPFIFO_SUBMIT_DIR}")
target_link_libraries(gpfifo_submit_tests PRIVATE common)
add_dependencies(tests gpfifo_submit_tests)
add_test(NAME gpfifo_submit COMMAND gpfifo_submit_tests)
set(TIMELINE_WAIT_SOURCE "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_master_semaphore.cpp")
set(TIMELINE_WAIT_BODY "${CMAKE_CURRENT_BINARY_DIR}/vulkan_timeline_wait.inc")
add_custom_command(OUTPUT "${TIMELINE_WAIT_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/vulkan_timeline_wait_source.py"
        "${TIMELINE_WAIT_SOURCE}" "${TIMELINE_WAIT_BODY}"
    DEPENDS video_core/vulkan_timeline_wait_source.py "${TIMELINE_WAIT_SOURCE}"
    VERBATIM)
add_executable(vulkan_timeline_wait_tests video_core/vulkan_timeline_wait.cpp "${TIMELINE_WAIT_BODY}")
target_compile_features(vulkan_timeline_wait_tests PRIVATE cxx_std_20)
target_include_directories(vulkan_timeline_wait_tests PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(vulkan_timeline_wait_tests PRIVATE Catch2::Catch2WithMain Threads::Threads)
add_dependencies(tests vulkan_timeline_wait_tests)
add_test(NAME vulkan_timeline_wait COMMAND vulkan_timeline_wait_tests)
set(QUERY_TRAVERSAL_SOURCE "${PROJECT_SOURCE_DIR}/src/video_core/query_cache/query_cache_base.h")
set(QUERY_TRAVERSAL_DIR "${CMAKE_CURRENT_BINARY_DIR}/query-traversal")
set(QUERY_TRAVERSAL_BODY "${QUERY_TRAVERSAL_DIR}/query_traversal.inc")
add_custom_command(OUTPUT "${QUERY_TRAVERSAL_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/query_traversal_source.py"
        "${QUERY_TRAVERSAL_SOURCE}" "${QUERY_TRAVERSAL_BODY}"
    DEPENDS video_core/query_traversal_source.py "${QUERY_TRAVERSAL_SOURCE}"
    VERBATIM)
add_executable(query_traversal_tests video_core/query_traversal.cpp "${QUERY_TRAVERSAL_BODY}")
target_compile_features(query_traversal_tests PRIVATE cxx_std_20)
target_include_directories(query_traversal_tests PRIVATE
    "${PROJECT_SOURCE_DIR}/src" "${QUERY_TRAVERSAL_DIR}")
target_link_libraries(query_traversal_tests PRIVATE common)
add_dependencies(tests query_traversal_tests)
add_test(NAME query_traversal COMMAND query_traversal_tests)
set(INDIRECT_DISPATCH_DIR "${CMAKE_CURRENT_BINARY_DIR}/indirect-dispatch")
set(INDIRECT_DISPATCH_BODIES
    "${INDIRECT_DISPATCH_DIR}/indirect_obtain_buffer.inc"
    "${INDIRECT_DISPATCH_DIR}/indirect_obtain_arguments.inc"
    "${INDIRECT_DISPATCH_DIR}/indirect_dispatch.inc"
    "${INDIRECT_DISPATCH_DIR}/gl_compute_dispatch.inc")
add_custom_command(OUTPUT ${INDIRECT_DISPATCH_BODIES}
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/indirect_dispatch_source.py"
        "${PROJECT_SOURCE_DIR}" "${INDIRECT_DISPATCH_DIR}"
    DEPENDS video_core/indirect_dispatch_source.py
        "${PROJECT_SOURCE_DIR}/src/video_core/buffer_cache/buffer_cache.h"
        "${PROJECT_SOURCE_DIR}/src/video_core/buffer_cache/indirect_buffer.h"
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_rasterizer.cpp"
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_opengl/gl_rasterizer.cpp"
    VERBATIM)
add_executable(indirect_dispatch_tests video_core/indirect_dispatch.cpp ${INDIRECT_DISPATCH_BODIES})
target_compile_features(indirect_dispatch_tests PRIVATE cxx_std_20)
target_include_directories(indirect_dispatch_tests PRIVATE
    "${PROJECT_SOURCE_DIR}/src" "${INDIRECT_DISPATCH_DIR}")
add_dependencies(tests indirect_dispatch_tests)
add_test(NAME indirect_dispatch COMMAND indirect_dispatch_tests)
set(TEXTURE_CHUNK_SOURCE "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h")
set(TEXTURE_CHUNK_DIR "${CMAKE_CURRENT_BINARY_DIR}/texture-chunk")
set(TEXTURE_CHUNK_BODY "${TEXTURE_CHUNK_DIR}/texture_chunk_upload.inc")
add_custom_command(OUTPUT "${TEXTURE_CHUNK_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/texture_chunk_source.py"
        "${TEXTURE_CHUNK_SOURCE}" "${TEXTURE_CHUNK_BODY}"
    DEPENDS video_core/texture_chunk_source.py "${TEXTURE_CHUNK_SOURCE}"
    VERBATIM)
add_executable(texture_chunk_layout_tests video_core/texture_chunk_layout.cpp "${TEXTURE_CHUNK_BODY}")
target_compile_features(texture_chunk_layout_tests PRIVATE cxx_std_20)
target_include_directories(texture_chunk_layout_tests PRIVATE "${TEXTURE_CHUNK_DIR}")
add_dependencies(tests texture_chunk_layout_tests)
add_test(NAME texture_chunk_layout COMMAND texture_chunk_layout_tests)
set(ASTC_ALLOCATION_DIR "${CMAKE_CURRENT_BINARY_DIR}/astc-allocation")
set(ASTC_ALLOCATION_OUTPUTS "${ASTC_ALLOCATION_DIR}/astc_decode_allocation.inc"
    "${ASTC_ALLOCATION_DIR}/astc_decode_budget.inc")
set(ASTC_ALLOCATION_SOURCE "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_texture_cache.cpp")
set(ASTC_ALLOCATION_EXTRACTOR "${CMAKE_CURRENT_SOURCE_DIR}/video_core/astc_decode_allocation_source.py")
add_custom_command(OUTPUT ${ASTC_ALLOCATION_OUTPUTS}
    COMMAND "${Python3_EXECUTABLE}" -I "${ASTC_ALLOCATION_EXTRACTOR}"
        --source "${ASTC_ALLOCATION_SOURCE}" --output "${ASTC_ALLOCATION_DIR}"
    DEPENDS "${ASTC_ALLOCATION_EXTRACTOR}" "${ASTC_ALLOCATION_SOURCE}"
    VERBATIM)
add_executable(astc_decode_allocation_tests video_core/astc_decode_allocation.cpp ${ASTC_ALLOCATION_OUTPUTS})
target_compile_features(astc_decode_allocation_tests PRIVATE cxx_std_20)
target_include_directories(astc_decode_allocation_tests PRIVATE "${ASTC_ALLOCATION_DIR}")
add_dependencies(tests astc_decode_allocation_tests)
add_test(NAME astc_decode_allocation COMMAND astc_decode_allocation_tests)
set(REINTERPRET_BARRIER_SOURCE
    "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_texture_cache.cpp")
set(REINTERPRET_BARRIER_BODY "${CMAKE_CURRENT_BINARY_DIR}/reinterpret_barrier.inc")
add_custom_command(OUTPUT "${REINTERPRET_BARRIER_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/reinterpret_barrier_source.py"
        "${REINTERPRET_BARRIER_SOURCE}" "${REINTERPRET_BARRIER_BODY}"
    DEPENDS video_core/reinterpret_barrier_source.py "${REINTERPRET_BARRIER_SOURCE}"
    VERBATIM)
target_sources(tests PRIVATE video_core/reinterpret_barrier.cpp "${REINTERPRET_BARRIER_BODY}")
add_test(NAME reinterpret_barrier COMMAND tests "[reinterpret_barrier]")
set(BLIT_RESOLVE_BODY "${CMAKE_CURRENT_BINARY_DIR}/blit_resolve_barrier.inc")
add_custom_command(OUTPUT "${BLIT_RESOLVE_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/blit_resolve_barrier_source.py"
        "${REINTERPRET_BARRIER_SOURCE}" "${BLIT_RESOLVE_BODY}"
    DEPENDS video_core/blit_resolve_barrier_source.py "${REINTERPRET_BARRIER_SOURCE}"
    VERBATIM)
target_sources(tests PRIVATE video_core/blit_resolve_barrier.cpp "${BLIT_RESOLVE_BODY}")
add_test(NAME blit_resolve_barrier COMMAND tests "[blit_resolve_barrier]")
set(BCN_UNSWIZZLE_SOURCE "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_compute_pass.cpp")
set(BCN_UNSWIZZLE_BODY "${CMAKE_CURRENT_BINARY_DIR}/bcn_unswizzle_3d.inc")
add_custom_command(OUTPUT "${BCN_UNSWIZZLE_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/bcn_unswizzle_3d_source.py"
        "${BCN_UNSWIZZLE_SOURCE}" "${BCN_UNSWIZZLE_BODY}"
    DEPENDS video_core/bcn_unswizzle_3d_source.py "${BCN_UNSWIZZLE_SOURCE}"
    VERBATIM)
target_sources(tests PRIVATE video_core/bcn_unswizzle_3d.cpp "${BCN_UNSWIZZLE_BODY}")
add_test(NAME bcn_unswizzle_3d COMMAND tests "[bcn_unswizzle_3d]")
target_sources(tests PRIVATE video_core/demote_reorder.cpp)
add_test(NAME demote_reorder COMMAND tests "[demote_reorder]")
set(TEXTURE_GC_FRAME "${CMAKE_CURRENT_BINARY_DIR}/texture_gc_frame.inc")
set(PADDED_DEPTH_BODIES
    "${CMAKE_CURRENT_BINARY_DIR}/padded_depth_lookup.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/padded_depth_refresh.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/padded_depth_invalidation.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/padded_depth_presence.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/texture_clear_targets.inc")
add_custom_command(OUTPUT ${PADDED_DEPTH_BODIES}
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/padded_depth_source.py"
        "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h"
        "${CMAKE_CURRENT_BINARY_DIR}"
    DEPENDS video_core/padded_depth_source.py
        "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h"
    VERBATIM)
target_sources(tests PRIVATE video_core/texture_clear_targets.cpp ${PADDED_DEPTH_BODIES})
add_test(NAME padded_depth_cache COMMAND tests "[padded_depth_cache]")
add_test(NAME texture_clear_targets COMMAND tests "[texture_clear_targets]")

set(SPARSE_TILE_REFRESH "${CMAKE_CURRENT_BINARY_DIR}/sparse_tile_refresh.inc")
add_custom_command(OUTPUT "${SPARSE_TILE_REFRESH}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/sparse_tile_refresh_source.py"
        "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h"
        "${SPARSE_TILE_REFRESH}"
    DEPENDS video_core/sparse_tile_refresh_source.py
        "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h"
    VERBATIM)
target_sources(tests PRIVATE video_core/sparse_tile_refresh.cpp "${SPARSE_TILE_REFRESH}")
add_test(NAME sparse_tile_refresh COMMAND tests "[sparse_tile_refresh]")

set(VERTEX_INPUT_RECORDING "${CMAKE_CURRENT_BINARY_DIR}/vertex_input_recording.inc")
add_custom_command(OUTPUT "${VERTEX_INPUT_RECORDING}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/vertex_input_recording_source.py"
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_rasterizer.cpp"
        "${PROJECT_SOURCE_DIR}/src/video_core/buffer_cache/buffer_cache.h"
        "${VERTEX_INPUT_RECORDING}"
    DEPENDS video_core/vertex_input_recording_source.py
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_rasterizer.cpp"
        "${PROJECT_SOURCE_DIR}/src/video_core/buffer_cache/buffer_cache.h"
    VERBATIM)
target_sources(tests PRIVATE video_core/vertex_input_recording.cpp "${VERTEX_INPUT_RECORDING}")
add_test(NAME vertex_input_recording COMMAND tests "[vertex_input_recording]")

set(OOT_EFFECTS_VIEW_DIR "${CMAKE_CURRENT_BINARY_DIR}/oot-effects-view")
set(OOT_EFFECTS_VIEW_BODIES
    "${OOT_EFFECTS_VIEW_DIR}/oot_effects_view_cache.inc"
    "${OOT_EFFECTS_VIEW_DIR}/oot_effects_view_save.inc"
    "${OOT_EFFECTS_VIEW_DIR}/oot_effects_view_mark.inc")
set(OOT_EFFECTS_VIEW_CACHE "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache_base.h")
set(OOT_EFFECTS_VIEW_RASTERIZER "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_rasterizer.cpp")
add_custom_command(OUTPUT ${OOT_EFFECTS_VIEW_BODIES}
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/oot_effects_view_source.py"
        "${OOT_EFFECTS_VIEW_CACHE}" "${OOT_EFFECTS_VIEW_RASTERIZER}" "${OOT_EFFECTS_VIEW_DIR}"
    DEPENDS video_core/oot_effects_view_source.py
        "${OOT_EFFECTS_VIEW_CACHE}" "${OOT_EFFECTS_VIEW_RASTERIZER}"
    VERBATIM)
target_sources(tests PRIVATE video_core/oot_effects_view.cpp ${OOT_EFFECTS_VIEW_BODIES})
add_test(NAME oot_effects_view COMMAND tests "[oot_effects_view]")
add_executable(slot_vector_retire_tests common/slot_vector_retirement.cpp)
target_compile_features(slot_vector_retire_tests PRIVATE cxx_std_20)
target_link_libraries(slot_vector_retire_tests PRIVATE common)
add_dependencies(tests slot_vector_retire_tests)
add_test(NAME slot_vector_retirement COMMAND slot_vector_retire_tests)
add_test(NAME spirv_phi COMMAND tests "[spirv_phi]")
add_test(NAME mip_chain_overlap COMMAND tests "[mip_chain_overlap]")
add_test(NAME shared_font_fallback COMMAND tests "[shared_font_fallback]")
add_test(NAME r2p_immediate_predicates COMMAND tests "[r2p]")
add_test(NAME ampere_uniform_ms_fetch COMMAND tests "[ampere_uniform_ms_fetch]")
add_test(NAME nx2_image_layout COMMAND tests "[nx2_image_layout]")

set(PRESENT_COMPLETION_BODIES
    "${CMAKE_CURRENT_BINARY_DIR}/present_gpu_body.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/present_service_prefix.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/present_service_dispatch.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/present_service_enqueue.inc")
add_custom_command(OUTPUT ${PRESENT_COMPLETION_BODIES}
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/core/present_completion_source.py"
        --source-root "${PROJECT_SOURCE_DIR}"
        --output-dir "${CMAKE_CURRENT_BINARY_DIR}"
    DEPENDS core/present_completion_source.py
        "${PROJECT_SOURCE_DIR}/src/video_core/gpu.cpp"
        "${PROJECT_SOURCE_DIR}/src/core/hle/service/nx2_gsv.h"
    VERBATIM)
target_sources(tests PRIVATE core/nx2_present_completion.cpp ${PRESENT_COMPLETION_BODIES})
add_test(NAME nx2_present_completion COMMAND tests "[nx2_present],[nx2_present_completion]")
set_tests_properties(nx2_present_completion PROPERTIES TIMEOUT 30)
set(NX2_SYNCPT_CANCEL_BODY "${CMAKE_CURRENT_BINARY_DIR}/nx2_syncpt_cancel.inc")
add_custom_command(OUTPUT "${NX2_SYNCPT_CANCEL_BODY}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/core/nx2_syncpt_slot_source.py"
        "${PROJECT_SOURCE_DIR}/src/core/hle/service/nx2_gsv.h"
        "${NX2_SYNCPT_CANCEL_BODY}"
    DEPENDS core/nx2_syncpt_slot_source.py "${PROJECT_SOURCE_DIR}/src/core/hle/service/nx2_gsv.h"
    VERBATIM)
target_sources(tests PRIVATE core/nx2_syncpt_slot.cpp "${NX2_SYNCPT_CANCEL_BODY}")
add_test(NAME nx2_syncpt_slot COMMAND tests "[nx2_syncpt_slot]")
set_tests_properties(nx2_syncpt_slot PROPERTIES TIMEOUT 30)
add_executable(nx2_present_allocation_tests core/nx2_present_allocation.cpp)
target_link_libraries(nx2_present_allocation_tests PRIVATE common core video_core ${PLATFORM_LIBRARIES})
add_dependencies(tests nx2_present_allocation_tests)
add_test(NAME nx2_present_allocation COMMAND nx2_present_allocation_tests)
set(CACHED_GRAPHICS_SOURCE
    "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_pipeline_cache.cpp")
set(CACHED_GRAPHICS_RESULT "${CMAKE_CURRENT_BINARY_DIR}/cached_graphics_result.inc")
add_custom_command(OUTPUT "${CACHED_GRAPHICS_RESULT}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/cached_graphics_result_source.py"
        "${CACHED_GRAPHICS_SOURCE}" "${CACHED_GRAPHICS_RESULT}"
    DEPENDS video_core/cached_graphics_result_source.py "${CACHED_GRAPHICS_SOURCE}"
    VERBATIM)
target_sources(tests PRIVATE "${CACHED_GRAPHICS_RESULT}")
add_test(NAME cached_graphics_result COMMAND tests "[cached_graphics_result]")
set(TEXTURE_GC_BUDGET "${CMAKE_CURRENT_BINARY_DIR}/texture_gc_budget.inc")
add_custom_command(OUTPUT "${TEXTURE_GC_FRAME}" "${TEXTURE_GC_BUDGET}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/video_core/texture_gc_source.py"
        "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h" "${TEXTURE_GC_FRAME}"
    DEPENDS video_core/texture_gc_source.py
        "${PROJECT_SOURCE_DIR}/src/video_core/texture_cache/texture_cache.h"
    VERBATIM)
target_sources(tests PRIVATE "${TEXTURE_GC_FRAME}" "${TEXTURE_GC_BUDGET}")
target_include_directories(tests PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
add_test(NAME texture_spill_collection COMMAND tests "[texture_spill_collection]")
add_test(NAME texture_budget_share COMMAND tests "[texture_budget_share]")
add_test(NAME texture_budget_override COMMAND tests "[texture_budget_share]")
set_tests_properties(texture_budget_override PROPERTIES
    ENVIRONMENT "EDEN_NX2_TC_CRITICAL_MIB=4096")
add_test(NAME sparse_segment_translation COMMAND tests "[sparse_segment_translation]")
add_test(NAME dma_clear_mapping COMMAND tests "[dma_clear_mapping]")
add_test(NAME dma_split_resume COMMAND tests "[dma_split_resume]")
set_tests_properties(dma_split_resume PROPERTIES TIMEOUT 30)
add_test(NAME dma_split_override COMMAND tests "[dma_split_override]")
set_tests_properties(dma_split_override PROPERTIES TIMEOUT 30
    ENVIRONMENT "EDEN_NX2_PARK_SPLIT_METHODS=1")
add_executable(log_session_probe common/log_session_probe.cpp)
target_link_libraries(log_session_probe PRIVATE common Threads::Threads)
add_dependencies(tests log_session_probe)
add_test(NAME log_session_lifetime
    COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/common/log_sessions.py"
        "$<TARGET_FILE:log_session_probe>")
set_tests_properties(log_session_lifetime PROPERTIES TIMEOUT 120)
set(GPU_SITE_GENERATED "${CMAKE_CURRENT_BINARY_DIR}/gpu_site_contract")
set(GPU_SITE_OUTPUTS "${GPU_SITE_GENERATED}/gpu_site_record.inc"
    "${GPU_SITE_GENERATED}/gpu_site_constructor.inc" "${GPU_SITE_GENERATED}/gpu_site_constants.inc")
add_custom_command(OUTPUT ${GPU_SITE_OUTPUTS}
    COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/video_core/gpu_site_source.py"
        "${PROJECT_SOURCE_DIR}" "${GPU_SITE_GENERATED}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/video_core/gpu_site_source.py"
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_scheduler.h"
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_scheduler.cpp"
    VERBATIM)
add_executable(gpu_site_contract_tests video_core/gpu_site_contract.cpp ${GPU_SITE_OUTPUTS})
target_include_directories(gpu_site_contract_tests PRIVATE "${GPU_SITE_GENERATED}")
target_link_libraries(gpu_site_contract_tests PRIVATE common)
add_dependencies(tests gpu_site_contract_tests)
add_test(NAME gpu_site_diagnostics
    COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/video_core/gpu_site_matrix.py"
        "$<TARGET_FILE:gpu_site_contract_tests>")
set_tests_properties(gpu_site_diagnostics PROPERTIES TIMEOUT 120)
add_test(NAME variable_pointer_capability COMMAND tests "[variable_pointer_capability]")
add_test(NAME unique_function_ownership COMMAND tests "[unique_function_ownership]")
add_test(NAME kernel_core_fibers COMMAND tests "[kernel_core_fibers]")
add_test(NAME driver_blobs_same_session COMMAND tests "[driver_blobs_same_session]")
add_test(NAME maxwell_fmz COMMAND tests "[fmz]")
add_test(NAME nvdrv_video_bounds COMMAND tests "[nvdrv_video_bounds]")
add_test(NAME host_syncpoint_retirement COMMAND tests "[host_syncpoint_retirement]")
target_sources(tests PRIVATE
    core/nvdrv_syncpoint_complete.cpp
    video_core/cdma_pusher_teardown.cpp
    video_core/cdma_pusher_wait_stop.cpp
)
add_test(NAME host1x_video_close COMMAND tests "[host1x_video_close]")
set_tests_properties(host1x_video_close PROPERTIES TIMEOUT 30)
add_test(NAME filesystem_buffer_bounds COMMAND tests "[filesystem_buffer_bounds]")
add_test(NAME filesystem_write_result COMMAND tests "[filesystem_write_result]")
add_test(NAME game_list_control_metadata COMMAND tests "[game_list_control_metadata]")
add_test(NAME audio_command_layout COMMAND tests "[audio_command_layout]")
add_test(NAME uniform_direct_upload COMMAND tests "[uniform_direct_upload]")
add_test(NAME ocarina_depth_retry COMMAND tests "[oot_network]")
add_test(NAME constant_word_dispatch COMMAND tests "[maxwell_fast_method],[cb_diagnostics]")
add_test(NAME vulkan_fsr1_edges
    COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/video_core/fsr1_edges.py"
        "${PROJECT_BINARY_DIR}/src/video_core/host_shaders/include/video_core/host_shaders")
add_test(NAME legacy_compute_capture COMMAND tests "[legacy_compute_capture]")
add_test(NAME vulkan_color_blend_formats COMMAND tests "[vulkan_color_blend_formats]")
add_test(NAME vulkan_pipeline_maintenance COMMAND tests "[vulkan_pipeline_maintenance]")
add_test(NAME frame_dump_readback_ownership COMMAND tests "[frame_dump_readback_ownership]")
add_test(NAME ocarina_camera_history COMMAND tests "[ocarina]")
add_test(NAME album_png COMMAND tests "[album_png]")
add_test(NAME window_system_exit COMMAND tests "[window_system_exit]")
add_test(NAME linear_unswizzle COMMAND tests "[linear_unswizzle]")
add_test(NAME expired_timing_event COMMAND tests "[expired_timing_event]")
set_tests_properties(expired_timing_event PROPERTIES TIMEOUT 15)

if (WIN32)
    # Compile the production translation units with narrow WinAPI test doubles.
    # The runtime common library and release executables keep the real APIs.
    add_executable(host_commit_contract_tests common/host_commit_contract.cpp
        ../common/memory_detect.cpp)
    target_include_directories(host_commit_contract_tests PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_link_libraries(host_commit_contract_tests PRIVATE Catch2::Catch2WithMain psapi)
    add_executable(zero_trim_contract_tests common/zero_trim_contract.cpp ../common/host_memory.cpp)
    target_link_libraries(zero_trim_contract_tests PRIVATE common Catch2::Catch2WithMain psapi)
    foreach(contract host_commit zero_trim)
        if (MSVC)
            target_compile_options(${contract}_contract_tests PRIVATE
                "/FI${CMAKE_CURRENT_SOURCE_DIR}/common/${contract}_shim.h")
        else()
            target_compile_options(${contract}_contract_tests PRIVATE
                -include "${CMAKE_CURRENT_SOURCE_DIR}/common/${contract}_shim.h")
        endif()
        add_test(NAME ${contract}_contract COMMAND ${contract}_contract_tests)
    endforeach()
    add_dependencies(tests host_commit_contract_tests zero_trim_contract_tests)
endif()

if (ENABLE_NVIDIA_DLSS AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_executable(ngx_smoke EXCLUDE_FROM_ALL video_core/ngx_smoke.cpp)
    target_link_libraries(ngx_smoke PRIVATE video_core core common frontend_common ${PLATFORM_LIBRARIES})
    target_include_directories(ngx_smoke PRIVATE $<TARGET_PROPERTY:video_core,INCLUDE_DIRECTORIES>)
endif()
add_executable(profile_migration_tests
    common/profile_migration.cpp)
target_link_libraries(profile_migration_tests PRIVATE common Catch2::Catch2WithMain)
add_test(NAME profile_migration_tests COMMAND profile_migration_tests)

if (TARGET SDL3::SDL3)
    add_executable(sdl_window_state_tests yuzu_cmd/sdl_window_state.cpp)
    target_link_libraries(sdl_window_state_tests PRIVATE SDL3::SDL3 Catch2::Catch2WithMain)
    add_test(NAME sdl_window_state_tests COMMAND sdl_window_state_tests)
endif()

target_sources(tests PRIVATE common/nx2_sampler_data.cpp)

if (WIN32 AND ARCHITECTURE_x86_64)
    target_sources(tests PRIVATE common/nx2_sampler.cpp)
    add_executable(event_wait_probe ../../tools/nx2/event_wait_probe.cpp)
    target_link_libraries(event_wait_probe PRIVATE common)
endif()

add_executable(update_checker_tests
    common/update_checker.cpp
    common/update_installer.cpp
    ../frontend_common/update_checker.cpp
    ../frontend_common/update_installer.cpp)
target_link_libraries(update_checker_tests PRIVATE common Catch2::Catch2WithMain)
add_test(NAME update_checker_tests COMMAND update_checker_tests)

# A libFuzzer target for the shader cache v2 reader, where the compiler has libFuzzer. Built on
# request: ninja shader_cache_v2_fuzzer, then shader_cache_v2_fuzzer <corpus directory>
include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_FLAGS -fsanitize=fuzzer)
check_cxx_source_compiles("
    #include <cstddef>
    #include <cstdint>
    extern \"C\" int LLVMFuzzerTestOneInput(const std::uint8_t*, std::size_t) { return 0; }"
    HAVE_LIBFUZZER)
unset(CMAKE_REQUIRED_FLAGS)
if (HAVE_LIBFUZZER)
    add_executable(shader_cache_v2_fuzzer EXCLUDE_FROM_ALL
        fuzz/shader_cache_v2_reader.cpp
        ../video_core/shader_cache_v2/cache_format.cpp)
    target_compile_options(shader_cache_v2_fuzzer PRIVATE -fsanitize=fuzzer,address,undefined)
    target_link_options(shader_cache_v2_fuzzer PRIVATE -fsanitize=fuzzer,address,undefined)
    target_link_libraries(shader_cache_v2_fuzzer PRIVATE common xxhash)
    if (BOOST_NO_HEADERS)
        target_link_libraries(shader_cache_v2_fuzzer PRIVATE Boost::crc)
    endif()
endif()

# The shader job scheduler on its own, so it can be built with a sanitizer: configure with
# -DSHADER_JOBS_SANITIZER=thread (or address,undefined), then build and run shader_jobs_tests.
set(SHADER_JOBS_SANITIZER "" CACHE STRING "Build shader_jobs_tests with -fsanitize=<value>")
add_executable(shader_jobs_tests
    video_core/shader_jobs.cpp
    ../video_core/shader_jobs.cpp)
target_link_libraries(shader_jobs_tests PRIVATE common Catch2::Catch2WithMain Threads::Threads)
if (SHADER_JOBS_SANITIZER)
    target_compile_options(shader_jobs_tests PRIVATE -fsanitize=${SHADER_JOBS_SANITIZER}
        -fno-omit-frame-pointer -fno-sanitize-recover=all -g)
    target_link_options(shader_jobs_tests PRIVATE -fsanitize=${SHADER_JOBS_SANITIZER})
endif()
add_test(NAME shader_jobs_tests COMMAND shader_jobs_tests)

# Stage translation on shader job workers over independently assembled fixtures. For
# ThreadSanitizer the shader recompiler needs instrumenting too: configure a separate build with
# -DCMAKE_C_FLAGS=-fsanitize=thread -DCMAKE_CXX_FLAGS=-fsanitize=thread, then build and run
# shader_translation_tests.
add_executable(shader_translation_tests
    video_core/stage_translation.cpp
    ../video_core/shader_jobs.cpp
    ../video_core/shader_stage_translation.cpp)
target_link_libraries(shader_translation_tests PRIVATE common shader_recompiler
    Catch2::Catch2WithMain Threads::Threads)
target_compile_definitions(shader_translation_tests PRIVATE
    SHADER_SWEEP_FIXTURES="${PROJECT_SOURCE_DIR}/tools/shader-sweep/fixtures")
add_test(NAME shader_translation_tests COMMAND shader_translation_tests)

set(BOOT_CACHE_BOUNDARIES
    "${CMAKE_CURRENT_BINARY_DIR}/boot_driver_cache_tail.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/boot_driver_cache_flush.inc"
    "${CMAKE_CURRENT_BINARY_DIR}/boot_driver_cache_constants.inc")
add_custom_command(OUTPUT ${BOOT_CACHE_BOUNDARIES}
    COMMAND "${Python3_EXECUTABLE}" -I
        "${PROJECT_SOURCE_DIR}/tools/nx2/extract_boot_driver_cache_tail.py"
        --source "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_pipeline_cache.cpp"
        --output "${CMAKE_CURRENT_BINARY_DIR}"
    DEPENDS "${PROJECT_SOURCE_DIR}/tools/nx2/extract_boot_driver_cache_tail.py"
        "${PROJECT_SOURCE_DIR}/src/video_core/renderer_vulkan/vk_pipeline_cache.cpp"
    VERBATIM)
target_sources(tests PRIVATE ${BOOT_CACHE_BOUNDARIES})
target_include_directories(tests PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
add_test(NAME boot_driver_cache COMMAND tests "[boot_driver_cache]")
set_tests_properties(boot_driver_cache PROPERTIES TIMEOUT 15)
add_test(NAME profile_orphan_cleanup COMMAND tests "[profile_orphan_cleanup]")
set(ZERO_COPY_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/generated/zero_length_copy_source.h")
add_custom_command(OUTPUT "${ZERO_COPY_SOURCE}"
    COMMAND "${Python3_EXECUTABLE}" -I
        "${CMAKE_CURRENT_SOURCE_DIR}/common/zero_length_copy_source.py"
        --source-root "${PROJECT_SOURCE_DIR}"
        --output-dir "${CMAKE_CURRENT_BINARY_DIR}/generated"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/common/zero_length_copy_source.py"
        "${PROJECT_SOURCE_DIR}/src/common/scratch_buffer.h"
        "${PROJECT_SOURCE_DIR}/src/core/file_sys/nup_writer.cpp"
    VERBATIM)
add_executable(zero_length_copy_tests common/zero_length_copy.cpp "${ZERO_COPY_SOURCE}")
target_include_directories(zero_length_copy_tests PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_compile_features(zero_length_copy_tests PRIVATE cxx_std_20)
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(zero_length_copy_tests PRIVATE -fsanitize=undefined -fno-sanitize-recover=all)
    target_link_options(zero_length_copy_tests PRIVATE -fsanitize=undefined -fno-sanitize-recover=all)
endif()
add_dependencies(tests zero_length_copy_tests)
foreach(mode scratch-first scratch-reuse nup-empty-source nup-empty-destination controls)
    add_test(NAME zero_copy_${mode} COMMAND zero_length_copy_tests ${mode})
endforeach()
add_test(NAME synthetic_shader_fixtures
    COMMAND "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/shader-sweep/generate_fixtures.py" --check)
if(WIN32)
    add_executable(crash_handler_probe EXCLUDE_FROM_ALL common/crash_handler_probe.cpp)
    target_link_libraries(crash_handler_probe PRIVATE common)
endif()
add_test(NAME logging_format_oom COMMAND "${Python3_EXECUTABLE}" -I
    "${PROJECT_SOURCE_DIR}/tests/test_logging_format_oom.py" --cxx "${CMAKE_CXX_COMPILER}")
set_tests_properties(logging_format_oom PROPERTIES TIMEOUT 45)
add_test(NAME frame_dump_utf8 COMMAND "${Python3_EXECUTABLE}" -I
    "${PROJECT_SOURCE_DIR}/tools/nx2/test_frame_dump_index.py")

if (NOT ANDROID)
    target_sources(tests PRIVATE input_common/joycon_subcommand_response.cpp)
    target_link_libraries(tests PRIVATE SDL3::SDL3)

    add_executable(config_tests
        common/first_run_config.cpp
        common/recommended_settings.cpp
        ../frontend_common/profile_import.cpp
        ../frontend_common/config.cpp
        ../frontend_common/recommended_settings.cpp)
    target_link_libraries(config_tests PRIVATE common SimpleIni::SimpleIni Catch2::Catch2WithMain
        ${PLATFORM_LIBRARIES})
    add_test(NAME config_tests COMMAND config_tests)
    add_test(NAME utf8_input_profile COMMAND config_tests "[utf8_input_profile]")

    add_executable(profile_import_tests
        frontend_common/profile_import.cpp
        ../frontend_common/profile_import.cpp)
    target_link_libraries(profile_import_tests PRIVATE common SimpleIni::SimpleIni
        Catch2::Catch2WithMain ${PLATFORM_LIBRARIES})
    add_test(NAME profile_import_tests COMMAND profile_import_tests)
endif()

# needed for vma
if (NOT MSVC)
    target_compile_options(tests PRIVATE
        $<$<COMPILE_LANGUAGE:C,CXX>:-Wno-conversion>
        $<$<COMPILE_LANGUAGE:C,CXX>:-Wno-unused-variable>
        $<$<COMPILE_LANGUAGE:C,CXX>:-Wno-unused-parameter>
        $<$<COMPILE_LANGUAGE:C,CXX>:-Wno-missing-field-initializers>)
endif()
