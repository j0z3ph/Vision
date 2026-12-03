#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Progra Avanzada");
MODULE_DESCRIPTION("Hola Mundo");

static int __init hola_init(void) {
    pr_info("Hola desde el kernel\n");
    return 0;
}

static void __exit hola_exit(void) {
    pr_info("Adios desde el kernel\n");
}

module_init(hola_init);
module_exit(hola_exit);
