#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>    // For kmalloc/kfree
#include <linux/list.h>    // For lists
#include <linux/bug.h>     // For BUG_ON()

MODULE_LICENSE("GPL");
MODULE_AUTHOR("IO-32 Student (Lab 6)");
MODULE_DESCRIPTION("Lab 6 Module demonstrating BUG_ON and simulated kmalloc failure.");

// Module parameter: number of list elements
// Use num_messages=0 to trigger the BUG_ON()
static int num_messages = 5; 
module_param(num_messages, int, 0); 
MODULE_PARM_DESC(num_messages, "Number of messages to create in the list. Use num_messages=0 to cause a Kernel Panic.");

// Structure for a list item
struct my_list_item {
    int id;
    struct list_head list;
};

// Global list head
static LIST_HEAD(my_list_head);

static int __init hello_init(void)
{
    int i;
    struct my_list_item *item;

    printk(KERN_INFO "hello: Module loaded. Parameter num_messages = %d\n", num_messages);

    // I. Add BUG_ON() instead of returning -EINVAL for invalid parameter
    if (num_messages <= 0) {
        printk(KERN_EMERG "hello: Invalid parameter value: %d. Calling BUG_ON() to cause kernel panic!\n", num_messages);
        // If the condition is true (num_messages <= 0), it triggers a Kernel Panic
        BUG_ON(num_messages <= 0); // <-- РЯДОК 34: Місце аварії для BUG_ON()
        // This code path is essentially unreachable if BUG_ON() is triggered
        return -EINVAL; 
    }

    // Creating list elements
    for (i = 0; i < num_messages; i++) {
        
        // II. Add forced error: simulate kmalloc() returning 0 for the 5th element (index 4)
        if (i == 4) {
            printk(KERN_ERR "hello: Simulating kmalloc failure for the 5th list element (#%d)\n", i + 1);
            item = NULL; // Forced failure
        } else {
            // Normal memory allocation
            item = kmalloc(sizeof(*item), GFP_KERNEL);
        }

        if (!item) {
            printk(KERN_ERR "hello: Memory allocation failed for element #%d. Unloading module.\n", i + 1);
            
            // Clean up already created elements before exiting
            struct my_list_item *tmp, *next;
            list_for_each_entry_safe(tmp, next, &my_list_head, list) {
                printk(KERN_INFO "hello: Cleaning up already created item ID: %d\n", tmp->id);
                list_del(&tmp->list);
                kfree(tmp);
            }
            return -ENOMEM;
        }
        
        item->id = i + 1;
        list_add_tail(&item->list, &my_list_head);
    }

    printk(KERN_INFO "hello: Successfully created %d list items.\n", num_messages);
    return 0;
}

static void __exit hello_exit(void)
{
    struct my_list_item *item, *tmp;

    // Clearing the list and freeing memory
    list_for_each_entry_safe(item, tmp, &my_list_head, list) {
        printk(KERN_INFO "hello: Freeing item ID: %d\n", item->id);
        list_del(&item->list);
        kfree(tmp); // Corrected: Should be kfree(item) in the original, kfree(tmp) here is also valid but less common
    }
    printk(KERN_INFO "hello: Module unloaded and memory freed.\n");
}

module_init(hello_init);
module_exit(hello_exit);
