#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/storage/disk_access.h>
#include <zephyr/fs/fs.h>
#include <ff.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(sd_writer, LOG_LEVEL_INF);

/* Define the FAT filesystem and mount point */
static FATFS fat_fs;
static struct fs_mount_t mp = {
    .type = FS_FATFS,
    .fs_data = &fat_fs,
    .mnt_point = "/SD:",
};

int main(void)
{
    struct fs_file_t file;
    char buffer[256];
    int rc;

    LOG_INF("Starting SD Card Writer on Alif DevKit E7...");
    k_msleep(1000); /* Give hardware a moment to stabilize */

    fs_file_t_init(&file);

    /* Mount the SD Card */
    LOG_INF("Mounting FAT32 SD card partition...");
    rc = fs_mount(&mp);
    if (rc != 0) {
        LOG_ERR("Failed to mount SD card. Error: %d", rc);
        return 0;
    }
    LOG_INF("SD card mounted successfully!");

    /* Open/Create the file */
    LOG_INF("Opening /SD:/numbers.txt for writing...");
    rc = fs_open(&file, "/SD:/numbers.txt", FS_O_CREATE | FS_O_WRITE);
    if (rc != 0) {
        LOG_ERR("Failed to open file. Error: %d", rc);
        fs_unmount(&mp);
        return 0;
    }

    /* Generate the data string (0 to 20) */
    int offset = 0;
    for (int i = 0; i <= 20; i++) {
        if (i < 20) {
            offset += snprintf(buffer + offset, sizeof(buffer) - offset, "%d,", i);
        } else {
            offset += snprintf(buffer + offset, sizeof(buffer) - offset, "%d\n", i);
        }
    }

    /* Write data to the file */
    rc = fs_write(&file, buffer, strlen(buffer));
    if (rc < 0) {
        LOG_ERR("Failed to write to file. Error: %d", rc);
    } else {
        LOG_INF("Success! Wrote %d bytes to numbers.txt.", rc);
        LOG_INF("Data payload: %s", buffer);
    }

    /* Clean up */
    fs_close(&file);
    fs_unmount(&mp);

    LOG_INF("Finished. It is now safe to remove the SD card.");
    return 0;
}