/*
 * drv.h -- driver interface
 */

#ifndef DRV_H
#define DRV_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <list.h>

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

typedef uint64_t DrvCaps;
typedef uint64_t DrvCap;

#define DRC_DEV		(UINT64_C(1) << 0)
#define DRC_FRAMEBUF	(UINT64_C(1) << 1)
#define DRC_KBD		(UINT64_C(1) << 2)
#define DRC_MOUSE	(UINT64_C(1) << 3)
#define DRC_IO		(UINT64_C(1) << 4)
#define DRC_CHARDPY	(UINT64_C(1) << 5)
#define DRC_OTHERS	(UINT64_C(1) << 6)

/*
 ********************************************
 * WHAT TO DO IF YOU EXCEED 64 CAPABILITIES *
 ********************************************
 *
 * If you see this and there are more than 64 capabilities on the kernel (this
 * would eventually happen) you just have to switch the capabilities to an
 * enum of sequential integer IDs and then make DrvCaps something like:
 *
 * #define DRV_CAP_MAX 256
 * #define DRV_CAP_WORDS (DRV_CAP_MAX / 64)
 *
 * typedef struct drv_caps DrvCaps;
 * struct drv_caps
 * {
 *         uint64_t bits[DRV_CAP_WORDS];
 * };
 *
 * And implement drv_caps_set drv_caps_has and drv_caps_contains.
 */

struct mesgs
{
        char* msg;
        List link;
};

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
        List link;

        bool loading;
        bool loaded;

        DrvCaps needs;
        DrvCaps provides;
        uint32_t priority;
};

bool drv_load(Drv* d);
void drv_unload(Drv* d);
DrvStatus drv_status(Drv* d);
void drv_init(void);
extern List* drivers;
bool drv_register(Drv* d);

void drv_caps_set(DrvCaps* caps, DrvCap cap);
bool drv_caps_has(const DrvCaps* caps, DrvCap cap);
bool drv_caps_contains(const DrvCaps* available, const DrvCaps* required);

#endif /* DRV_H */

