#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

/* 启用USB CDC功能（关键） */
#define RT_USING_USBDEV
#define RT_USING_CDC_ACM

/* 定义USB CDC设备名称 */
#define CDC_ACM_DEV_NAME "vcom"

/* 全局串口设备句柄 */
static rt_device_t cdc_acm_dev = RT_NULL;

/* OLED初始化（保留之前的代码，不影响） */
#define OLED_I2C_BUS_NAME "i2c1"
static struct rt_i2c_bus_device *oled_i2c_bus = RT_NULL;
static void oled_send_cmd(rt_uint8_t cmd) { /* 保留原有OLED指令发送代码 */ }
static void oled_init(void) { /* 保留原有OLED初始化代码 */ }

int main(void)
{
    rt_err_t ret = RT_EOK;

    // 1. 初始化OLED（可选，先保证USB识别）
    oled_init();

    // 2. 初始化USB CDC（核心：让USB-DEV被识别）
    cdc_acm_dev = rt_device_find(CDC_ACM_DEV_NAME);
    if (cdc_acm_dev == RT_NULL)
    {
        rt_kprintf("Can't find CDC ACM device!\n");
    }
    else
    {
        // 以读写模式打开USB虚拟串口
        ret = rt_device_open(cdc_acm_dev, RT_DEVICE_OFLAG_RDWR);
        if (ret == RT_EOK)
        {
            rt_kprintf("USB-DEV (vcom) open success!\n");
        }
        else
        {
            rt_kprintf("USB-DEV open failed: %d\n", ret);
        }
    }

    // 3. 打印测试（同时会通过USB-DBG和USB-DEV输出）
    rt_kprintf("RT-Spark Day1 OK!\n");

    while (1)
    {
        rt_thread_mdelay(1000);
        rt_kprintf("running...\n");
    }
}

/* 务必在rtconfig.h中添加以下配置（否则USB功能不生效） */
// #define RT_USING_USBDEV
// #define RT_USING_CDC_ACM
// #define RT_USING_USB_OTG_FS  // 星火1号USB-DEV是OTG FS
