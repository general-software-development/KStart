#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/capability.h>

static struct proc_dir_entry *kstart_dir;
static struct proc_dir_entry *panic_entry;

static ssize_t panic_write(struct file *file,
                           const char __user *buf,
                           size_t count,
                           loff_t *pos)
{
    if (!capable(CAP_SYS_BOOT))
        return -EPERM;

    if (!count)
        return 0;

    pr_warn("kstart: panic requested\n");

    return count;
}

static const struct proc_ops panic_ops = {
    .proc_write = panic_write,
};

static int __init kstart_init(void)
{
    kstart_dir = proc_mkdir("kstart", NULL);

    if (!kstart_dir)
        return -ENOMEM;

    panic_entry = proc_create(
        "panic", 0200, kstart_dir, &panic_ops
    );

    if (!panic_entry) {
        proc_remove(kstart_dir);
        return -ENOMEM;
    }

    return 0;
}

static void __exit kstart_exit(void)
{
    proc_remove(panic_entry);
    proc_remove(kstart_dir);
}

module_init(kstart_init);
module_exit(kstart_exit);

MODULE_LICENSE("GPL");