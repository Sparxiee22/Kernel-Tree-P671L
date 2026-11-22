// SPDX-License-Identifier: GPL-2.0-only
/*
 *  CPUfreq policy governor 'SperfMax'
 *  Locks CPU clock speed strictly to maximum hardware frequency without dropping.
 *  Created for SparxieDev custom kernel optimization.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/cpufreq.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/workqueue.h>

struct sperfmax_policy_info {
	struct cpufreq_policy *policy;
	struct delayed_work work;
};

static void sperfmax_work_fn(struct work_struct *work)
{
	struct sperfmax_policy_info *info = container_of(to_delayed_work(work),
							 struct sperfmax_policy_info,
							 work);
	struct cpufreq_policy *policy = info->policy;
	unsigned int max_freq;

	if (!policy || !cpu_online(policy->cpu))
		return;

	max_freq = policy->cpuinfo.max_freq;
	if (!max_freq)
		max_freq = policy->max;

	/* Thread-safe override of target frequency with rwsem protection */
	if (policy->cur != max_freq) {
		down_write(&policy->rwsem);
		if (policy->governor_data == info && cpu_online(policy->cpu)) {
			policy->max = max_freq;
			policy->min = max_freq;
			__cpufreq_driver_target(policy, max_freq, CPUFREQ_RELATION_H);
		}
		up_write(&policy->rwsem);
	}

	/* Periodically check every 500ms if CPU is still online */
	if (cpu_online(policy->cpu))
		schedule_delayed_work_on(policy->cpu, &info->work, msecs_to_jiffies(500));
}

static void sperfmax_limits_policy(struct cpufreq_policy *policy)
{
	unsigned int target_freq = policy->cpuinfo.max_freq;

	if (!target_freq)
		target_freq = policy->max;

	/* Lock policy limits to absolute hardware maximum */
	policy->max = target_freq;
	policy->min = target_freq;

	pr_debug("sperfmax: locking CPU%u to %u kHz\n", policy->cpu, target_freq);
	__cpufreq_driver_target(policy, target_freq, CPUFREQ_RELATION_H);
}

static int sperfmax_init_policy(struct cpufreq_policy *policy)
{
	struct sperfmax_policy_info *info;

	info = kzalloc(sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->policy = policy;
	INIT_DELAYED_WORK(&info->work, sperfmax_work_fn);
	policy->governor_data = info;
	return 0;
}

static void sperfmax_exit_policy(struct cpufreq_policy *policy)
{
	struct sperfmax_policy_info *info = policy->governor_data;

	if (info) {
		cancel_delayed_work_sync(&info->work);
		kfree(info);
		policy->governor_data = NULL;
	}
}

static int sperfmax_start_policy(struct cpufreq_policy *policy)
{
	struct sperfmax_policy_info *info = policy->governor_data;

	sperfmax_limits_policy(policy);

	if (info)
		schedule_delayed_work_on(policy->cpu, &info->work, msecs_to_jiffies(500));

	return 0;
}

static void sperfmax_stop_policy(struct cpufreq_policy *policy)
{
	struct sperfmax_policy_info *info = policy->governor_data;

	if (info)
		cancel_delayed_work_sync(&info->work);
}

static struct cpufreq_governor cpufreq_gov_sperfmax = {
	.name		= "SperfMax",
	.owner		= THIS_MODULE,
	.flags		= CPUFREQ_GOV_STRICT_TARGET,
	.init		= sperfmax_init_policy,
	.exit		= sperfmax_exit_policy,
	.start		= sperfmax_start_policy,
	.stop		= sperfmax_stop_policy,
	.limits		= sperfmax_limits_policy,
};

MODULE_AUTHOR("SparxieDev & Antigravity");
MODULE_DESCRIPTION("CPUfreq policy governor 'sperfmax'");
MODULE_LICENSE("GPL");

cpufreq_governor_init(cpufreq_gov_sperfmax);
cpufreq_governor_exit(cpufreq_gov_sperfmax);
