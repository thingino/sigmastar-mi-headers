/*
 * tests/abi.c -- compile-time checks of every structure size and field offset
 * in the headers against the layout the shipped libraries use. Nothing runs:
 * the file passes if it compiles.
 *
 * It also pins the value of every enumerator and of every MI3_* constant
 * that is a fact of the interface.
 *
 * Structures that hold a pointer are checked only where pointers are 32 bits
 * wide (UINTPTR_MAX == 0xFFFFFFFF): any 32-bit target checks them, a 64-bit
 * host skips them.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#include <stddef.h>
#include <stdint.h>

#include "mi3_common.h"
#include "mi3_sys.h"
#include "mi3_sensor.h"
#include "mi3_vif.h"
#include "mi3_isp.h"
#include "mi3_scl.h"
#include "mi3_venc.h"
#include "mi3_rgn.h"
#include "mi3_ai.h"

#define SIZE(type, n) _Static_assert(sizeof(type) == (n), "sizeof(" #type ") != " #n)
#define OFF(type, member, n)                                                                       \
    _Static_assert(offsetof(type, member) == (n), "offsetof(" #type ", " #member ") != " #n)
#define VAL(name, v) _Static_assert((name) == (v), #name " != " #v)

/* Every enumeration, and every integer type MI declares as one, is 4 bytes. */
SIZE(mi3_pixel_format_t, 4);
SIZE(mi3_compress_t, 4);
SIZE(mi3_module_t, 4);
SIZE(mi3_bind_type_t, 4);
SIZE(mi3_pool_type_t, 4);
SIZE(mi3_hdr_t, 4);
SIZE(mi3_intf_mode_t, 4);
SIZE(mi3_bayer_t, 4);
SIZE(mi3_precision_t, 4);
SIZE(mi3_clk_edge_t, 4);
SIZE(mi3_snr_hw_hdr_t, 4);
SIZE(mi3_vif_work_mode_t, 4);
SIZE(mi3_vif_mclk_t, 4);
SIZE(mi3_vif_frame_rate_t, 4);
SIZE(mi3_isp_op_type_t, 4);
SIZE(mi3_isp_ae_flicker_type_t, 4);
SIZE(mi3_isp_ae_flicker_detect_type_t, 4);
SIZE(mi3_rotate_t, 4);
SIZE(mi3_venc_type_t, 4);
SIZE(mi3_venc_src_mode_t, 4);
SIZE(mi3_venc_rc_mode_t, 4);
SIZE(mi3_venc_h264_nal_t, 4);
SIZE(mi3_venc_jpeg_pack_t, 4);
SIZE(mi3_venc_h265_nal_t, 4);
SIZE(mi3_rgn_type_t, 4);
SIZE(mi3_rgn_pixel_format_t, 4);
SIZE(mi3_rgn_alpha_mode_t, 4);
SIZE(mi3_ai_if_t, 4);
SIZE(mi3_audio_rate_t, 4);
SIZE(mi3_audio_format_t, 4);
SIZE(mi3_audio_sound_mode_t, 4);

/* common */
SIZE(mi3_rect_t, 8);
OFF(mi3_rect_t, x, 0);
OFF(mi3_rect_t, y, 2);
OFF(mi3_rect_t, width, 4);
OFF(mi3_rect_t, height, 6);

SIZE(mi3_size_t, 4);
OFF(mi3_size_t, width, 0);
OFF(mi3_size_t, height, 2);

/* SYS */
SIZE(mi3_version_t, 128);
OFF(mi3_version_t, version, 0);

SIZE(mi3_chn_port_t, 16);
OFF(mi3_chn_port_t, mod_id, 0);
OFF(mi3_chn_port_t, dev_id, 4);
OFF(mi3_chn_port_t, chn_id, 8);
OFF(mi3_chn_port_t, port_id, 12);

SIZE(mi3_pool_chn_t, 48);
OFF(mi3_pool_chn_t, module, 0);
OFF(mi3_pool_chn_t, devid, 4);
OFF(mi3_pool_chn_t, channel, 8);
OFF(mi3_pool_chn_t, mma_heap_name, 12);
OFF(mi3_pool_chn_t, private_heap_size, 44);

SIZE(mi3_pool_dev_t, 48);
OFF(mi3_pool_dev_t, module, 0);
OFF(mi3_pool_dev_t, devid, 4);
OFF(mi3_pool_dev_t, reserve, 8);
OFF(mi3_pool_dev_t, mma_heap_name, 12);
OFF(mi3_pool_dev_t, private_heap_size, 44);

SIZE(mi3_pool_venc_t, 36);
OFF(mi3_pool_venc_t, venc_input_ring_pool_static_size, 0);
OFF(mi3_pool_venc_t, mma_heap_name, 4);

SIZE(mi3_pool_port_t, 52);
OFF(mi3_pool_port_t, module, 0);
OFF(mi3_pool_port_t, devid, 4);
OFF(mi3_pool_port_t, channel, 8);
OFF(mi3_pool_port_t, port, 12);
OFF(mi3_pool_port_t, mma_heap_name, 16);
OFF(mi3_pool_port_t, private_heap_size, 48);

SIZE(mi3_pool_ring_t, 48);
OFF(mi3_pool_ring_t, module, 0);
OFF(mi3_pool_ring_t, devid, 4);
OFF(mi3_pool_ring_t, max_width, 8);
OFF(mi3_pool_ring_t, max_height, 10);
OFF(mi3_pool_ring_t, ring_line, 12);
OFF(mi3_pool_ring_t, mma_heap_name, 14);

SIZE(mi3_pool_config_t, 60);
OFF(mi3_pool_config_t, config_type, 0);
OFF(mi3_pool_config_t, create, 4);
OFF(mi3_pool_config_t, config, 8);
OFF(mi3_pool_config_t, config.pre_chn_priv_pool_config, 8);
OFF(mi3_pool_config_t, config.pre_dev_priv_pool_config, 8);
OFF(mi3_pool_config_t, config.pre_vpe2_venc_ring_priv_pool_config, 8);
OFF(mi3_pool_config_t, config.pre_chn_port_output_priv_pool, 8);
OFF(mi3_pool_config_t, config.pre_dev_priv_ring_pool_config, 8);
SIZE(((mi3_pool_config_t *)0)->config, 52);

/* sensor */
SIZE(mi3_snr_res_t, 52);
_Static_assert(_Alignof(mi3_snr_res_t) == 4, "mi3_snr_res_t is 4-byte aligned");
OFF(mi3_snr_res_t, crop_rect, 0);
OFF(mi3_snr_res_t, output_size, 8);
OFF(mi3_snr_res_t, max_fps, 12);
OFF(mi3_snr_res_t, min_fps, 16);
OFF(mi3_snr_res_t, str_res_desc, 20);

