/*
 * drv.h -- driver interface
 */

#ifndef DRV_H
#define DRV_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct drv Drv;
typedef struct drv_ops DrvOps;
typedef struct mesgs Mesgs;

typedef
enum drv_status
{
        DRV_OK = 0,
        DRV_ERR_INIT,
        DRV_ERR_IO,
        DRV_ERR_NOMEM,
        DRV_ERR_INVALID,
        DRV_ERR_UNSUPORTED,
        DRV_ERR_INTERNAL
} DrvStatus;

struct drv_ops
{
        DrvStatus (*init)(Drv* self);
        void      (*fini)(Drv* self);
};

struct drv
{
        const DrvOps* ops;
        Mesgs* msgs;
        void* userdata;
        DrvStatus status;
};

bool drv_load(Drv* d);
void drv_unload(Drv* d);
DrvStatus drv_status(Drv* d);

#endif /* DRV_H */

