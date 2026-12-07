/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2026 Danro / danrogit */
/*
 * simpledrm's turned (and zoomed) copy, done by another driver -- on the
 * iPad 4 the SGX554's 2D engine (apple-sgx, stage=4).  simpledrm keeps its
 * CPU copy as the fallback: whenever the hook is absent, switched off
 * (simpledrm.accel=0) or returns an error, the CPU copies the clip.
 *
 * simpledrm calls ->copy() from its plane update, in process context (it may
 * sleep), with the damaged clip's source rows already cleaned to memory.  It
 * must return only when the copy is in the scanout (or failed, having left
 * the clip for the CPU).  Unregistering waits for a running copy.
 */
#ifndef __DRM_SIMPLEDRM_ACCEL_H__
#define __DRM_SIMPLEDRM_ACCEL_H__

#include <linux/errno.h>
#include <linux/kconfig.h>
#include <linux/types.h>
#include <drm/drm_rect.h>

struct simpledrm_accel_copy {
	const void *src;		/* the framebuffer's first pixel, kernel mapping */
	unsigned int src_pitch;		/* bytes a framebuffer line */
	unsigned int fb_width, fb_height;
	struct drm_rect clip;		/* upright, framebuffer pixels */
	unsigned int rotation;		/* 90 or 270, simpledrm's sense */
	unsigned int zoom;		/* 1 or 2 */
	unsigned int scan_width, scan_height, scan_pitch;	/* the scanout */
};

struct simpledrm_accel_ops {
	int (*copy)(void *priv, const struct simpledrm_accel_copy *c);
};

#if IS_REACHABLE(CONFIG_DRM_SIMPLEDRM)
int simpledrm_accel_register(const struct simpledrm_accel_ops *ops, void *priv);
void simpledrm_accel_unregister(const struct simpledrm_accel_ops *ops);
#else
static inline int simpledrm_accel_register(const struct simpledrm_accel_ops *ops, void *priv)
{
	return -ENODEV;
}

static inline void simpledrm_accel_unregister(const struct simpledrm_accel_ops *ops)
{
}
#endif

#endif