SIZE(mi3_snr_sync_t, 24);
OFF(mi3_snr_sync_t, vsync_polarity, 0);
OFF(mi3_snr_sync_t, hsync_polarity, 4);
OFF(mi3_snr_sync_t, pclk_polarity, 8);
OFF(mi3_snr_sync_t, vsync_delay, 12);
OFF(mi3_snr_sync_t, hsync_delay, 16);
OFF(mi3_snr_sync_t, pclk_delay, 20);

SIZE(mi3_snr_parallel_t, 24);
OFF(mi3_snr_parallel_t, sync_attr, 0);

SIZE(mi3_snr_mipi_t, 32);
OFF(mi3_snr_mipi_t, lane_num, 0);
OFF(mi3_snr_mipi_t, data_format, 4);
OFF(mi3_snr_mipi_t, hsync_mode, 8);
OFF(mi3_snr_mipi_t, sampling_delay, 12);
OFF(mi3_snr_mipi_t, hdr_hw_mode, 16);
OFF(mi3_snr_mipi_t, hdr_virchn_num, 20);
OFF(mi3_snr_mipi_t, long_packet_type, 24);

SIZE(mi3_snr_bt656_t, 36);
OFF(mi3_snr_bt656_t, multiplex_num, 0);
OFF(mi3_snr_bt656_t, sync_attr, 4);
OFF(mi3_snr_bt656_t, clk_edge, 28);
OFF(mi3_snr_bt656_t, bit_swap, 32);

SIZE(mi3_snr_intf_attr_t, 36);
OFF(mi3_snr_intf_attr_t, parallel_attr, 0);
OFF(mi3_snr_intf_attr_t, mipi_attr, 0);
OFF(mi3_snr_intf_attr_t, bt656_attr, 0);

SIZE(mi3_snr_pad_info_t, 52);
OFF(mi3_snr_pad_info_t, plane_count, 0);
OFF(mi3_snr_pad_info_t, intf_mode, 4);
OFF(mi3_snr_pad_info_t, hdr_mode, 8);
OFF(mi3_snr_pad_info_t, intf_attr, 12);
OFF(mi3_snr_pad_info_t, early_init, 48);

SIZE(mi3_snr_plane_info_t, 72);
OFF(mi3_snr_plane_info_t, plane_id, 0);
OFF(mi3_snr_plane_info_t, sensor_name, 4);
OFF(mi3_snr_plane_info_t, cap_rect, 36);
OFF(mi3_snr_plane_info_t, bayer_id, 44);
OFF(mi3_snr_plane_info_t, pix_precision, 48);
OFF(mi3_snr_plane_info_t, hdr_src, 52);
OFF(mi3_snr_plane_info_t, shutter_us, 56);
OFF(mi3_snr_plane_info_t, sensor_gain_x1024, 60);
OFF(mi3_snr_plane_info_t, comp_gain, 64);
OFF(mi3_snr_plane_info_t, pixel, 68);

/* VIF */
SIZE(mi3_vif_group_attr_t, 28);
OFF(mi3_vif_group_attr_t, intf_mode, 0);
OFF(mi3_vif_group_attr_t, work_mode, 4);
OFF(mi3_vif_group_attr_t, hdr_type, 8);
OFF(mi3_vif_group_attr_t, clk_edge, 12);
OFF(mi3_vif_group_attr_t, mclk, 16);
OFF(mi3_vif_group_attr_t, scan_mode, 20);
OFF(mi3_vif_group_attr_t, group_stitch_mask, 24);

SIZE(mi3_vif_dev_attr_t, 20);
OFF(mi3_vif_dev_attr_t, input_pixel, 0);
OFF(mi3_vif_dev_attr_t, input_rect, 4);
OFF(mi3_vif_dev_attr_t, field, 12);
OFF(mi3_vif_dev_attr_t, h2t1p_mode, 16);

SIZE(mi3_vif_port_attr_t, 24);
OFF(mi3_vif_port_attr_t, cap_rect, 0);
OFF(mi3_vif_port_attr_t, dest_size, 8);
OFF(mi3_vif_port_attr_t, pix_format, 12);
OFF(mi3_vif_port_attr_t, frame_rate, 16);
OFF(mi3_vif_port_attr_t, compress_mode, 20);

/* ISP */
SIZE(mi3_isp_iq_param_t, 72);
OFF(mi3_isp_iq_param_t, revision, 0);
OFF(mi3_isp_iq_param_t, size, 4);
OFF(mi3_isp_iq_param_t, data, 8);

SIZE(mi3_isp_chn_attr_t, 80);
OFF(mi3_isp_chn_attr_t, sensor_bind_id, 0);
OFF(mi3_isp_chn_attr_t, isp_cust_iq_param, 4);
OFF(mi3_isp_chn_attr_t, sync_3a_type, 76);

SIZE(mi3_isp_expo_limit_t, 32);
OFF(mi3_isp_expo_limit_t, min_shutter_us, 0);
OFF(mi3_isp_expo_limit_t, max_shutter_us, 4);
OFF(mi3_isp_expo_limit_t, min_fn_x10, 8);
OFF(mi3_isp_expo_limit_t, max_fn_x10, 12);
OFF(mi3_isp_expo_limit_t, min_sensor_gain, 16);
OFF(mi3_isp_expo_limit_t, min_isp_gain, 20);
OFF(mi3_isp_expo_limit_t, max_sensor_gain, 24);
OFF(mi3_isp_expo_limit_t, max_isp_gain, 28);

SIZE(mi3_isp_chn_param_t, 20);
OFF(mi3_isp_chn_param_t, hdr_type, 0);
OFF(mi3_isp_chn_param_t, level_3dnr, 4);
OFF(mi3_isp_chn_param_t, mirror, 8);
OFF(mi3_isp_chn_param_t, flip, 9);
OFF(mi3_isp_chn_param_t, rot, 12);
OFF(mi3_isp_chn_param_t, y2b_enable, 16);

SIZE(mi3_isp_port_param_t, 20);
OFF(mi3_isp_port_param_t, crop_rect, 0);
OFF(mi3_isp_port_param_t, pixel_format, 8);
OFF(mi3_isp_port_param_t, compress_mode, 12);
OFF(mi3_isp_port_param_t, buf_layout, 16);

