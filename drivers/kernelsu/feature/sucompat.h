#ifndef __KSU_H_SUCOMPAT
#define __KSU_H_SUCOMPAT
#include <asm/ptrace.h>
#include <linux/types.h>
#include <linux/version.h>
#include <linux/jump_label.h>
#include <linux/fs.h>

extern struct static_key_true ksu_su_compat_enabled;

void ksu_sucompat_init(void);
void ksu_sucompat_exit(void);

int ksu_handle_faccessat(int *dfd, struct filename **filename, int *mode, int *__unused_flags);
int ksu_handle_stat(int *dfd, struct filename **filename, int *flags);

#ifdef CONFIG_KSU_SUSFS
struct user_arg_ptr;
int ksu_handle_execveat_sucompat(int *fd, struct filename **filename_ptr,
    void *argv_user, void *envp_user, int *__never_use_flags);
int ksu_handle_execveat(int *fd, struct filename **filename_ptr, void *argv,
    void *envp, int *flags);
#endif

/*
 * Per-process "unprivillege" flag — used by the non-tracepoint code path
 * (#ifndef CONFIG_KSU_TRACEPOINT_HOOK) to mark processes that should skip
 * su-compat checks.  Uses thread_info flag bit 34 (bit 33 is taken by
 * SUSFS TIF_PROC_UMOUNTED).
 */
#ifndef CONFIG_KSU_TRACEPOINT_HOOK
#include <linux/sched.h>
#include <linux/thread_info.h>
#define TIF_KSU_PROC_UNPRIVILLEGE 34

static inline bool ksu_is_current_proc_unprivillege(void)
{
	return test_thread_flag(TIF_KSU_PROC_UNPRIVILLEGE);
}

static inline void ksu_set_current_proc_unprivillege(void)
{
	set_thread_flag(TIF_KSU_PROC_UNPRIVILLEGE);
}

static inline void ksu_clear_current_proc_unprivillege(void)
{
	clear_thread_flag(TIF_KSU_PROC_UNPRIVILLEGE);
}
#endif /* !CONFIG_KSU_TRACEPOINT_HOOK */

#endif /* __KSU_H_SUCOMPAT */
