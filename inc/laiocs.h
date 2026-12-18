/**
 * Copyright (c) 2014 Microsoft Open Technologies, Inc.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License"); you may
 *    not use this file except in compliance with the License. You may obtain
 *    a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 *
 *    THIS CODE IS PROVIDED ON AN *AS IS* BASIS, WITHOUT WARRANTIES OR
 *    CONDITIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT
 *    LIMITATION ANY IMPLIED WARRANTIES OR CONDITIONS OF TITLE, FITNESS
 *    FOR A PARTICULAR PURPOSE, MERCHANTABILITY OR NON-INFRINGEMENT.
 *
 *    See the Apache Version 2.0 License for specific language governing
 *    permissions and limitations under the License.
 *
 *    Microsoft would like to thank the following companies for their review and
 *    assistance with these files: Intel Corporation, Mellanox Technologies Ltd,
 *    Dell Products, L.P., Facebook, Inc., Marvell International Ltd.
 *
 * @file    laiocs.h
 *
 * @brief   This module defines OCS for the LAI
 */

#if !defined (__LAIOCS_H_)
#define __LAIOCS_H_

#include <laitypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup LAIOCS LAI - OCS specific API definitions
 *
 * @{
 */

/**
 * @brief List of OCS cross connect attributes
 */
typedef enum _lai_ocs_cross_connect_attr_t
{
    /**
     * @brief Start of attributes
     */
    LAI_OCS_CROSS_CONNECT_ATTR_START,

    /**
     * @brief A side port
     *
     * @type lai_object_id_t
     * @flags MANDATORY_ON_CREATE | CREATE_ONLY
     * @objects LAI_OBJECT_TYPE_OCS_PORT
     */
    LAI_OCS_CROSS_CONNECT_ATTR_A_SIDE_PORT_ID = LAI_OCS_CROSS_CONNECT_ATTR_START,

    /**
     * @brief B side port
     *
     * @type lai_object_id_t
     * @flags MANDATORY_ON_CREATE | CREATE_ONLY
     * @objects LAI_OBJECT_TYPE_OCS_PORT
     */
    LAI_OCS_CROSS_CONNECT_ATTR_B_SIDE_PORT_ID,

    /**
     * @brief End of attributes
     */
    LAI_OCS_CROSS_CONNECT_ATTR_END,

    /** Custom range base value */
    LAI_OCS_CROSS_CONNECT_ATTR_CUSTOM_RANGE_START = 0x10000000,

    /** End of custom range base */
    LAI_OCS_CROSS_CONNECT_ATTR_CUSTOM_RANGE_END,

} lai_ocs_cross_connect_attr_t;

/**
 * @brief OCS cross-connect counter IDs in lai_get_ocs_cross_connect_stats() call
 */
typedef enum _lai_ocs_cross_connect_stat_t
{
    /**
     * @brief Start of statistics
     */
    LAI_OCS_CROSS_CONNECT_STAT_START,

    /**
     * @brief OCS cross-connect stat unknown, it is used to make build pass, more stats can be added later.
     *
     * @type lai_uint64_t
     * @iscounter false
     */
    LAI_OCS_CROSS_CONNECT_STAT_UNKNOWN = LAI_OCS_CROSS_CONNECT_STAT_START,

    /**
     * @brief End of statistics
     */
    LAI_OCS_CROSS_CONNECT_STAT_END,

} lai_ocs_cross_connect_stat_t;

/**
 * @brief Create cross connect entry.
 *
 * @param[out] ocs_cross_connect_id OCS cross connect id
 * @param[in] linecard_id Linecard id on which the cross connect exists
 * @param[in] attr_count Number of attributes
 * @param[in] attr_list Array of attributes
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_create_ocs_cross_connect_fn)(
        _Out_ lai_object_id_t *ocs_cross_connect_id,
        _In_ lai_object_id_t linecard_id,
        _In_ uint32_t attr_count,
        _In_ const lai_attribute_t *attr_list);

/**
 * @brief Remove cross connect entry
 *
 * @param[in] ocs_cross_connect_id OCS cross connect Id
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_remove_ocs_cross_connect_fn)(
        _In_ lai_object_id_t ocs_cross_connect_id);

/**
 * @brief Set cross connect entry attribute
 *
 * @param[in] ocs_cross_connect_id OCS cross connect id
 * @param[in] attr Attribute
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_set_ocs_cross_connect_attribute_fn)(
        _In_ lai_object_id_t ocs_cross_connect_id,
        _In_ const lai_attribute_t *attr);

/**
 * @brief Get OCS cross connect entry attribute
 *
 * @param[in] ocs_cross_connect_id OCS cross connect id
 * @param[in] attr_count Number of attributes
 * @param[inout] attr_list Array of attributes
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_cross_connect_attribute_fn)(
        _In_ lai_object_id_t ocs_cross_connect_id,
        _In_ uint32_t attr_count,
        _Inout_ lai_attribute_t *attr_list);

/**
 * @brief Get OCS cross-connect statistics counters. Deprecated for backward compatibility.
 *
 * @param[in] ocs_cross_connect_id OCS cross-connect id
 * @param[in] number_of_counters Number of counters in the array
 * @param[in] counter_ids Specifies the array of counter ids
 * @param[out] counters Array of resulting counter values.
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_cross_connect_stats_fn)(
        _In_ lai_object_id_t ocs_cross_connect_id,
        _In_ uint32_t number_of_counters,
        _In_ const lai_stat_id_t *counter_ids,
        _Out_ lai_stat_value_t *counters);

/**
 * @brief Get OCS cross-connect statistics counters extended.
 *
 * @param[in] ocs_cross_connect_id OCS cross-connect id
 * @param[in] number_of_counters Number of counters in the array
 * @param[in] counter_ids Specifies the array of counter ids
 * @param[in] mode Statistics mode
 * @param[out] counters Array of resulting counter values.
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_cross_connect_stats_ext_fn)(
        _In_ lai_object_id_t ocs_cross_connect_id,
        _In_ uint32_t number_of_counters,
        _In_ const lai_stat_id_t *counter_ids,
        _In_ lai_stats_mode_t mode,
        _Out_ lai_stat_value_t *counters);

/**
 * @brief Clear OCS cross-connect statistics counters.
 *
 * @param[in] ocs_cross_connect_id OCS cross-connect id
 * @param[in] number_of_counters Number of counters in the array
 * @param[in] counter_ids Specifies the array of counter ids
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_clear_ocs_cross_connect_stats_fn)(
        _In_ lai_object_id_t ocs_cross_connect_id,
        _In_ uint32_t number_of_counters,
        _In_ const lai_stat_id_t *counter_ids);

/**
 * @brief Attribute data for OCS port override state parameter
 */
typedef enum _lai_ocs_port_override_state_t
{
    /**
     * @brief Default, port status to be determined by presence of cross-connect
     */
    LAI_OCS_PORT_OVERRIDE_STATE_NORMAL,

    /**
     * @brief Regardless of cross-connect presence state, blocks the port
     */
    LAI_OCS_PORT_OVERRIDE_STATE_FORCE_BLOCKED

} lai_ocs_port_override_state_t;

/**
 * @brief Attribute data for OCS port status parameter
 */
typedef enum _lai_ocs_port_status_t
{
    /**
     * @brief Default status for any port which is with no configuration
     */
    LAI_OCS_PORT_STATUS_BLOCKED,

    /**
     * @brief Status when device is performing the switching.
     */
    LAI_OCS_PORT_STATUS_TUNING,

    /**
     * @brief Status when the device has finished switching.
     */
    LAI_OCS_PORT_STATUS_TUNED,

    /**
     * @brief This is not a configuration or permanent failure flag. It is meant as a status in the port tuning state machine, for example, when software fails to apply a beam steering state to the OCS module due to some communication issue. It is up to the vendor to determine what constitutes a failure in port tuning. Note that the "failed" status is not an all-inclusive status but only used at times that the software knows of a certain failure in tuning.
     */
    LAI_OCS_PORT_STATUS_FAILED

} lai_ocs_port_status_t;

/**
 * @brief List of OCS port attributes
 */
typedef enum _lai_ocs_port_attr_t
{
    /**
     * @brief Start of device port attributes
     */
    LAI_OCS_PORT_ATTR_START,

    /**
     * @brief Unique identifier for a port
     *
     * @type char
     * @flags MANDATORY_ON_CREATE | CREATE_ONLY
     */
    LAI_OCS_PORT_ATTR_NAME = LAI_OCS_PORT_ATTR_START,

    /**
     * @brief Line input port or output port.
     *
     * @type lai_port_type_t
     * @flags MANDATORY_ON_CREATE | CREATE_ONLY
     */
    LAI_OCS_PORT_ATTR_PORT_TYPE,

    /**
     * @brief Overrides the status imposed by the programmed cross-connects
     *
     * @type lai_ocs_port_override_state_t
     * @flags CREATE_AND_SET
     * @default LAI_OCS_PORT_OVERRIDE_STATE_NORMAL
     */
    LAI_OCS_PORT_ATTR_OVERRIDE_STATE,

    /**
     * @brief Operational status of the port
     *
     * @type lai_ocs_port_status_t
     * @flags READ_ONLY
     */
    LAI_OCS_PORT_ATTR_OPER_STATUS,

    /**
     * @brief Admin state
     *
     * @type lai_admin_state_t
     * @flags CREATE_AND_SET
     */
    LAI_OCS_PORT_ATTR_ADMIN_STATE,

    /**
     * @brief Low threshold
     *
     * @type lai_double_t
     * @flags CREATE_AND_SET
     */
    LAI_OCS_PORT_ATTR_LOW_THRESHOLD,

    /**
     * @brief High threshold
     *
     * @type lai_double_t
     * @flags CREATE_AND_SET
     */
    LAI_OCS_PORT_ATTR_HIGH_THRESHOLD,

    /**
     * @brief End of attributes
     */
    LAI_OCS_PORT_ATTR_END,

    /** Custom range base value */
    LAI_OCS_PORT_ATTR_CUSTOM_RANGE_START = 0x10000000,

    /** End of custom range base */
    LAI_OCS_PORT_ATTR_CUSTOM_RANGE_END,

} lai_ocs_port_attr_t;

/**
 * @brief OCS port counter IDs in lai_get_ocs_port_stats() call
 */
typedef enum _lai_ocs_port_stat_t
{
    /**
     * @brief Start of statistics
     */
    LAI_OCS_PORT_STAT_START,

    /**
     * @brief Input power
     *
     * @type lai_double_t
     * @unit dBm
     * @precision precision2
     * @iscounter false
     */
    LAI_OCS_PORT_STAT_INPUT_POWER = LAI_OCS_PORT_STAT_START,

    /**
     * @brief Output power
     *
     * @type lai_double_t
     * @unit dBm
     * @precision precision2
     * @iscounter false
     */
    LAI_OCS_PORT_STAT_OUTPUT_POWER,

    /**
     * @brief End of statistics
     */
    LAI_OCS_PORT_STAT_END,

} lai_ocs_port_stat_t;

/**
 * @brief Defines the operational status of the OCS port
 */
typedef struct _lai_ocs_port_status_notification_t
{
    /**
     * @brief OCS Port id.
     *
     * @objects LAI_OBJECT_TYPE_OCS_PORT
     */
    lai_object_id_t port_id;

    /** OCS port operational status */
    lai_ocs_port_status_t port_state;

} lai_ocs_port_status_notification_t;

/**
 * @brief Create port entry.
 *
 * @param[out] ocs_port_id OCS port id
 * @param[in] linecard_id Linecard id on which the OCS port exists
 * @param[in] attr_count Number of attributes
 * @param[in] attr_list Array of attributes
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_create_ocs_port_fn)(
        _Out_ lai_object_id_t *ocs_port_id,
        _In_ lai_object_id_t linecard_id,
        _In_ uint32_t attr_count,
        _In_ const lai_attribute_t *attr_list);

/**
 * @brief Remove port entry
 *
 * @param[in] ocs_port_id OCS port Id
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_remove_ocs_port_fn)(
        _In_ lai_object_id_t ocs_port_id);

/**
 * @brief Set port entry attribute
 *
 * @param[in] ocs_port_id OCS port id
 * @param[in] attr Attribute
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_set_ocs_port_attribute_fn)(
        _In_ lai_object_id_t ocs_port_id,
        _In_ const lai_attribute_t *attr);

/**
 * @brief Get OCS port entry attribute
 *
 * @param[in] ocs_port_id OCS port id
 * @param[in] attr_count Number of attributes
 * @param[inout] attr_list Array of attributes
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_port_attribute_fn)(
        _In_ lai_object_id_t ocs_port_id,
        _In_ uint32_t attr_count,
        _Inout_ lai_attribute_t *attr_list);

/**
 * @brief Get OCS port statistics counters. Deprecated for backward compatibility.
 *
 * @param[in] ocs_port_id OCS port id
 * @param[in] number_of_counters Number of counters in the array
 * @param[in] counter_ids Specifies the array of counter ids
 * @param[out] counters Array of resulting counter values.
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_port_stats_fn)(
        _In_ lai_object_id_t ocs_port_id,
        _In_ uint32_t number_of_counters,
        _In_ const lai_stat_id_t *counter_ids,
        _Out_ lai_stat_value_t *counters);

/**
 * @brief Get OCS port statistics counters extended.
 *
 * @param[in] ocs_port_id OCS port id
 * @param[in] number_of_counters Number of counters in the array
 * @param[in] counter_ids Specifies the array of counter ids
 * @param[in] mode Statistics mode
 * @param[out] counters Array of resulting counter values.
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_port_stats_ext_fn)(
        _In_ lai_object_id_t ocs_port_id,
        _In_ uint32_t number_of_counters,
        _In_ const lai_stat_id_t *counter_ids,
        _In_ lai_stats_mode_t mode,
        _Out_ lai_stat_value_t *counters);

/**
 * @brief Clear OCS port statistics counters.
 *
 * @param[in] ocs_port_id OCS port id
 * @param[in] number_of_counters Number of counters in the array
 * @param[in] counter_ids Specifies the array of counter ids
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_clear_ocs_port_stats_fn)(
        _In_ lai_object_id_t ocs_port_id,
        _In_ uint32_t number_of_counters,
        _In_ const lai_stat_id_t *counter_ids);

/**
 * @brief OCS port state change notification
 *
 * @count data[count]
 *
 * @param[in] count Number of notifications
 * @param[in] data Array of OCS port operational status
 */
typedef void (*lai_linecard_ocs_port_state_change_notification_fn)(
        _In_ uint32_t count,
        _In_ const lai_ocs_port_status_notification_t *data);

/**
 * @brief OCS cross connect factory data stat IDs
 *
 * @flags Contains flags
 */
typedef enum _lai_ocs_cross_connect_factory_data_stat_t
{
    /**
     * @brief Start of statistics
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_STAT_START,

    /**
     * @brief A placeholder
     *
     * @type lai_uint64_t
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_STAT_NOT_USE = LAI_OCS_CROSS_CONNECT_FACTORY_DATA_STAT_START,

    /**
     * @brief End of statistics
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_STAT_END,

} lai_ocs_cross_connect_factory_data_stat_t;

/**
 * @brief List of OCS cross connect factory data attributes. Inventory data for all possible cross-connects,
 * factory insertion loss measurements
 */
typedef enum _lai_ocs_cross_connect_factory_data_attr_t
{
    /**
     * @brief Start of attributes
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_START,

    /**
     * @brief Name of A side port in a cross connection
     *
     * @type char
     * @flags READ_ONLY
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_A_SIDE_PORT_NAME = LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_START,

    /**
     * @brief Name of B side port in a cross connection.
     *
     * @type char
     * @flags READ_ONLY
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_B_SIDE_PORT_NAME,

    /**
     * @brief Center frequency at which insertion loss is measured, e.g., 229.1 (O-band) 193.5, use int32 for representation of decimal value
     *
     * List of center frequency values. Use int32 for representation of decimal value with 3 fraction digits
     *
     * @type lai_s32_list_t
     * @flags READ_ONLY
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_FREQUENCY_THZ,

    /**
     * @brief Internal temperature sensor that correlates with the ambient temperature at which
     * the insertion loss is measured in Celsius, e.g., 25.00
     *
     * List of temperatures. Use int32 for representation of decimal value with 2 fraction digits
     *
     * @type lai_s32_list_t
     * @flags READ_ONLY
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_MEASURED_TEMPERATURE,

    /**
     * @brief Factory insertion loss in dB, e.g. 1.23
     *
     * List of insertion loss values. Use int32 for representation of decimal value with 2 fraction digits
     *
     * @type lai_s32_list_t
     * @flags READ_ONLY
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_INSERTION_LOSS_DB,

    /**
     * @brief Factory insertion loss in dB, e.g. 1.23
     *
     * List of insertion loss accuracy values. Use int32 for representation of decimal value with 2 fraction digits
     *
     * @type lai_s32_list_t
     * @flags READ_ONLY
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_INSERTION_LOSS_ACCURACY_DB,

    /**
     * @brief End of attributes
     */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_END,

    /** Custom range base value */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_CUSTOM_RANGE_START = 0x10000000,

    /** End of custom range base */
    LAI_OCS_CROSS_CONNECT_FACTORY_DATA_ATTR_CUSTOM_RANGE_END,

} lai_ocs_cross_connect_factory_data_attr_t;

/**
 * @brief Create OCS cross connect factory data entry.
 *
 * @param[out] ocs_cross_connect_factory_data_id OCS cross connect factory data id
 * @param[in] linecard_id Linecard id on which the cross connect factory data exists
 * @param[in] attr_count Number of attributes
 * @param[in] attr_list Array of attributes
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_create_ocs_cross_connect_factory_data_fn)(
        _Out_ lai_object_id_t *ocs_cross_connect_factory_data_id,
        _In_ lai_object_id_t linecard_id,
        _In_ uint32_t attr_count,
        _In_ const lai_attribute_t *attr_list);

/**
 * @brief Remove OCS cross connect factory data entry
 *
 * @param[in] ocs_cross_connect_factory_data_id OCS cross connect Id
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_remove_ocs_cross_connect_factory_data_fn)(
        _In_ lai_object_id_t ocs_cross_connect_factory_data_id);

/**
 * @brief Set OCS cross connect factory data entry attribute
 *
 * @param[in] ocs_cross_connect_factory_data_id OCS cross connect id
 * @param[in] attr Attribute
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_set_ocs_cross_connect_factory_data_attribute_fn)(
        _In_ lai_object_id_t ocs_cross_connect_factory_data_id,
        _In_ const lai_attribute_t *attr);

/**
 * @brief Get OCS cross connect factory data attribute
 *
 * @param[in] ocs_cross_connect_factory_data_id OCS cross connect id
 * @param[in] attr_count Number of attributes
 * @param[inout] attr_list Array of attributes
 *
 * @return #LAI_STATUS_SUCCESS on success, failure status code on error
 */
typedef lai_status_t (*lai_get_ocs_cross_connect_factory_data_attribute_fn)(
        _In_ lai_object_id_t ocs_cross_connect_factory_data_id,
        _In_ uint32_t attr_count,
        _Inout_ lai_attribute_t *attr_list);

/**
 * @brief OCS methods table retrieved with lai_api_query()
 */
typedef struct _lai_ocs_api_t
{
    lai_create_ocs_port_fn                                     create_ocs_port;
    lai_remove_ocs_port_fn                                     remove_ocs_port;
    lai_set_ocs_port_attribute_fn                              set_ocs_port_attribute;
    lai_get_ocs_port_attribute_fn                              get_ocs_port_attribute;
    lai_bulk_object_create_fn                                  create_ocs_ports;
    lai_bulk_object_remove_fn                                  remove_ocs_ports;
    lai_bulk_object_set_attribute_fn                           set_ocs_ports_attribute;
    lai_bulk_object_get_attribute_fn                           get_ocs_ports_attribute;
    lai_get_ocs_port_stats_fn                                  get_ocs_port_stats;
    lai_get_ocs_port_stats_ext_fn                              get_ocs_port_stats_ext;
    lai_clear_ocs_port_stats_fn                                clear_ocs_port_stats;
    lai_create_ocs_cross_connect_fn                            create_ocs_cross_connect;
    lai_remove_ocs_cross_connect_fn                            remove_ocs_cross_connect;
    lai_set_ocs_cross_connect_attribute_fn                     set_ocs_cross_connect_attribute;
    lai_get_ocs_cross_connect_attribute_fn                     get_ocs_cross_connect_attribute;
    lai_get_ocs_cross_connect_stats_fn                         get_ocs_cross_connect_stats;
    lai_get_ocs_cross_connect_stats_ext_fn                     get_ocs_cross_connect_stats_ext;
    lai_clear_ocs_cross_connect_stats_fn                       clear_ocs_cross_connect_stats;
    lai_bulk_object_create_fn                                  create_ocs_cross_connects;
    lai_bulk_object_remove_fn                                  remove_ocs_cross_connects;
    lai_bulk_object_set_attribute_fn                           set_ocs_cross_connects_attribute;
    lai_bulk_object_get_attribute_fn                           get_ocs_cross_connects_attribute;
    lai_create_ocs_cross_connect_factory_data_fn               create_ocs_cross_connect_factory_data;
    lai_remove_ocs_cross_connect_factory_data_fn               remove_ocs_cross_connect_factory_data;
    lai_set_ocs_cross_connect_factory_data_attribute_fn        set_ocs_cross_connect_factory_data_attribute;
    lai_get_ocs_cross_connect_factory_data_attribute_fn        get_ocs_cross_connect_factory_data_attribute;
    lai_bulk_object_create_fn                                  create_ocs_cross_connect_factory_datas;
    lai_bulk_object_remove_fn                                  remove_ocs_cross_connect_factory_datas;
    lai_bulk_object_set_attribute_fn                           set_ocs_cross_connect_factory_datas_attribute;
    lai_bulk_object_get_attribute_fn                           get_ocs_cross_connect_factory_datas_attribute;

} lai_ocs_api_t;

/**
 * @}
 */
#ifdef __cplusplus
}
#endif

#endif /** __LAIOCS_H_ */