SIZE(mi3_isp_cus3a_ae_info_t, 87);
OFF(mi3_isp_cus3a_ae_info_t, size, 0);
OFF(mi3_isp_cus3a_ae_info_t, hist1, 4);
OFF(mi3_isp_cus3a_ae_info_t, hist2, 8);
OFF(mi3_isp_cus3a_ae_info_t, avg_blk_x, 12);
OFF(mi3_isp_cus3a_ae_info_t, avg_blk_y, 16);
OFF(mi3_isp_cus3a_ae_info_t, avgs, 20);
OFF(mi3_isp_cus3a_ae_info_t, shutter, 24);
OFF(mi3_isp_cus3a_ae_info_t, sensor_gain, 28);
OFF(mi3_isp_cus3a_ae_info_t, isp_gain, 32);
OFF(mi3_isp_cus3a_ae_info_t, shutter_hdr_short, 36);
OFF(mi3_isp_cus3a_ae_info_t, sensor_gain_hdr_short, 40);
OFF(mi3_isp_cus3a_ae_info_t, isp_gain_hdr_short, 44);
OFF(mi3_isp_cus3a_ae_info_t, pre_avg_y, 48);
OFF(mi3_isp_cus3a_ae_info_t, hdr_ctl_mode, 52);
OFF(mi3_isp_cus3a_ae_info_t, fn_x10, 53);
OFF(mi3_isp_cus3a_ae_info_t, cur_fps, 57);
OFF(mi3_isp_cus3a_ae_info_t, pre_weight_y, 61);
OFF(mi3_isp_cus3a_ae_info_t, ch_group_id, 65);
OFF(mi3_isp_cus3a_ae_info_t, ch_sync_3a_type, 66);
OFF(mi3_isp_cus3a_ae_info_t, group_sync_ch_num, 70);
OFF(mi3_isp_cus3a_ae_info_t, sync_3a_ch_map, 71);

SIZE(mi3_isp_cus3a_awb_info_t, 63);
OFF(mi3_isp_cus3a_awb_info_t, size, 0);
OFF(mi3_isp_cus3a_awb_info_t, avg_blk_x, 4);
OFF(mi3_isp_cus3a_awb_info_t, avg_blk_y, 8);
OFF(mi3_isp_cus3a_awb_info_t, cur_r_gain, 12);
OFF(mi3_isp_cus3a_awb_info_t, cur_g_gain, 16);
OFF(mi3_isp_cus3a_awb_info_t, cur_b_gain, 20);
OFF(mi3_isp_cus3a_awb_info_t, avgs, 24);
OFF(mi3_isp_cus3a_awb_info_t, hdr_mode, 28);
OFF(mi3_isp_cus3a_awb_info_t, awb_statis_short, 29);
OFF(mi3_isp_cus3a_awb_info_t, bv_x16384, 33);
OFF(mi3_isp_cus3a_awb_info_t, weight_y, 37);
OFF(mi3_isp_cus3a_awb_info_t, ch_group_id, 41);
OFF(mi3_isp_cus3a_awb_info_t, ch_sync_3a_type, 42);
OFF(mi3_isp_cus3a_awb_info_t, group_sync_ch_num, 46);
OFF(mi3_isp_cus3a_awb_info_t, sync_3a_ch_map, 47);

SIZE(mi3_isp_ae_flicker_ex_t, 16);
OFF(mi3_isp_ae_flicker_ex_t, enable, 0);
OFF(mi3_isp_ae_flicker_ex_t, op_type, 4);
OFF(mi3_isp_ae_flicker_ex_t, amp_sensitivity, 8);
OFF(mi3_isp_ae_flicker_ex_t, score_thd, 9);
OFF(mi3_isp_ae_flicker_ex_t, refresh_cycles, 10);
OFF(mi3_isp_ae_flicker_ex_t, valid_times_thd, 11);
OFF(mi3_isp_ae_flicker_ex_t, flicker_type, 12);

/* The tuning-block constants agree with each other. */
_Static_assert(MI3_ISP_IQ_ENABLE_OFF == 0 && MI3_ISP_IQ_OP_TYPE_OFF == 4,
               "the enable and op-type words lead an auto/manual block");
_Static_assert(MI3_ISP_NR3D_AUTO_OFF + (MI3_ISP_NR3D_AUTO_N + 1) * MI3_ISP_NR3D_ENTRY_SIZE ==
                   MI3_ISP_NR3D_SIZE,
               "NR3D: auto entries then the manual entry fill the block");
_Static_assert(MI3_ISP_CT_MATRIX_OFF + 2 * MI3_ISP_CT_MATRIX_N <= MI3_ISP_CT_SIZE,
               "colour matrix lies inside the block");
_Static_assert(MI3_ISP_CT_Y_OFFSET_OFF + 3 * 2 == MI3_ISP_CT_MATRIX_OFF,
               "the three offsets lead the matrix");
_Static_assert(MI3_ISP_SHARPNESS_MANUAL_OFF + MI3_ISP_SHARPNESS_STRENGTH_OFF +
                       MI3_ISP_SHARPNESS_STRENGTH_N <=
                   MI3_ISP_SHARPNESS_SIZE,
               "sharpness strengths lie inside the block");
_Static_assert(MI3_ISP_WDR_MANUAL_OFF + MI3_ISP_WDR_STRENGTH_OFF < MI3_ISP_WDR_SIZE,
               "WDR strength lies inside the block");
_Static_assert(MI3_ISP_DEFOG_MANUAL_OFF < MI3_ISP_DEFOG_SIZE, "defog strength in the block");
_Static_assert(MI3_ISP_CT_EX_MODE_OFF < MI3_ISP_CT_EX_SIZE, "CT_EX mode in the block");
_Static_assert(MI3_ISP_WDR_AUTO_OFF + 16 * MI3_ISP_WDR_ENTRY_SIZE == MI3_ISP_WDR_MANUAL_OFF,
               "WDR: the manual entry follows sixteen auto entries");
_Static_assert(MI3_ISP_SHARPNESS_AUTO_OFF +
                       MI3_ISP_SHARPNESS_AUTO_N * MI3_ISP_SHARPNESS_ENTRY_SIZE ==
                   MI3_ISP_SHARPNESS_MANUAL_OFF,
               "sharpness: the manual entry follows sixteen auto entries");
_Static_assert(MI3_ISP_SHARPNESS_MANUAL_OFF + MI3_ISP_SHARPNESS_ENTRY_SIZE ==
                   MI3_ISP_SHARPNESS_SIZE,
               "sharpness: the manual entry ends the block");
_Static_assert(MI3_ISP_LEVEL_AUTO_OFF + (MI3_ISP_LEVEL_AUTO_N + 1) * MI3_ISP_LEVEL_ENTRY_SIZE ==
                   MI3_ISP_LEVEL_SIZE,
               "brightness/contrast: auto levels then the manual level fill the block");
