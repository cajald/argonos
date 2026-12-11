/*
 * drv.c -- drivers
 */

/*
 * do dependencies.
 *
 * For example:
 *                   | tty |
 *    keyboard driver     character display driver
 *        (usbhid)           (charfb_adapter)
 *           |                       |
 *           v                       v
 *          usb                  fblimine
 *
 * The tty driver needs a keyboard driver and characted display driver, here
 * USB HID, which depends on the HID driver, and a character driver, here the
 * framebuffer to character glue driver, and fblimine, a Limine-provided
 * framebuffer.
 */
	
#include <drv.h>

#include <list.h>

void
drv_init(void)
{
        list_init(drivers);
}

static bool
drv_is_registered(Drv* drv)
{
        List* node;
        list_foreach(node, drivers) {
                if (list_entry(node, Drv, link) == drv)
                        return true;
        }

        return false;
}

bool
drv_register(Drv* drv)
{
        if (drv == NULL || drv->ops == NULL)
                return false;

        if (drv_is_registered(drv))
                return false;

        list_init(&drv->link);

        drv->loading = false;
        drv->loaded = false;
        drv->status = DRV_OK;

        list_push_back(drivers, &drv->link);

        return true;
}


/* Find the best driver for a capability, lower priority => better */
static Drv*
drv_find_provider(Drv* requester, DrvCap cap)
{
        Drv* cand;
        Drv* best = NULL;

        list_for_each_entry(cand, drivers, link, Drv) {
                if (cand == requester)
                        continue;

                if (!drv_caps_has(&cand->provides, cap))
                        continue;

                if (best == NULL || cand->priority < best->priority)
                        best = cand;
        }

        return best;
}

bool
drv_load(Drv* drv)
{
        DrvCap cap;
        Drv* dep;
	DrvStatus status;

        if (drv == NULL || drv->ops == NULL || drv->ops->init == NULL)
                return false;
        if (!drv_is_registered(drv))
                /* only registered drivers are allowed */
                return false;
        if (drv->loaded)
                /* only unloaded drivers can be loaded */
                return false;
        drv->loading = true;

        for (cap = 1; cap != 0; cap <<= 1) {
                if (!drv_caps_has(&drv->needs, cap))
                        continue;
                dep = drv_find_provider(drv, cap);
                if (dep == NULL) {
                        drv->status = dep->status;
                        goto fail;
                }
        }

        /* Initialize the driver */
        status = drv->ops->init(drv);
        drv->status = status;
        if (status != DRV_OK)
                goto fail;
        drv->loaded = true;
        drv->loading = false;

	return true;
fail:
        drv->loading = false;
        drv->loaded = false;
        /* TODO: log this */
        return false;
}

DrvStatus
drv_status(Drv* drv)
{
        if (drv == NULL)
                return DRV_ERR_INVALID;
        return drv->status;
}

/* Set a capability */
void
drv_caps_set(DrvCaps* caps, DrvCap cap)
{
        if (caps == NULL)
                return;
        *caps |= cap;
}

/* Get if a capability is set */
bool
drv_caps_has(const DrvCaps* caps, DrvCap cap)
{
        if (caps == NULL)
                return false;
        return (*caps & cap) == cap;
}

/* Check whether all needed capabilities are available */
bool
drv_caps_contains(const DrvCaps* avail, const DrvCaps* req)
{
        if (avail == NULL || req == NULL)
                return false;
        return (*avail  & *req) == *req;
}

