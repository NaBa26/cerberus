#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/dfu/mcuboot.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/app_version.h>

#include "test_apps.h"

void test_anti_rollback_run(void)
{
    struct mcuboot_img_header hdr;
    int hdr_rc = boot_read_bank_header(FIXED_PARTITION_ID(slot0_partition), &hdr, sizeof(hdr));

    printk("\n=== CERBERUS BOOT ===\n");
    printk("[CERBERUS] COMPILED_VER=%u.%u.%u\n",
           APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_PATCHLEVEL);

    if (hdr_rc == 0) {
        printk("[CERBERUS] HEADER_VER=%u.%u.%u+%u\n",
               hdr.h.v1.sem_ver.major,
               hdr.h.v1.sem_ver.minor,
               hdr.h.v1.sem_ver.revision,
               hdr.h.v1.sem_ver.build_num);
    } else {
        printk("[CERBERUS] HEADER_ERR=%d\n", hdr_rc);
    }

    if (!boot_is_img_confirmed()) {
        int conf_rc = boot_write_img_confirmed();
        printk("[CERBERUS] CONFIRM_ACTION=%s (rc=%d)\n",
               conf_rc == 0 ? "OK" : "FAIL", conf_rc);
    }

    printk("[CERBERUS] CONFIRMED=%s\n",
           boot_is_img_confirmed() ? "YES" : "NO");

    while (1) {
        if (hdr_rc == 0) {
            printk("[CERBERUS] HEARTBEAT ver=%u.%u.%u\n",
                   hdr.h.v1.sem_ver.major,
                   hdr.h.v1.sem_ver.minor,
                   hdr.h.v1.sem_ver.revision);
        } else {
            printk("[CERBERUS] HEARTBEAT ver=%u.%u.%u\n",
                   APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_PATCHLEVEL);
        }
        k_sleep(K_SECONDS(5));
    }
}