_Static_assert(MI3_ISP_SATURATION_AUTO_OFF +
                       (MI3_ISP_SATURATION_AUTO_N + 1) * MI3_ISP_SATURATION_ENTRY_SIZE ==
                   MI3_ISP_SATURATION_SIZE,
               "saturation: auto entries then the manual entry fill the block");
_Static_assert(MI3_ISP_AE_STRATEGY_EX_DT_OFFSET_UP_OFF + 4 * MI3_ISP_AE_STRATEGY_EX_N ==
                   MI3_ISP_AE_STRATEGY_EX_SIZE,
               "strategy ex: the dark-tone offsets end the block");
_Static_assert(MI3_ISP_AE_STRATEGY_EX_BT_OFFSET_DOWN_OFF + 4 * MI3_ISP_AE_STRATEGY_EX_N ==
                   MI3_ISP_AE_STRATEGY_EX_DT_NUM_OFF,
               "strategy ex: the dark-tone set follows the bright-tone set");
_Static_assert(MI3_ISP_AWB_ATTR_BGAIN_OFF + 2 < MI3_ISP_AWB_ATTR_SIZE, "AWB gains in the block");

/* SCL */
SIZE(mi3_scl_chn_param_t, 4);
OFF(mi3_scl_chn_param_t, rot, 0);

SIZE(mi3_scl_port_param_t, 24);
OFF(mi3_scl_port_param_t, scl_out_crop_rect, 0);
OFF(mi3_scl_port_param_t, scl_output_size, 8);
OFF(mi3_scl_port_param_t, mirror, 12);
OFF(mi3_scl_port_param_t, flip, 13);
OFF(mi3_scl_port_param_t, pixel_format, 16);
OFF(mi3_scl_port_param_t, compress_mode, 20);

/* VENC */
SIZE(mi3_venc_h26x_attr_t, 36);
OFF(mi3_venc_h26x_attr_t, max_pic_width, 0);
OFF(mi3_venc_h26x_attr_t, max_pic_height, 4);
OFF(mi3_venc_h26x_attr_t, buf_size, 8);
OFF(mi3_venc_h26x_attr_t, profile, 12);
OFF(mi3_venc_h26x_attr_t, by_frame, 16);
OFF(mi3_venc_h26x_attr_t, pic_width, 20);
OFF(mi3_venc_h26x_attr_t, pic_height, 24);
OFF(mi3_venc_h26x_attr_t, b_frame_num, 28);
OFF(mi3_venc_h26x_attr_t, ref_num, 32);

SIZE(mi3_venc_jpeg_attr_t, 32);
OFF(mi3_venc_jpeg_attr_t, max_pic_width, 0);
OFF(mi3_venc_jpeg_attr_t, max_pic_height, 4);
OFF(mi3_venc_jpeg_attr_t, buf_size, 8);
OFF(mi3_venc_jpeg_attr_t, by_frame, 12);
OFF(mi3_venc_jpeg_attr_t, pic_width, 16);
OFF(mi3_venc_jpeg_attr_t, pic_height, 20);
OFF(mi3_venc_jpeg_attr_t, support_dcf, 24);
OFF(mi3_venc_jpeg_attr_t, restart_maker_per_row_cnt, 28);

SIZE(mi3_venc_attr_t, 40);
OFF(mi3_venc_attr_t, type, 0);
OFF(mi3_venc_attr_t, attr_h264e, 4);
OFF(mi3_venc_attr_t, attr_jpeg, 4);
OFF(mi3_venc_attr_t, attr_h265e, 4);

SIZE(mi3_venc_rc_cbr_t, 24);
OFF(mi3_venc_rc_cbr_t, gop, 0);
OFF(mi3_venc_rc_cbr_t, stat_time, 4);
OFF(mi3_venc_rc_cbr_t, src_frm_rate_num, 8);
OFF(mi3_venc_rc_cbr_t, src_frm_rate_den, 12);
OFF(mi3_venc_rc_cbr_t, bit_rate, 16);
OFF(mi3_venc_rc_cbr_t, fluctuate_level, 20);

SIZE(mi3_venc_rc_vbr_t, 28);
OFF(mi3_venc_rc_vbr_t, gop, 0);
OFF(mi3_venc_rc_vbr_t, stat_time, 4);
OFF(mi3_venc_rc_vbr_t, src_frm_rate_num, 8);
OFF(mi3_venc_rc_vbr_t, src_frm_rate_den, 12);
OFF(mi3_venc_rc_vbr_t, max_bit_rate, 16);
OFF(mi3_venc_rc_vbr_t, max_qp, 20);
OFF(mi3_venc_rc_vbr_t, min_qp, 24);

SIZE(mi3_venc_rc_fixqp_t, 20);
OFF(mi3_venc_rc_fixqp_t, gop, 0);
OFF(mi3_venc_rc_fixqp_t, src_frm_rate_num, 4);
OFF(mi3_venc_rc_fixqp_t, src_frm_rate_den, 8);
OFF(mi3_venc_rc_fixqp_t, i_qp, 12);
OFF(mi3_venc_rc_fixqp_t, p_qp, 16);

SIZE(mi3_venc_rc_abr_t, 24);
OFF(mi3_venc_rc_abr_t, gop, 0);
OFF(mi3_venc_rc_abr_t, stat_time, 4);
OFF(mi3_venc_rc_abr_t, src_frm_rate_num, 8);
OFF(mi3_venc_rc_abr_t, src_frm_rate_den, 12);
OFF(mi3_venc_rc_abr_t, avg_bit_rate, 16);
OFF(mi3_venc_rc_abr_t, max_bit_rate, 20);

SIZE(mi3_venc_rc_jpeg_cbr_t, 12);
OFF(mi3_venc_rc_jpeg_cbr_t, bit_rate, 0);
OFF(mi3_venc_rc_jpeg_cbr_t, src_frm_rate_num, 4);
OFF(mi3_venc_rc_jpeg_cbr_t, src_frm_rate_den, 8);

SIZE(mi3_venc_rc_jpeg_vbr_t, 12);
OFF(mi3_venc_rc_jpeg_vbr_t, max_bit_rate, 0);
OFF(mi3_venc_rc_jpeg_vbr_t, src_frm_rate_num, 4);
OFF(mi3_venc_rc_jpeg_vbr_t, src_frm_rate_den, 8);

SIZE(mi3_venc_rc_jpeg_fixqp_t, 12);
OFF(mi3_venc_rc_jpeg_fixqp_t, src_frm_rate_num, 0);
OFF(mi3_venc_rc_jpeg_fixqp_t, src_frm_rate_den, 4);
OFF(mi3_venc_rc_jpeg_fixqp_t, qfactor, 8);

