#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched/signal.h>

// change these urself inside the ""
MODULE_LICENSE("GPL");
MODULE_AUTHOR("");
MODULE_DESCRIPTION("0");

// put the name of the process here replace the zero
static char *target_process_name = "0";

module_param(target_process_name, charp, 0000);
MODULE_PARM_DESC(target_process_name, "Name of the target process to find");


static pid_t find_pid_by_name(const char *name) {
    struct task_struct *task;
    pid_t pid = -1;


    for_each_process(task) {
        if (strcmp(task->comm, name) == 0) {
            printk(KERN_INFO "Found process '%s' with PID: %d\n", name, task->pid);
            pid = task->pid;
            break;
        }
    }

    if (pid == -1)
        printk(KERN_INFO "Process '%s' not found.\n", name);

    return pid;
}

static int __init process_finder_init(void) {
    printk(KERN_INFO "Process Finder Module Loaded.\n");
    find_pid_by_name(target_process_name);
    return 0;
}

static void __exit process_finder_exit(void) {
    printk(KERN_INFO "Process Finder Module Unloaded.\n");
}

module_init(process_finder_init);
module_exit(process_finder_exit);
