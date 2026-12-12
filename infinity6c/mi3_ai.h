/*
 * mi3_ai.h -- the audio input (AI) module: capture devices, the interfaces
 * (ADC, digital microphone) they attach, and the captured data.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_AI_H
#define MI3_AI_H

#include <stdint.h>

#include "mi3_common.h"

/* An audio input interface: a pair of ADC or digital-microphone slots. */
typedef enum {
    MI3_AI_IF_ADC_AB = 1,
    MI3_AI_IF_DMIC_A_01 = 3,
} mi3_ai_if_t;

/* Sample rate. An enumeration in MI; holds MI's value, the rate in Hz. */
typedef uint32_t mi3_audio_rate_t;

/* Sample encoding. */
typedef enum {
    MI3_AUDIO_FORMAT_PCM_S16_LE = 0,
} mi3_audio_format_t;

/* Channels per frame. */
typedef enum {
    MI3_AUDIO_SOUND_MODE_MONO = 1,
    MI3_AUDIO_SOUND_MODE_STEREO = 2,
} mi3_audio_sound_mode_t;

/* How a capture device is opened. */
typedef struct {
    mi3_audio_format_t format;
    mi3_audio_sound_mode_t sound_mode;
    mi3_audio_rate_t sample_rate;
    uint32_t period_size;
    uint8_t interleaved; /* flag */
} mi3_ai_attr_t;

/* One read of captured audio: up to eight buffers with their lengths in bytes. */
typedef struct {
    void *buffer[8];
    uint32_t byte[8];
    uint64_t pts;
    uint64_t seq;
} mi3_ai_data_t;

/*
 * Error codes the MI_AI_* entry points return. They are unsigned 32-bit
 * values; the entry points return int, so compare as (uint32_t)ret.
 */
#define MI3_AI_ERR_INVALID_DEVID 0xA0042001U
#define MI3_AI_ERR_INVALID_CHNGRPID 0xA0042002U
#define MI3_AI_ERR_ILLEGAL_PARAM 0xA0042003U
#define MI3_AI_ERR_NULL_PTR 0xA0042006U
#define MI3_AI_ERR_NOT_CONFIG 0xA0042007U
#define MI3_AI_ERR_NOT_SUPPORT 0xA0042008U
#define MI3_AI_ERR_NOT_PERM 0xA0042009U
#define MI3_AI_ERR_NOMEM 0xA004200CU
/* The group's user-side queue is missing, or a non-blocking read found it empty. */
#define MI3_AI_ERR_NOBUF 0xA004200DU
/* Nothing has been captured yet. */
#define MI3_AI_ERR_BUF_EMPTY 0xA004200EU
#define MI3_AI_ERR_BUF_FULL 0xA004200FU
#define MI3_AI_ERR_SYS_NOTREADY 0xA0042010U
#define MI3_AI_ERR_BUSY 0xA0042012U
#define MI3_AI_ERR_NOT_ENABLED 0xA0042017U

#endif /* MI3_AI_H */