SIZE(mi3_venc_dev_init_t, 8);
OFF(mi3_venc_dev_init_t, max_width, 0);
OFF(mi3_venc_dev_init_t, max_height, 4);

SIZE(mi3_venc_jpeg_param_t, 136);
OFF(mi3_venc_jpeg_param_t, qfactor, 0);
OFF(mi3_venc_jpeg_param_t, y_qt, 4);
OFF(mi3_venc_jpeg_param_t, cb_cr_qt, 68);
OFF(mi3_venc_jpeg_param_t, mcu_per_ecs, 132);

SIZE(mi3_venc_data_type_t, 4);
OFF(mi3_venc_data_type_t, h264e_type, 0);
OFF(mi3_venc_data_type_t, jpege_type, 0);
OFF(mi3_venc_data_type_t, h265e_type, 0);

SIZE(mi3_venc_pack_slice_t, 16);
OFF(mi3_venc_pack_slice_t, pack_type, 0);
OFF(mi3_venc_pack_slice_t, pack_offset, 4);
OFF(mi3_venc_pack_slice_t, pack_length, 8);
OFF(mi3_venc_pack_slice_t, slice_id, 12);

SIZE(mi3_venc_chn_stat_t, 40);
OFF(mi3_venc_chn_stat_t, left_pics, 0);
OFF(mi3_venc_chn_stat_t, left_stream_bytes, 4);
OFF(mi3_venc_chn_stat_t, left_stream_frames, 8);
OFF(mi3_venc_chn_stat_t, left_stream_millisec, 12);
OFF(mi3_venc_chn_stat_t, cur_packs, 16);
OFF(mi3_venc_chn_stat_t, left_recv_pics, 20);
OFF(mi3_venc_chn_stat_t, left_enc_pics, 24);
OFF(mi3_venc_chn_stat_t, frm_rate_num, 28);
OFF(mi3_venc_chn_stat_t, frm_rate_den, 32);
OFF(mi3_venc_chn_stat_t, bit_rate, 36);

SIZE(mi3_venc_h264_stream_info_t, 56);
OFF(mi3_venc_h264_stream_info_t, pic_bytes_num, 0);
OFF(mi3_venc_h264_stream_info_t, p_skip_mb_num, 4);
OFF(mi3_venc_h264_stream_info_t, ipcm_mb_num, 8);
OFF(mi3_venc_h264_stream_info_t, inter16x8_mb_num, 12);
OFF(mi3_venc_h264_stream_info_t, inter16x16_mb_num, 16);
OFF(mi3_venc_h264_stream_info_t, inter8x16_mb_num, 20);
OFF(mi3_venc_h264_stream_info_t, inter8x8_mb_num, 24);
OFF(mi3_venc_h264_stream_info_t, intra16_mb_num, 28);
OFF(mi3_venc_h264_stream_info_t, intra8_mb_num, 32);
OFF(mi3_venc_h264_stream_info_t, intra4_mb_num, 36);
OFF(mi3_venc_h264_stream_info_t, ref_slice_type, 40);
OFF(mi3_venc_h264_stream_info_t, ref_type, 44);
OFF(mi3_venc_h264_stream_info_t, update_attr_cnt, 48);
OFF(mi3_venc_h264_stream_info_t, start_qp, 52);

SIZE(mi3_venc_jpeg_stream_info_t, 12);
OFF(mi3_venc_jpeg_stream_info_t, pic_bytes_num, 0);
OFF(mi3_venc_jpeg_stream_info_t, update_attr_cnt, 4);
OFF(mi3_venc_jpeg_stream_info_t, qfactor, 8);

SIZE(mi3_venc_h265_stream_info_t, 48);
OFF(mi3_venc_h265_stream_info_t, pic_bytes_num, 0);
OFF(mi3_venc_h265_stream_info_t, inter64x64_cu_num, 4);
OFF(mi3_venc_h265_stream_info_t, inter32x32_cu_num, 8);
OFF(mi3_venc_h265_stream_info_t, inter16x16_cu_num, 12);
OFF(mi3_venc_h265_stream_info_t, inter8x8_cu_num, 16);
OFF(mi3_venc_h265_stream_info_t, intra32x32_cu_num, 20);
OFF(mi3_venc_h265_stream_info_t, intra16x16_cu_num, 24);
OFF(mi3_venc_h265_stream_info_t, intra8x8_cu_num, 28);
OFF(mi3_venc_h265_stream_info_t, intra4x4_cu_num, 32);
OFF(mi3_venc_h265_stream_info_t, ref_type, 36);
OFF(mi3_venc_h265_stream_info_t, update_attr_cnt, 40);
OFF(mi3_venc_h265_stream_info_t, start_qp, 44);

SIZE(mi3_venc_super_frm_mode_t, 4);
SIZE(mi3_venc_rc_priority_t, 4);

SIZE(mi3_venc_rc_param_cbr_t, 32);
OFF(mi3_venc_rc_param_cbr_t, max_qp, 0);
OFF(mi3_venc_rc_param_cbr_t, min_qp, 4);
OFF(mi3_venc_rc_param_cbr_t, ip_qp_delta, 8);
OFF(mi3_venc_rc_param_cbr_t, max_i_qp, 12);
OFF(mi3_venc_rc_param_cbr_t, min_i_qp, 16);
OFF(mi3_venc_rc_param_cbr_t, max_ip_prop, 20);
OFF(mi3_venc_rc_param_cbr_t, max_i_size, 24);
OFF(mi3_venc_rc_param_cbr_t, max_p_size, 28);

SIZE(mi3_venc_rc_param_vbr_t, 28);
OFF(mi3_venc_rc_param_vbr_t, ip_qp_delta, 0);
OFF(mi3_venc_rc_param_vbr_t, change_pos, 4);
OFF(mi3_venc_rc_param_vbr_t, max_i_qp, 8);
OFF(mi3_venc_rc_param_vbr_t, min_i_qp, 12);
OFF(mi3_venc_rc_param_vbr_t, max_ip_prop, 16);
OFF(mi3_venc_rc_param_vbr_t, max_i_size, 20);
OFF(mi3_venc_rc_param_vbr_t, max_p_size, 24);

