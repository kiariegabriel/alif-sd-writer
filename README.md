# Alif DevKit E7 - Zephyr SD Card Writer

This project mounts a FAT32 SD card, creates `numbers.txt`, and writes a comma-separated sequence of numbers from 0 to 20. 

## Requirements
* Alif DevKit E7
* SD Card (Formatted to FAT32 / `vfat`)
* Alif Zephyr SDK environment installed

## How to Build and Flash
1. Navigate to your Alif Zephyr workspace (`~/zephyrproject/zephyr`).
2. Activate your python environment (`source ~/zephyrproject/.venv/bin/activate`).
3. Build the project using `west` for the High-Efficiency (HE) core:
   ```bash
   west build -p always -b alif_e7_dk/ae722f80f55d5xx/rtss_he /path/to/alif-sd-writer
   ```
4. Flash the compiled firmware to the board via USB:
   ```bash
   west flash
   ```
5. Open your serial monitor at 115200 baud to view the logs!