/* SPDX-FileCopyrightText: 2024 Google LLC */
/* SPDX-License-Identifier: Apache-2.0 */

#pragma once

#include "comm/ble/gap_le_connection.h"
#include "comm/ble/gatt_client_operations.h"
#include <bluetooth/gatt.h>
#include <btutil/bt_device.h>

// Stubs for ppogatt.c dependencies that are not otherwise faked in this test.
//
// The bt_lock-held send path (gatt_client_characteristic_get_handle_and_connection +
// bt_driver_gatt_write_without_response) is never taken under test, because
// stubs_bt_lock.h reports bt_lock_is_held() == false; the test exercises the
// gatt_client_op_write_without_response path captured by fake_gatt_client_operations.
// gatt_client_discovery_rediscover_all is invoked fire-and-forget from a KernelBG
// callback after meta-read retries are exhausted and has no observable effect here.

uint16_t gatt_client_characteristic_get_handle_and_connection(
    BLECharacteristic characteristic_ref, GAPLEConnection **connection_out) {
  return 0;
}

BTErrno bt_driver_gatt_write_without_response(GAPLEConnection *connection, const uint8_t *value,
                                              size_t value_length, uint16_t att_handle) {
  return BTErrnoOK;
}

BTErrno gatt_client_discovery_rediscover_all(const BTDeviceInternal *device) {
  return BTErrnoOK;
}
