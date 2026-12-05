/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_PONG_SNAPUSERD_DIAG_H
#define _LINUX_PONG_SNAPUSERD_DIAG_H

#include <linux/types.h>

struct task_struct;

enum pong_snap_event {
	PONG_SNAP_OPEN,
	PONG_SNAP_CLOSE,
	PONG_SNAP_ABSENT,
	PONG_SNAP_SIGKILL,
	PONG_SNAP_GROUP_EXIT,
	PONG_SNAP_LAST_EXIT,
};

extern bool pong_snap_timeline_enabled;
void pong_snap_dm(enum pong_snap_event event, const char *target, int owner, int detail);
void pong_snap_task(enum pong_snap_event event, struct task_struct *task, int detail);

#endif