SIZE(mi3_venc_rc_param_avbr_t, 40);
OFF(mi3_venc_rc_param_avbr_t, ip_qp_delta, 0);
OFF(mi3_venc_rc_param_avbr_t, change_pos, 4);
OFF(mi3_venc_rc_param_avbr_t, min_i_qp, 8);
OFF(mi3_venc_rc_param_avbr_t, max_ip_prop, 12);
OFF(mi3_venc_rc_param_avbr_t, max_i_qp, 16);
OFF(mi3_venc_rc_param_avbr_t, max_i_size, 20);
OFF(mi3_venc_rc_param_avbr_t, max_p_size, 24);
OFF(mi3_venc_rc_param_avbr_t, min_still_percent, 28);
OFF(mi3_venc_rc_param_avbr_t, max_still_qp, 32);
OFF(mi3_venc_rc_param_avbr_t, motion_sensitivity, 36);

SIZE(mi3_venc_rc_param_t, 56);
OFF(mi3_venc_rc_param_t, thrd_i, 0);
OFF(mi3_venc_rc_param_t, thrd_p, 4);
OFF(mi3_venc_rc_param_t, row_qp_delta, 8);
OFF(mi3_venc_rc_param_t, param_h264_cbr, 12);
OFF(mi3_venc_rc_param_t, param_h264_vbr, 12);
OFF(mi3_venc_rc_param_t, param_h264_avbr, 12);
OFF(mi3_venc_rc_param_t, param_h265_cbr, 12);
OFF(mi3_venc_rc_param_t, param_h265_vbr, 12);
OFF(mi3_venc_rc_param_t, param_h265_avbr, 12);
OFF(mi3_venc_rc_param_t, rc_param, 52);

SIZE(mi3_venc_super_frame_cfg_t, 16);
OFF(mi3_venc_super_frame_cfg_t, super_frm_mode, 0);
OFF(mi3_venc_super_frame_cfg_t, super_i_frm_bits_thr, 4);
OFF(mi3_venc_super_frame_cfg_t, super_p_frm_bits_thr, 8);
OFF(mi3_venc_super_frame_cfg_t, super_b_frm_bits_thr, 12);

/* RGN */
SIZE(mi3_rgn_size_t, 8);
OFF(mi3_rgn_size_t, width, 0);
OFF(mi3_rgn_size_t, height, 4);

SIZE(mi3_rgn_point_t, 8);
OFF(mi3_rgn_point_t, x, 0);
OFF(mi3_rgn_point_t, y, 4);

SIZE(mi3_rgn_cover_t, 16);
OFF(mi3_rgn_cover_t, layer, 0);
OFF(mi3_rgn_cover_t, size, 4);
OFF(mi3_rgn_cover_t, color, 12);

SIZE(mi3_rgn_alpha_bgfg_t, 2);
OFF(mi3_rgn_alpha_bgfg_t, bg_alpha, 0);
OFF(mi3_rgn_alpha_bgfg_t, fg_alpha, 1);

SIZE(mi3_rgn_alpha_param_t, 2);
OFF(mi3_rgn_alpha_param_t, argb1555_alpha, 0);
OFF(mi3_rgn_alpha_param_t, constant_alpha, 0);

SIZE(mi3_rgn_osd_alpha_t, 8);
OFF(mi3_rgn_osd_alpha_t, alpha_mode, 0);
OFF(mi3_rgn_osd_alpha_t, alpha_para, 4);

SIZE(mi3_rgn_osd_t, 12);
OFF(mi3_rgn_osd_t, layer, 0);
OFF(mi3_rgn_osd_t, osd_alpha_attr, 4);

SIZE(mi3_rgn_palette_entry_t, 4);
OFF(mi3_rgn_palette_entry_t, alpha, 0);
OFF(mi3_rgn_palette_entry_t, red, 1);
OFF(mi3_rgn_palette_entry_t, green, 2);
OFF(mi3_rgn_palette_entry_t, blue, 3);

SIZE(mi3_rgn_palette_t, 1024);
OFF(mi3_rgn_palette_t, element, 0);

SIZE(mi3_rgn_attr_t, 16);
OFF(mi3_rgn_attr_t, type, 0);
OFF(mi3_rgn_attr_t, pixel_fmt, 4);
OFF(mi3_rgn_attr_t, size, 8);

SIZE(mi3_rgn_chn_param_t, 28);
OFF(mi3_rgn_chn_param_t, show, 0);
OFF(mi3_rgn_chn_param_t, point, 4);
OFF(mi3_rgn_chn_param_t, cover_chn_port, 12);
OFF(mi3_rgn_chn_param_t, osd_chn_port, 12);

/* AI */
SIZE(mi3_ai_attr_t, 20);
OFF(mi3_ai_attr_t, format, 0);
OFF(mi3_ai_attr_t, sound_mode, 4);
OFF(mi3_ai_attr_t, sample_rate, 8);
OFF(mi3_ai_attr_t, period_size, 12);
OFF(mi3_ai_attr_t, interleaved, 16);

#if UINTPTR_MAX == 0xFFFFFFFF
/* Pointer-holding structures: 32-bit targets only. */
_Static_assert(sizeof(void *) == 4, "32-bit pointers");

/*
 * mi3_venc_pack_t's size includes the tail padding that an 8-byte aligned
 * uint64_t brings, as on the ARM EABI. A 32-bit ABI that aligns uint64_t to
 * 4 inside structures (32-bit x86) has no such padding: its size is not
 * checked there. Every offset still is.
 */
struct u64_align_probe {
    char c;
    uint64_t v;
};
#define U64_ALIGN_IN_STRUCT offsetof(struct u64_align_probe, v)

SIZE(mi3_venc_rc_t, 36);
OFF(mi3_venc_rc_t, rc_mode, 0);
OFF(mi3_venc_rc_t, attr_h264_cbr, 4);
OFF(mi3_venc_rc_t, attr_h264_vbr, 4);
OFF(mi3_venc_rc_t, attr_h264_fix_qp, 4);
OFF(mi3_venc_rc_t, attr_h264_abr, 4);
OFF(mi3_venc_rc_t, attr_h264_avbr, 4);
OFF(mi3_venc_rc_t, attr_mjpeg_cbr, 4);
OFF(mi3_venc_rc_t, attr_mjpeg_vbr, 4);
OFF(mi3_venc_rc_t, attr_mjpeg_fix_qp, 4);
OFF(mi3_venc_rc_t, attr_h265_cbr, 4);
OFF(mi3_venc_rc_t, attr_h265_vbr, 4);
OFF(mi3_venc_rc_t, attr_h265_fix_qp, 4);
OFF(mi3_venc_rc_t, attr_h265_avbr, 4);
OFF(mi3_venc_rc_t, rc_attr, 32);

SIZE(mi3_venc_chn_attr_t, 76);
OFF(mi3_venc_chn_attr_t, ve_attr, 0);
OFF(mi3_venc_chn_attr_t, rc_attr, 40);

