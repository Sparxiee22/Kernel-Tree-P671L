// SPDX-License-Identifier: GPL-2.0-only
/*
 *  DEVFREQ governor 'SperfMax'
 *  Locks GPU / DEVFREQ clock speed strictly to maximum hardware frequency without dropping.
 *  Created for SparxieDev custom kernel optimization.
 */

#include <linux/devfreq.h>
#include <linux/module.h>
#include <linux/slab.h>
#include "governor.h"

static int devfreq_sperfmax_func(struct devfreq *df, unsigned long *freq)
{
	struct devfreq_dev_profile *profile = df->profile;
	unsigned long max_freq = 0;
	int i;

	if (profile && profile->freq_table && profile->max_state) {
		for (i = 0; i < profile->max_state; i++) {
			if (profile->freq_table[i] > max_freq)
				max_freq = profile->freq_table[i];
		}
	}

	if (!max_freq)
		max_freq = DEVFREQ_MAX_FREQ;

	/*
	 * Return max hardware frequency smoothly without corrupting
	 * df->scaling_min_freq / df->scaling_max_freq, which breaks
	 * Mali power-gating and causes GPU job timeout crashes.
	 */
	*freq = max_freq;
	return 0;
}

static int devfreq_sperfmax_handler(struct devfreq *devfreq,
				    unsigned int event, void *data)
{
	int ret = 0;

	switch (event) {
	case DEVFREQ_GOV_START:
		if (!devfreq->profile->polling_ms)
			devfreq->profile->polling_ms = 500;
		if (devfreq->profile->timer < 0 || devfreq->profile->timer >= DEVFREQ_TIMER_NUM)
			devfreq->profile->timer = DEVFREQ_TIMER_DELAYED;

		devfreq_monitor_start(devfreq);

		mutex_lock(&devfreq->lock);
		ret = update_devfreq(devfreq);
		mutex_unlock(&devfreq->lock);
		break;

	case DEVFREQ_GOV_STOP:
		devfreq_monitor_stop(devfreq);
		break;

	case DEVFREQ_GOV_UPDATE_INTERVAL:
		devfreq_update_interval(devfreq, (unsigned int *)data);
		break;

	case DEVFREQ_GOV_SUSPEND:
		devfreq_monitor_suspend(devfreq);
		break;

	case DEVFREQ_GOV_RESUME:
		devfreq_monitor_resume(devfreq);
		break;

	default:
		break;
	}

	return ret;
}

static struct devfreq_governor devfreq_sperfmax = {
	.name = "SperfMax",
	.attrs = DEVFREQ_GOV_ATTR_POLLING_INTERVAL | DEVFREQ_GOV_ATTR_TIMER,
	.get_target_freq = devfreq_sperfmax_func,
	.event_handler = devfreq_sperfmax_handler,
};

static int __init devfreq_sperfmax_init(void)
{
	int ret;

	ret = devfreq_add_governor(&devfreq_sperfmax);
	if (ret)
		pr_err("%s: failed to add sperfmax governor (%d)\n", __func__, ret);

	return ret;
}
subsys_initcall(devfreq_sperfmax_init);

static void __exit devfreq_sperfmax_exit(void)
{
	devfreq_remove_governor(&devfreq_sperfmax);
}
module_exit(devfreq_sperfmax_exit);

MODULE_AUTHOR("SparxieDev & Antigravity");
MODULE_DESCRIPTION("DEVFREQ governor 'SperfMax' - locks clock speed to maximum");
MODULE_LICENSE("GPL");
