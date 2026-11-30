#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/delay.h>

MODULE_DESCRIPTION("Hilos");
MODULE_AUTHOR("Programacion Avanzada");
MODULE_LICENSE("GPL");

static struct task_struct *hilo_kernel;

static int funcion_hilo_kernel(void *data)
{
    while (!kthread_should_stop())
    {
        pr_info("Hilo de kernel en ejecucion\n");
        ssleep(2);
    }
    return 0;
}

static int __init modulo_inicio(void)
{
    hilo_kernel = kthread_run(funcion_hilo_kernel, NULL, "mi_hilo_kernel");
    if (IS_ERR(hilo_kernel))
    {
        pr_err("No se pudo crear el hilo de kernel\n");
        return PTR_ERR(hilo_kernel);
    }
    return 0;
}

static void __exit modulo_fin(void)
{
    if (hilo_kernel)
    {
        kthread_stop(hilo_kernel);
    }
    pr_info("Modulo descargado\n");
}

module_init(modulo_inicio);
module_exit(modulo_fin);