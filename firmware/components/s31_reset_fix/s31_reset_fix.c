/*
 * ESP32-S31 + ESP-IDF v6.1.0 only.
 *
 * In v6.1.0, esp_restart() and the panic handler reset the two CPU cores but not
 * the peripherals: esp_system_reset_modules_on_exit() is a stub (IDF-14841).
 * A running I2S/SPI DMA therefore keeps writing into RAM while the next boot is
 * already using that memory. Symptoms we saw: about one soft reboot in three
 * crashed a few seconds later with a DMA descriptor header in heap metadata,
 * and occasionally the board came back through the RTC watchdog.
 *
 * ESP-IDF v6.1.1 resets the DMA on restart. Prefer upgrading; remove this
 * component once you have.
 */
#include "esp_attr.h"
#include "esp_err.h"
#include "esp_private/startup_internal.h"
#include "soc/hp_sys_clkrst_struct.h"

#define PULSE(reg)  do { (reg) = 1; (reg) = 0; } while (0)

FORCE_INLINE_ATTR void reset_stale_peripherals(void)
{
    PULSE(HP_SYS_CLKRST.i2s0_ctrl0.reg_i2s0_apb_rst_en);
    PULSE(HP_SYS_CLKRST.i2s1_ctrl0.reg_i2s1_apb_rst_en);
    PULSE(HP_SYS_CLKRST.gpspi2_ctrl0.reg_gpspi2_rst_en);    /* display QSPI */
    PULSE(HP_SYS_CLKRST.ahb_pdma_ctrl0.reg_ahb_pdma_rst_en);
    PULSE(HP_SYS_CLKRST.axi_pdma_ctrl0.reg_axi_pdma_rst_en);
}

/* Before the CPU reset. IRAM only: no logging, no flash access. */
void __real_esp_cpu_reset(int core_id);

void IRAM_ATTR __wrap_esp_cpu_reset(int core_id)
{
    reset_stale_peripherals();
    __real_esp_cpu_reset(core_id);
}

/* Again early in the next boot, before the heap exists (init_heap is CORE priority 100). */
ESP_SYSTEM_INIT_FN(s31_reset_stale_peripherals, CORE, BIT(0), 5)
{
    reset_stale_peripherals();
    /* I2C is retained across a soft reset too. */
    PULSE(HP_SYS_CLKRST.i2c0_ctrl0.reg_i2c0_rst_en);
    return ESP_OK;
}
