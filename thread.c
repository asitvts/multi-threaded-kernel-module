#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/slab.h>

#define MAX_THREADS 10

static struct task_struct *threads[MAX_THREADS];

static int thread_func(void *arg) {
    int thread_id = *((int *)arg);
    kfree(arg);

    while (!kthread_should_stop()) {
        pr_info("thread %d simulating real work for 1 second\n", thread_id);
        pr_info("executing on cpu %d", (int)smp_processor_id());
        msleep(1000);
    }

    pr_info("thread %s finishing up\n", current->comm);
    return 0;
}

static int __init my_init(void) {
   

    for (int i = 0; i < MAX_THREADS; i++) {
        int *thread_id = kcalloc(1, sizeof(int), GFP_KERNEL);
        if (!thread_id)return -ENOMEM;
       
        *thread_id = i;

        threads[i] = kthread_create(thread_func, thread_id, "thread_%d", i);
        if (IS_ERR(threads[i])) {
            pr_err("Error creating thread %d\n", i);
            kfree(thread_id);
            threads[i] = NULL;
        } 
        else {
        	kthread_bind(threads[i], 0);
            wake_up_process(threads[i]);
        }
    }

    pr_info("All threads created successfully\n");
    return 0;
}

static void __exit my_exit(void) {
 
    for (int i = 0; i < MAX_THREADS; i++) {
        if (threads[i]) {
            kthread_stop(threads[i]);
            threads[i]=NULL;
        }
    }
    pr_info("All threads stopped\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_AUTHOR("Asit");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Multithreaded kernel module");