_Static_assert(U64_ALIGN_IN_STRUCT != 8 || sizeof(mi3_venc_pack_t) == 184,
               "sizeof(mi3_venc_pack_t) != 184");
OFF(mi3_venc_pack_t, phy_addr, 0);
OFF(mi3_venc_pack_t, addr, 8);
OFF(mi3_venc_pack_t, len, 12);
OFF(mi3_venc_pack_t, pts, 16);
OFF(mi3_venc_pack_t, frame_end, 24);
OFF(mi3_venc_pack_t, data_type, 28);
OFF(mi3_venc_pack_t, offset, 32);
OFF(mi3_venc_pack_t, data_num, 36);
OFF(mi3_venc_pack_t, frame_qp, 40);
OFF(mi3_venc_pack_t, poc_num, 44);
OFF(mi3_venc_pack_t, gradient, 48);
OFF(mi3_venc_pack_t, info, 52);

SIZE(mi3_venc_stream_t, 72);
OFF(mi3_venc_stream_t, pack, 0);
OFF(mi3_venc_stream_t, pack_count, 4);
OFF(mi3_venc_stream_t, seq, 8);
OFF(mi3_venc_stream_t, mi_sys, 12);
OFF(mi3_venc_stream_t, h264_info, 16);
OFF(mi3_venc_stream_t, jpeg_info, 16);
OFF(mi3_venc_stream_t, h265_info, 16);

SIZE(mi3_rgn_bitmap_t, 16);
OFF(mi3_rgn_bitmap_t, pixel_format, 0);
OFF(mi3_rgn_bitmap_t, size, 4);
OFF(mi3_rgn_bitmap_t, data, 12);

SIZE(mi3_ai_data_t, 80);
OFF(mi3_ai_data_t, buffer, 0);
OFF(mi3_ai_data_t, byte, 32);
OFF(mi3_ai_data_t, pts, 64);
OFF(mi3_ai_data_t, seq, 72);
#endif /* UINTPTR_MAX == 0xFFFFFFFF */

/* Enumerator values. */
VAL(MI3_SYS_PIXEL_FRAME_YUV422_YUYV, 0);
VAL(MI3_SYS_PIXEL_FRAME_YUV_SEMIPLANAR_420, 11);
VAL(MI3_SYS_PIXEL_FRAME_YUV_SEMIPLANAR_420_NV21, 12);
VAL(MI3_SYS_PIXEL_FRAME_YUV422_UYVY, 14);
VAL(MI3_SYS_PIXEL_FRAME_YUV420_PLANAR, 18);
VAL(MI3_SYS_PIXEL_FRAME_RGB_BAYER_BASE, 20);
VAL(MI3_SYS_COMPRESS_MODE_NONE, 0);
VAL(MI3_SYS_COMPRESS_MODE_IFC, 6);
VAL(MI3_MODULE_ID_VENC, 2);
VAL(MI3_MODULE_ID_AI, 4);
VAL(MI3_MODULE_ID_VIF, 6);
VAL(MI3_MODULE_ID_ISP, 33);
VAL(MI3_MODULE_ID_SCL, 34);

VAL(MI3_SYS_BIND_TYPE_FRAME_BASE, 1);
VAL(MI3_SYS_BIND_TYPE_REALTIME, 4);
VAL(MI3_SYS_BIND_TYPE_HW_RING, 16);
VAL(MI3_SYS_PER_DEV_PRIVATE_RING_POOL, 4);

VAL(MI3_HDR_TYPE_OFF, 0);
VAL(MI3_INTF_MODE_BT656, 0);
VAL(MI3_SYS_PIXEL_BAYERID_MAX, 12);
VAL(MI3_CLK_EDGE_DOUBLE, 2);

VAL(MI3_VIF_WORK_MODE_1MULTIPLEX, 0);
VAL(MI3_VIF_FRAMERATE_FULL, 0);

VAL(MI3_ISP_OP_TYPE_AUTO, 0);
VAL(MI3_ISP_OP_TYPE_MANUAL, 1);
VAL(MI3_ISP_AE_FLICKER_TYPE_DISABLE, 0);
VAL(MI3_ISP_AE_FLICKER_TYPE_60HZ, 1);
VAL(MI3_ISP_AE_FLICKER_TYPE_50HZ, 2);
VAL(MI3_ISP_AE_FLICKER_DETECT_60HZ, 0);
VAL(MI3_ISP_AE_FLICKER_DETECT_50HZ, 1);

VAL(MI3_SYS_ROTATE_NONE, 0);

VAL(MI3_VENC_MODTYPE_H264E, 2);
VAL(MI3_VENC_MODTYPE_H265E, 3);
VAL(MI3_VENC_MODTYPE_JPEGE, 4);
VAL(MI3_VENC_INPUT_MODE_RING_UNIFIED_DMA, 4);
VAL(MI3_VENC_RC_MODE_H264CBR, 1);
VAL(MI3_VENC_RC_MODE_H264VBR, 2);
VAL(MI3_VENC_RC_MODE_H264FIXQP, 5);
VAL(MI3_VENC_RC_MODE_H264AVBR, 6);
VAL(MI3_VENC_RC_MODE_MJPEGCBR, 7);
VAL(MI3_VENC_RC_MODE_MJPEGFIXQP, 9);
VAL(MI3_VENC_RC_MODE_H265CBR, 10);
VAL(MI3_VENC_RC_MODE_H265VBR, 11);
VAL(MI3_VENC_RC_MODE_H265FIXQP, 13);
VAL(MI3_VENC_RC_MODE_H265AVBR, 14);
VAL(MI3_VENC_H264E_NALU_PSLICE, 1);
VAL(MI3_VENC_H264E_NALU_ISLICE, 5);
VAL(MI3_VENC_H264E_NALU_SEI, 6);
VAL(MI3_VENC_H264E_NALU_SPS, 7);
VAL(MI3_VENC_H264E_NALU_PPS, 8);
VAL(MI3_VENC_H264E_NALU_IPSLICE, 9);
VAL(MI3_VENC_H265E_NALU_PSLICE, 1);
VAL(MI3_VENC_H265E_NALU_ISLICE, 19);
VAL(MI3_VENC_H265E_NALU_VPS, 32);
VAL(MI3_VENC_H265E_NALU_SPS, 33);
VAL(MI3_VENC_H265E_NALU_PPS, 34);
VAL(MI3_VENC_H265E_NALU_SEI, 39);
VAL(MI3_VENC_SUPERFRM_NONE, 0);
VAL(MI3_VENC_SUPERFRM_DISCARD, 1);
VAL(MI3_VENC_SUPERFRM_REENCODE, 2);
VAL(MI3_VENC_RC_PRIORITY_BITRATE_FIRST, 1);
VAL(MI3_VENC_RC_PRIORITY_FRAMEBITS_FIRST, 2);

