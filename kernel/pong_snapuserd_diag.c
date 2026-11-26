// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kobject.h>
#include <linux/ktime.h>
#include <linux/pid.h>
#include <linux/pong_snapuserd_diag.h>
#include <linux/sched.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/sysfs.h>

#define PONG_EVENTS 32
#define PONG_OWNERS 16

struct pong_event {
	u64 ns;
	int owner, task, actor, detail;
	enum pong_snap_event event;
	char target[25];
	char comm[TASK_COMM_LEN];
};

struct pong_owner {
	u64 start;
	int tgid;
	bool group_exit_seen;
};

static const char * const pong_names[] = {
	[PONG_SNAP_OPEN] = "open", [PONG_SNAP_CLOSE] = "close",
	[PONG_SNAP_ABSENT] = "absent", [PONG_SNAP_SIGKILL] = "kill",
	[PONG_SNAP_GROUP_EXIT] = "group", [PONG_SNAP_LAST_EXIT] = "last",
};
static DEFINE_RAW_SPINLOCK(pong_lock);
static struct pong_event pong_ring[PONG_EVENTS];
static struct pong_owner pong_owners[PONG_OWNERS];
static unsigned int pong_head, pong_count, pong_lost, pong_owner_head;
bool pong_snap_timeline_enabled __ro_after_init;

static struct pong_owner *pong_find_owner(struct task_struct *task)
{
	u64 start = task->group_leader->start_boottime;
	int tgid = task_tgid_nr(task);
	unsigned int i;

	for (i = 0; i < PONG_OWNERS; i++)
		if (pong_owners[i].tgid == tgid && pong_owners[i].start == start)
			return &pong_owners[i];
	return NULL;
}

static void pong_append(enum pong_snap_event event, const char *target, int owner,
			int task, int detail)
{
	struct pong_event *row = &pong_ring[pong_head];

	row->ns = ktime_get_ns();
	row->event = event;
	row->owner = owner;
	row->task = task;
	row->actor = task_tgid_nr(current);
	row->detail = detail;
	strscpy(row->comm, current->comm);
	strscpy(row->target, target);
	pong_head = (pong_head + 1) % PONG_EVENTS;
	if (pong_count < PONG_EVENTS)
		pong_count++;
	else
		pong_lost++;
}

void pong_snap_dm(enum pong_snap_event event, const char *target, int owner, int detail)
{
	struct pong_owner *entry;
	unsigned long flags;

	raw_spin_lock_irqsave(&pong_lock, flags);
	if (event == PONG_SNAP_OPEN && !pong_find_owner(current)) {
		entry = &pong_owners[pong_owner_head++ % PONG_OWNERS];
		*entry = (struct pong_owner){ .tgid = owner, .start = current->group_leader->start_boottime };
	}
	pong_append(event, target, owner, task_pid_nr(current), detail);
	raw_spin_unlock_irqrestore(&pong_lock, flags);
}

void pong_snap_task(enum pong_snap_event event, struct task_struct *task, int detail)
{
	struct pong_owner *owner;
	unsigned long flags;

	raw_spin_lock_irqsave(&pong_lock, flags);
	owner = pong_find_owner(task);
	if (!owner && strcmp(task->group_leader->comm, "snapuserd"))
		goto out;
	if (event == PONG_SNAP_GROUP_EXIT && owner) {
		if (owner->group_exit_seen)
			goto out;
		owner->group_exit_seen = true;
	}
	pong_append(event, task->group_leader->comm, task_tgid_nr(task), task_pid_nr(task), detail);
out:
	raw_spin_unlock_irqrestore(&pong_lock, flags);
}

static ssize_t pong_timeline_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	unsigned long flags;
	unsigned int i, first;
	ssize_t len;

	raw_spin_lock_irqsave(&pong_lock, flags);
	len = sysfs_emit(buf, "v1 lost=%u ns event owner task actor detail comm target\n", pong_lost);
	first = (pong_head + PONG_EVENTS - pong_count) % PONG_EVENTS;
	for (i = 0; i < pong_count; i++) {
		const struct pong_event *r = &pong_ring[(first + i) % PONG_EVENTS];

		len += sysfs_emit_at(buf, len, "%llu %s %d %d %d %d %s %s\n",
				    r->ns, pong_names[r->event], r->owner, r->task,
				    r->actor, r->detail, r->comm, r->target);
	}
	raw_spin_unlock_irqrestore(&pong_lock, flags);
	return len;
}

static struct kobj_attribute pong_timeline_attr =
	__ATTR(pong_snapuserd_timeline, 0400, pong_timeline_show, NULL);

static int __init pong_timeline_init(void)
{
	return pong_snap_timeline_enabled ? sysfs_create_file(kernel_kobj, &pong_timeline_attr.attr) : 0;
}
late_initcall(pong_timeline_init);

static int __init pong_timeline_setup(char *value)
{
	return !kstrtobool(value, &pong_snap_timeline_enabled);
}
__setup("pong.snapuserd_timeline=", pong_timeline_setup);
