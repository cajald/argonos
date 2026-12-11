/*
 * main.c -- entry point
 */

#include <stdint.h>

#include <drv.h>
#include <list.h>

extern void hang(void);

extern Drv vgacons;

List* drivers;

void
kmain(void)
{
        drv_init();
        drv_load(&vgacons);
        hang();
}

