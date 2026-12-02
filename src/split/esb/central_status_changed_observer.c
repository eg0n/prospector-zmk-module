/*
 * Copyright (c) 2026 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 */

/* With zmk-split-esb as the split transport there are no BLE connections
 * to watch, so map its per-peripheral link events onto the same
 * split_central_status_changed events the layouts already use. */

#include <zephyr/kernel.h>

#include <zmk/event_manager.h>
#include <zmk/prospector/peripheral_status.h>
#include <zmk_split_esb/events/peripheral_link_changed.h>

static int esb_link_listener(const zmk_event_t *eh) {
    const struct zmk_split_esb_peripheral_link_changed *ev =
        as_zmk_split_esb_peripheral_link_changed(eh);

    if (ev) {
        prospector_peripheral_status_set(ev->source, ev->connected);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(prospector_esb_link, esb_link_listener);
ZMK_SUBSCRIPTION(prospector_esb_link, zmk_split_esb_peripheral_link_changed);

/* Halves with a charger line report charging, in zmk-split-esb versions that have the event. */
#if __has_include(<zmk_split_esb/events/peripheral_charging_changed.h>)
#include <zmk_split_esb/events/peripheral_charging_changed.h>

static int esb_charging_listener(const zmk_event_t *eh) {
    const struct zmk_split_esb_peripheral_charging_changed *ev =
        as_zmk_split_esb_peripheral_charging_changed(eh);

    if (ev) {
        prospector_peripheral_charging_set(ev->source, ev->charging);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(prospector_esb_charging, esb_charging_listener);
ZMK_SUBSCRIPTION(prospector_esb_charging, zmk_split_esb_peripheral_charging_changed);
#endif