VAL(MI3_RGN_TYPE_OSD, 0);
VAL(MI3_RGN_TYPE_COVER, 1);
VAL(MI3_RGN_PIXEL_FORMAT_ARGB1555, 0);
VAL(MI3_RGN_PIXEL_FORMAT_ARGB4444, 1);
VAL(MI3_RGN_PIXEL_FORMAT_ARGB8888, 6);
VAL(MI3_RGN_PIXEL_ALPHA, 0);

VAL(MI3_AI_IF_ADC_AB, 1);
VAL(MI3_AI_IF_DMIC_A_01, 3);
VAL(MI3_AUDIO_FORMAT_PCM_S16_LE, 0);
VAL(MI3_AUDIO_SOUND_MODE_MONO, 1);
VAL(MI3_AUDIO_SOUND_MODE_STEREO, 2);

/* Interface constants: device numbers, payload sizes and offsets, error codes. */
VAL(MI3_VENC_DEV_H26X, 0);
VAL(MI3_VENC_DEV_JPEG, 8);

VAL(MI3_ISP_IQ_ENABLE_OFF, 0);
VAL(MI3_ISP_IQ_OP_TYPE_OFF, 4);
VAL(MI3_ISP_AE_EV_COMP_SIZE, 8);
VAL(MI3_ISP_AE_FLICKER_SIZE, 4);
VAL(MI3_ISP_CT_EX_SIZE, 8);
VAL(MI3_ISP_CT_EX_MODE_OFF, 4);
VAL(MI3_ISP_CT_SIZE, 28);
VAL(MI3_ISP_CT_Y_OFFSET_OFF, 4);
VAL(MI3_ISP_CT_MATRIX_OFF, 10);
VAL(MI3_ISP_CT_MATRIX_N, 9);
VAL(MI3_ISP_CT_MATRIX_MOD, 1024);
VAL(MI3_ISP_CT_OFFSET_MOD, 2048);
VAL(MI3_ISP_DEFOG_SIZE, 28);
VAL(MI3_ISP_DEFOG_MANUAL_OFF, 24);
VAL(MI3_ISP_GRAY_SIZE, 4);
VAL(MI3_ISP_NR3D_SIZE, 1912);
VAL(MI3_ISP_NR3D_AUTO_OFF, 8);
VAL(MI3_ISP_NR3D_AUTO_N, 16);
VAL(MI3_ISP_NR3D_ENTRY_SIZE, 112);
VAL(MI3_ISP_NR3D_TF_STR_Y_OFF, 0);
VAL(MI3_ISP_SHARPNESS_SIZE, 6264);
VAL(MI3_ISP_SHARPNESS_MANUAL_OFF, 5896);
VAL(MI3_ISP_SHARPNESS_STRENGTH_OFF, 0);
VAL(MI3_ISP_SHARPNESS_STRENGTH_N, 6);
VAL(MI3_ISP_SHARPNESS_STRENGTH_MAX, 127);
VAL(MI3_ISP_WDR_SIZE, 1912);
VAL(MI3_ISP_WDR_MANUAL_OFF, 1800);
VAL(MI3_ISP_WDR_STRENGTH_OFF, 34);
VAL(MI3_ISP_WDR_AUTO_OFF, 8);
VAL(MI3_ISP_WDR_ENTRY_SIZE, 112);
VAL(MI3_ISP_SHARPNESS_AUTO_OFF, 8);
VAL(MI3_ISP_SHARPNESS_AUTO_N, 16);
VAL(MI3_ISP_SHARPNESS_ENTRY_SIZE, 368);
VAL(MI3_ISP_LEVEL_SIZE, 76);
VAL(MI3_ISP_LEVEL_AUTO_OFF, 8);
VAL(MI3_ISP_LEVEL_AUTO_N, 16);
VAL(MI3_ISP_LEVEL_ENTRY_SIZE, 4);
VAL(MI3_ISP_LEVEL_MAX, 100);
VAL(MI3_ISP_SATURATION_SIZE, 416);
VAL(MI3_ISP_SATURATION_AUTO_OFF, 8);
VAL(MI3_ISP_SATURATION_AUTO_N, 16);
VAL(MI3_ISP_SATURATION_ENTRY_SIZE, 24);
VAL(MI3_ISP_SATURATION_ALLSTR_OFF, 0);
VAL(MI3_ISP_SATURATION_ALLSTR_MAX, 127);
VAL(MI3_ISP_AE_STRATEGY_EX_SIZE, 660);
VAL(MI3_ISP_AWB_ATTR_SIZE, 1464);
VAL(MI3_ISP_AWB_ATTR_MODE_OFF, 4);
VAL(MI3_ISP_AWB_ATTR_RGAIN_OFF, 8);
VAL(MI3_ISP_AWB_ATTR_BGAIN_OFF, 14);
_Static_assert(MI3_ISP_AE_FLICKER_SIZE == sizeof(mi3_isp_ae_flicker_type_t),
               "SetFlicker takes one mi3_isp_ae_flicker_type_t");

VAL(MI3_AI_ERR_INVALID_DEVID, 0xA0042001U);
VAL(MI3_AI_ERR_INVALID_CHNGRPID, 0xA0042002U);
VAL(MI3_AI_ERR_ILLEGAL_PARAM, 0xA0042003U);
VAL(MI3_AI_ERR_NULL_PTR, 0xA0042006U);
VAL(MI3_AI_ERR_NOT_CONFIG, 0xA0042007U);
VAL(MI3_AI_ERR_NOT_SUPPORT, 0xA0042008U);
VAL(MI3_AI_ERR_NOT_PERM, 0xA0042009U);
VAL(MI3_AI_ERR_NOMEM, 0xA004200CU);
VAL(MI3_AI_ERR_NOBUF, 0xA004200DU);
VAL(MI3_AI_ERR_BUF_EMPTY, 0xA004200EU);
VAL(MI3_AI_ERR_BUF_FULL, 0xA004200FU);
VAL(MI3_AI_ERR_SYS_NOTREADY, 0xA0042010U);
VAL(MI3_AI_ERR_BUSY, 0xA0042012U);
VAL(MI3_AI_ERR_NOT_ENABLED, 0xA0042017U);
_Static_assert(sizeof(MI3_AI_ERR_NOBUF) == 4 && (MI3_AI_ERR_NOBUF > 0),
               "the AI error codes are unsigned 32-bit");
