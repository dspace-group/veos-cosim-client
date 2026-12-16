// Copyright dSPACE SE & Co. KG. All rights reserved.

#pragma once

// NOLINTBEGIN

#include <stddef.h>
#include <stdint.h>

#if (defined __GNUC__) && (!defined _DOXYGEN)
#ifdef DSVEOSCOSIM_EXPORT
#define DSVEOSCOSIM_API __attribute__((__visibility__("default")))
#else
#define DSVEOSCOSIM_API
#endif
#elif (defined _MSC_VER)
#if defined(DSVEOSCOSIM_EXPORT)
#define DSVEOSCOSIM_API __declspec(dllexport)
#elif defined(DSVEOSCOSIM_IMPORT)
#define DSVEOSCOSIM_API __declspec(dllimport)
#else
#define DSVEOSCOSIM_API
#endif
#else
#define DSVEOSCOSIM_API
#endif

#ifdef __cplusplus
#define DSVEOSCOSIM_EXTERN extern "C"
#else
#define DSVEOSCOSIM_EXTERN extern
#endif

#define DSVEOSCOSIM_DECL DSVEOSCOSIM_EXTERN DSVEOSCOSIM_API

/**
 * \brief Defines the conversion factor between DsVeosCoSim_SimulationTime and seconds in data type double.
 */
#define DSVEOSCOSIM_SIMULATION_TIME_RESOLUTION_PER_SECOND 1e9

/**
 * \brief Converts the given simulation time to a double in seconds.
 * \param simulationTime    The simulation time to convert.
 */
#define DSVEOSCOSIM_SIMULATION_TIME_TO_SECONDS(simulationTime)                     \
    ((double)(simulationTime) / DSVEOSCOSIM_SIMULATION_TIME_RESOLUTION_PER_SECOND)

/**
 * \brief Defines the maximum length of a CAN message payload.
 */
enum {
    DSVEOSCOSIM_CAN_MESSAGE_MAX_LENGTH = 64
};

/**
 * \brief Defines the maximum length of an Ethernet message payload.
 */
enum {
    DSVEOSCOSIM_ETH_MESSAGE_MAX_LENGTH = 9018
};

/**
 * \brief Defines the maximum length of a LIN message payload.
 */
enum {
    DSVEOSCOSIM_LIN_MESSAGE_MAX_LENGTH = 8
};

/**
 * \brief Defines the maximum length of a FlexRay message payload.
 */
enum {
    DSVEOSCOSIM_FLEXRAY_MESSAGE_MAX_LENGTH = 254
};

/**
 * \brief Defines the maximum length of an Ethernet address (MAC address).
 */
enum {
    DSVEOSCOSIM_ETH_ADDRESS_LENGTH = 6
};

/**
 * \brief Represents a handle to be used for communicating with a dSPACE VEOS CoSim server.
 */
typedef void* DsVeosCoSim_Handle;

/**
 * \brief Represents the simulation time in nanoseconds.
 */
typedef int64_t DsVeosCoSim_SimulationTime;

/**
 * \brief Represents an IO signal id.
 */
typedef uint32_t DsVeosCoSim_IoSignalId;

/**
 * \brief Represents a bus controller id.
 */
typedef uint32_t DsVeosCoSim_BusControllerId;

/**
 * \brief Represents a result of a function.
 */
typedef enum DsVeosCoSim_Result {
    /**
     * \brief Will be returned if the API function was successful.
     */
    DsVeosCoSim_Result_Ok,

    /**
     * \brief Will be returned if the API function finished with a generic error.
     */
    DsVeosCoSim_Result_Error,

    /**
     * \brief Will be returned if the reception API function found an empty buffer.
     */
    DsVeosCoSim_Result_Empty,

    /**
     * \brief Will be returned if the transmit API function found a full buffer.
     */
    DsVeosCoSim_Result_Full,

    /**
     * \brief Will be returned if the argument to an API function was invalid.
     */
    DsVeosCoSim_Result_InvalidArgument,

    /**
     * \brief Will be returned if the API function detected a connection lost to the dSPACE VEOS CoSim server.
     */
    DsVeosCoSim_Result_Disconnected,

    /**
     * \brief Will be returned if the API function detected a timeout.
     */
    DsVeosCoSim_Result_Timeout,

    DsVeosCoSim_Result_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_Result;

/**
 * \brief Represents a command for the non-blocking API.
 */
typedef enum DsVeosCoSim_Command {
    /**
     * \brief No command.
     */
    DsVeosCoSim_Command_None,

    /**
     * \brief Simulation step command.
     */
    DsVeosCoSim_Command_Step,

    /**
     * \brief Simulation start command.
     */
    DsVeosCoSim_Command_Start,

    /**
     * \brief Simulation stop command.
     */
    DsVeosCoSim_Command_Stop,

    /**
     * \brief Simulation terminate command.
     */
    DsVeosCoSim_Command_Terminate,

    /**
     * \brief Simulation pause command.
     */
    DsVeosCoSim_Command_Pause,

    /**
     * \brief Simulation continue command.
     */
    DsVeosCoSim_Command_Continue,

    /**
     * \brief Simulation terminate finished command.
     */
    DsVeosCoSim_Command_TerminateFinished,

    /**
     * \brief Simulation ping command.
     */
    DsVeosCoSim_Command_Ping,

    DsVeosCoSim_Command_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_Command;

/**
 * \brief Represents the severity of a log message.
 */
typedef enum DsVeosCoSim_Severity {
    /**
     * \brief Error message.
     */
    DsVeosCoSim_Severity_Error,

    /**
     * \brief Warning message.
     */
    DsVeosCoSim_Severity_Warning,

    /**
     * \brief Information message.
     */
    DsVeosCoSim_Severity_Info,

    /**
     * \brief Trace message.
     */
    DsVeosCoSim_Severity_Trace,

    DsVeosCoSim_Severity_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_Severity;

/**
 * \brief Represents the reason of a simulation termination.
 */
typedef enum DsVeosCoSim_TerminateReason {
    /**
     * \brief Simulation finished successfully.
     */
    DsVeosCoSim_TerminateReason_Finished,

    /**
     * \brief Simulation terminated with an error.
     */
    DsVeosCoSim_TerminateReason_Error,

    DsVeosCoSim_TerminateReason_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_TerminateReason;

/**
 * \brief Represents the connection state.
 */
typedef enum DsVeosCoSim_ConnectionState {
    /**
     * \brief Disconnected.
     */
    DsVeosCoSim_ConnectionState_Disconnected,

    /**
     * \brief Connected.
     */
    DsVeosCoSim_ConnectionState_Connected,

    DsVeosCoSim_ConnectionState_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_ConnectionState;

/**
 * \brief Represents the simulation state.
 */
typedef enum DsVeosCoSim_SimulationState {
    /**
     * \brief Unloaded.
     */
    DsVeosCoSim_SimulationState_Unloaded,

    /**
     * \brief Stopped.
     */
    DsVeosCoSim_SimulationState_Stopped,

    /**
     * \brief Running.
     */
    DsVeosCoSim_SimulationState_Running,

    /**
     * \brief Paused.
     */
    DsVeosCoSim_SimulationState_Paused,

    /**
     * \brief Terminated.
     */
    DsVeosCoSim_SimulationState_Terminated,

    DsVeosCoSim_SimulationState_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_SimulationState;

/**
 * \brief Represents the data type of IO signal.
 */
typedef enum DsVeosCoSim_DataType {
    /**
     * \brief Boolean. Underlying data type is uint8. 0 is equal to false, != 0 is equal to true.
     */
    DsVeosCoSim_DataType_Bool = 1,

    /**
     * \brief Signed integer with 8 bits.
     */
    DsVeosCoSim_DataType_Int8,

    /**
     * \brief Signed integer with 16 bits.
     */
    DsVeosCoSim_DataType_Int16,

    /**
     * \brief Signed integer with 32 bits.
     */
    DsVeosCoSim_DataType_Int32,

    /**
     * \brief Signed integer with 64 bits.
     */
    DsVeosCoSim_DataType_Int64,

    /**
     * \brief Unsigned integer with 8 bits.
     */
    DsVeosCoSim_DataType_UInt8,

    /**
     * \brief Unsigned integer with 16 bits.
     */
    DsVeosCoSim_DataType_UInt16,

    /**
     * \brief Unsigned integer with 32 bits.
     */
    DsVeosCoSim_DataType_UInt32,

    /**
     * \brief Unsigned integer with 64 bits.
     */
    DsVeosCoSim_DataType_UInt64,

    /**
     * \brief Floating point with 32 bits.
     */
    DsVeosCoSim_DataType_Float32,

    /**
     * \brief Floating point with 64 bits.
     */
    DsVeosCoSim_DataType_Float64,

    DsVeosCoSim_DataType_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_DataType;

/**
 * \brief Represents the size kind of IO signal.
 */
typedef enum DsVeosCoSim_SizeKind {
    /**
     * \brief The IO signal size is fixed.
     */
    DsVeosCoSim_SizeKind_Fixed = 1,

    /**
     * \brief The IO signal size is variable.
     */
    DsVeosCoSim_SizeKind_Variable,

    DsVeosCoSim_SizeKind_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_SizeKind;

/**
 * \brief Represents the type of the LIN controller.
 */
typedef enum DsVeosCoSim_LinControllerType {
    /**
     * \brief LIN controller is a responder.
     */
    DsVeosCoSim_LinControllerType_Responder = 1,

    /**
     * \brief LIN controller is a commander.
     */
    DsVeosCoSim_LinControllerType_Commander,

    DsVeosCoSim_LinControllerType_INT_MAX_SENTINEL_DO_NOT_USE_ = INT32_MAX
} DsVeosCoSim_LinControllerType;

/**
 * \brief Underlying data type of the flags of a CAN message.
 */
typedef uint32_t DsVeosCoSim_CanMessageFlags;

/**
 * \brief Represents the flags of a CAN message.
 */
enum {
    /**
     * \brief CAN message will be transmitted to sender as well.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_CanMessageFlags_Loopback = 1,

    /**
     * \brief CAN message could not be transmitted due to an error at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_CanMessageFlags_Error = 2,

    /**
     * \brief CAN message was dropped due to a full buffer at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_CanMessageFlags_Drop = 4,

    /**
     * \brief CAN message id uses the extended range.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_CanMessageFlags_ExtendedId = 8,

    /**
     * \brief CAN message has a bit rate switch.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_CanMessageFlags_BitRateSwitch = 16,

    /**
     * \brief CAN message is a CANFD message.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_CanMessageFlags_FlexibleDataRateFormat = 32,

    /**
     * \brief CAN message is a wake event.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_CanMessageFlags_WakeEvent = 64,
};

/**
 * \brief Underlying data type of the flags of an Ethernet message.
 */
typedef uint32_t DsVeosCoSim_EthMessageFlags;

/**
 * \brief Represents the flags of an Ethernet message.
 */
enum {
    /**
     * \brief Ethernet message will be transmitted to sender as well.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_EthMessageFlags_Loopback = 1,

    /**
     * \brief Ethernet message could not be transmitted due to an error at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_EthMessageFlags_Error = 2,

    /**
     * \brief Ethernet message was dropped due to a full buffer at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_EthMessageFlags_Drop = 4,

    /**
     * \brief Ethernet message is a wake event.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_EthMessageFlags_WakeEvent = 8,
};

/**
 * \brief Underlying data type of the flags of a LIN message.
 */
typedef uint32_t DsVeosCoSim_LinMessageFlags;

/**
 * \brief Represents the flags of a LIN message.
 */
enum {
    /**
     * \brief LIN message will be transmitted to sender as well.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_LinMessageFlags_Loopback = 1,

    /**
     * \brief LIN message could not be transmitted due to an error at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_LinMessageFlags_Error = 2,

    /**
     * \brief LIN message was dropped due to a full buffer at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_LinMessageFlags_Drop = 4,

    /**
     * \brief LIN message is a header.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_LinMessageFlags_Header = 8,

    /**
     * \brief LIN message is a response.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_LinMessageFlags_Response = 16,

    /**
     * \brief LIN message is a wake event.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_LinMessageFlags_WakeEvent = 32,

    /**
     * \brief LIN message is a sleep event.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_LinMessageFlags_SleepEvent = 64,

    /**
     * \brief LIN message uses the enhanced checksum.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_LinMessageFlags_EnhancedChecksum = 128,

    /**
     * \brief LIN message will only be used for the next header.
     *        For transmitted messages only.
     */
    DsVeosCoSim_LinMessageFlags_TransferOnce = 256,

    /**
     * \brief LIN header could not be transmitted. Another LIN header was sent at the same time.
     *        For received messages only.
     */
    DsVeosCoSim_LinMessageFlags_ParityFailure = 512,

    /**
     * \brief LIN response could not be transmitted. Another LIN response was sent at the same time.
     *        For received messages only.
     */
    DsVeosCoSim_LinMessageFlags_Collision = 1024,

    /**
     * \brief No response received for the last header.
     *        For received messages only.
     */
    DsVeosCoSim_LinMessageFlags_NoResponse = 2048
};

/**
 * \brief Underlying data type of the flags of a FlexRay message.
 */
typedef uint32_t DsVeosCoSim_FrMessageFlags;

/**
 * \brief Represents the flags of a FlexRay message.
 */
enum {
    /**
     * \brief FlexRay message will be transmitted to sender as well.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_Loopback = 1,

    /**
     * \brief FlexRay message could not be transmitted due to an error at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_FrMessageFlags_Error = 2,

    /**
     * \brief FlexRay message was dropped due to a full buffer at the dSPACE VEOS CoSim server.
     *        For received messages only.
     */
    DsVeosCoSim_FrMessageFlags_Drop = 4,

    /**
     * \brief FlexRay message is a startup frame.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_Startup = 8,

    /**
     * \brief FlexRay message is a sync frame.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_SyncFrame = 16,

    /**
     * \brief FlexRay message is a null frame.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_NullFrame = 32,

    /**
     * \brief FlexRay message uses the payload preamble.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_PayloadPreamble = 64,

    /**
     * \brief FlexRay message will only be transmitted in one cycle, otherwise message will be retransmitted in every
     *        upcoming cycle. For transmitted messages only.
     */
    DsVeosCoSim_FrMessageFlags_TransferOnce = 128,

    /**
     * \brief FlexRay message is transmitted on Channel A.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_ChannelA = 256,

    /**
     * \brief FlexRay message is transmitted on Channel B.
     *        For received and transmitted messages.
     */
    DsVeosCoSim_FrMessageFlags_ChannelB = 512,
};

/**
 * \brief Contains information about an I/O signal.
 */
typedef struct DsVeosCoSim_IoSignal {
    /**
     * \brief The unique identifier of the I/O signal.
     */
    DsVeosCoSim_IoSignalId id;

    /**
     * \brief The exact length of the I/O signal if it is of fixed length or the maximum length if it is of
     *        variable size.
     */
    uint32_t length;

    /**
     * \brief The data type of the I/O signal.
     */
    DsVeosCoSim_DataType dataType;

    /**
     * \brief The size kind of the the I/O signal.
     */
    DsVeosCoSim_SizeKind sizeKind;

    /**
     * \brief The name of the I/O signal.
     */
    const char* name;
} DsVeosCoSim_IoSignal;

/**
 * \brief Contains information about a CAN controller.
 */
typedef struct DsVeosCoSim_CanController {
    /**
     * \brief The unique identifier of the CAN controller.
     */
    DsVeosCoSim_BusControllerId id;

    /**
     * \brief The maximum queue size of the CAN controller.
     */
    uint32_t queueSize;

    /**
     * \brief The baud rate of the CAN controller.
     */
    uint64_t bitsPerSecond;

    /**
     * \brief The baud rate of the CAN controller for CAN FD.
     */
    uint64_t flexibleDataRateBitsPerSecond;

    /**
     * \brief The name of the CAN controller.
     */
    const char* name;

    /**
     * \brief The name of the CAN channel.
     */
    const char* channelName;

    /**
     * \brief The name of the CAN cluster.
     */
    const char* clusterName;
} DsVeosCoSim_CanController;

/**
 * \brief Contains information about a CAN message.
 */
typedef struct DsVeosCoSim_CanMessage {
    /**
     * \brief Contains the virtual simulation time at which the CAN message was received. Only for received messages.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the CAN controller over which the CAN message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief The CAN message ID.
     */
    uint32_t id;

    /**
     * \brief The flags of the CAN message.
     */
    DsVeosCoSim_CanMessageFlags flags;

    /**
     * \brief The length of the CAN message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The CAN message payload.
     */
    const uint8_t* data;
} DsVeosCoSim_CanMessage;

/**
 * \brief Contains information about a CAN message container.
 */
typedef struct DsVeosCoSim_CanMessageContainer {
    /**
     * \brief Contains the virtual simulation time at which the CAN message container was received. Only for
     *        received message containers.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief Unique id of the CAN controller.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief Reserved for future use.
     */
    uint32_t reserved;

    /**
     * \brief The CAN message ID.
     */
    uint32_t id;

    /**
     * \brief The flags of the CAN message.
     */
    DsVeosCoSim_CanMessageFlags flags;

    /**
     * \brief The length of the CAN message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The CAN message payload.
     */
    uint8_t data[DSVEOSCOSIM_CAN_MESSAGE_MAX_LENGTH];
} DsVeosCoSim_CanMessageContainer;

/**
 * \brief Contains information about an Ethernet controller.
 */
typedef struct DsVeosCoSim_EthController {
    /**
     * \brief The unique identifier of the Ethernet controller.
     */
    DsVeosCoSim_BusControllerId id;

    /**
     * \brief The maximum queue size of the Ethernet controller.
     */
    uint32_t queueSize;

    /**
     * \brief The baud rate of the Ethernet controller.
     */
    uint64_t bitsPerSecond;

    /**
     * \brief The MAC address of the Ethernet controller.
     */
    uint8_t macAddress[DSVEOSCOSIM_ETH_ADDRESS_LENGTH];

    /**
     * \brief The name of the Ethernet controller.
     */
    const char* name;

    /**
     * \brief The name of the Ethernet channel.
     */
    const char* channelName;

    /**
     * \brief The name of the Ethernet cluster.
     */
    const char* clusterName;
} DsVeosCoSim_EthController;

/**
 * \brief Contains information about an Ethernet message.
 */
typedef struct DsVeosCoSim_EthMessage {
    /**
     * \brief Contains the virtual simulation time at which the Ethernet message was received. Only for
     *        received messages.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the Ethernet controller over which the Ethernet message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief Reserved for future use.
     */
    uint32_t reserved;

    /**
     * \brief The flags of the Ethernet message.
     */
    DsVeosCoSim_EthMessageFlags flags;

    /**
     * \brief The length of the Ethernet message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The Ethernet message payload.
     */
    const uint8_t* data;
} DsVeosCoSim_EthMessage;

/**
 * \brief Contains information about an Ethernet message container.
 */
typedef struct DsVeosCoSim_EthMessageContainer {
    /**
     * \brief Contains the virtual simulation time at which the Ethernet message container was received. Only for
     *        received message containers.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the Ethernet controller over which the Ethernet message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief Reserved for future use.
     */
    uint32_t reserved;

    /**
     * \brief The flags of the Ethernet message.
     */
    DsVeosCoSim_EthMessageFlags flags;

    /**
     * \brief The length of the Ethernet message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The Ethernet message payload.
     */
    uint8_t data[DSVEOSCOSIM_ETH_MESSAGE_MAX_LENGTH];
} DsVeosCoSim_EthMessageContainer;

/**
 * \brief Contains information about a LIN controller.
 */
typedef struct DsVeosCoSim_LinController {
    /**
     * \brief The unique identifier of the LIN controller.
     */
    DsVeosCoSim_BusControllerId id;

    /**
     * \brief The maximum queue size of the LIN controller.
     */
    uint32_t queueSize;

    /**
     * \brief The baud rate of the LIN controller.
     */
    uint64_t bitsPerSecond;

    /**
     * \brief The LIN controller type.
     */
    DsVeosCoSim_LinControllerType type;

    /**
     * \brief The name of the LIN controller.
     */
    const char* name;

    /**
     * \brief The name of the LIN channel.
     */
    const char* channelName;

    /**
     * \brief The name of the LIN cluster.
     */
    const char* clusterName;
} DsVeosCoSim_LinController;

/**
 * \brief Contains information about a LIN message.
 */
typedef struct DsVeosCoSim_LinMessage {
    /**
     * \brief Contains the virtual simulation time at which the LIN message was received. Only for received messages.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the LIN controller over which the LIN message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief The LIN message ID.
     */
    uint32_t id;

    /**
     * \brief The flags of the LIN message.
     */
    DsVeosCoSim_LinMessageFlags flags;

    /**
     * \brief The length of the LIN message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The LIN message payload.
     */
    const uint8_t* data;
} DsVeosCoSim_LinMessage;

/**
 * \brief Contains information about a LIN message container.
 */
typedef struct DsVeosCoSim_LinMessageContainer {
    /**
     * \brief Contains the virtual simulation time at which the LIN message container was received. Only for
     *        received message containers.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the LIN controller over which the LIN message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief Reserved for future use.
     */
    uint32_t reserved;

    /**
     * \brief The LIN message ID.
     */
    uint32_t id;

    /**
     * \brief The flags of the LIN message.
     */
    DsVeosCoSim_LinMessageFlags flags;

    /**
     * \brief The length of the LIN message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The LIN message payload.
     */
    uint8_t data[DSVEOSCOSIM_LIN_MESSAGE_MAX_LENGTH];
} DsVeosCoSim_LinMessageContainer;

/**
 * \brief Contains information about a FlexRay controller.
 */
typedef struct DsVeosCoSim_FrController {
    /**
     * \brief The unique identifier of the FlexRay controller.
     */
    DsVeosCoSim_BusControllerId id;

    /**
     * \brief The maximum queue size of the FlexRay controller.
     */
    uint32_t queueSize;

    /**
     * \brief The baud rate of the FlexRay controller.
     */
    uint64_t bitsPerSecond;

    /**
     * \brief The name of the FlexRay controller.
     */
    const char* name;

    /**
     * \brief The name of the FlexRay channel.
     */
    const char* channelName;

    /**
     * \brief The name of the FlexRay cluster.
     */
    const char* clusterName;
} DsVeosCoSim_FrController;

/**
 * \brief Contains information about a FlexRay message.
 */
typedef struct DsVeosCoSim_FrMessage {
    /**
     * \brief Contains the virtual simulation time at which the FlexRay message was received.
     *        Only for received messages.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the FlexRay controller over which the FlexRay message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief The FlexRay message ID.
     */
    uint32_t id;

    /**
     * \brief The flags of the FlexRay message.
     */
    DsVeosCoSim_FrMessageFlags flags;

    /**
     * \brief The length of the FlexRay message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The FlexRay message payload.
     */
    const uint8_t* data;
} DsVeosCoSim_FrMessage;

/**
 * \brief Contains information about a FlexRay message container.
 */
typedef struct DsVeosCoSim_FrMessageContainer {
    /**
     * \brief Contains the virtual simulation time at which the FlexRay message container was received. Only for
     *        received message containers.
     */
    DsVeosCoSim_SimulationTime timestamp;

    /**
     * \brief The ID of the FlexRay controller over which the FlexRay message was sent.
     */
    DsVeosCoSim_BusControllerId controllerId;

    /**
     * \brief Reserved for future use.
     */
    uint32_t reserved;

    /**
     * \brief The FlexRay message ID.
     */
    uint32_t id;

    /**
     * \brief The flags of the FlexRay message.
     */
    DsVeosCoSim_FrMessageFlags flags;

    /**
     * \brief The length of the FlexRay message payload in bytes.
     */
    uint32_t length;

    /**
     * \brief The FlexRay message payload.
     */
    uint8_t data[DSVEOSCOSIM_FLEXRAY_MESSAGE_MAX_LENGTH];
} DsVeosCoSim_FrMessageContainer;

/**
 * \brief Represents the log callback function pointer.
 * \param severity      The severity of the message.
 * \param logMessage    The log message.
 */
typedef void (*DsVeosCoSim_LogCallback)(DsVeosCoSim_Severity severity, const char* logMessage);

/**
 * \brief Represents a simulation state changed or step callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_SimulationCallback)(DsVeosCoSim_SimulationTime simulationTime, void* userData);

/**
 * \brief Represents a simulation terminated callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param reason            The termination reason.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_SimulationTerminatedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                         DsVeosCoSim_TerminateReason reason,
                                                         void* userData);

/**
 * \brief Represents an incoming signal changed callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param incomingSignal    The IO signal that changed.
 * \param length            The length of the changed data in element count.
 * \param value             The changed data.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_IncomingSignalChangedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                          const DsVeosCoSim_IoSignal* incomingSignal,
                                                          uint32_t length,
                                                          const void* value,
                                                          void* userData);

/**
 * \brief Represents a CAN message received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param canController     The CAN controller transmitting the message.
 * \param message           The received message.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_CanMessageReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                       const DsVeosCoSim_CanController* canController,
                                                       const DsVeosCoSim_CanMessage* message,
                                                       void* userData);

/**
 * \brief Represents a CAN message container received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param canController     The CAN controller transmitting the message.
 * \param messageContainer  The received message container.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_CanMessageContainerReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                                const DsVeosCoSim_CanController* canController,
                                                                const DsVeosCoSim_CanMessageContainer* messageContainer,
                                                                void* userData);

/**
 * \brief Represents an Ethernet message received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param ethController     The Ethernet controller transmitting the message.
 * \param message           The received message.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_EthMessageReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                       const DsVeosCoSim_EthController* ethController,
                                                       const DsVeosCoSim_EthMessage* message,
                                                       void* userData);

/**
 * \brief Represents an Ethernet message container received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param ethController     The Ethernet controller transmitting the message.
 * \param messageContainer  The received message container.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_EthMessageContainerReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                                const DsVeosCoSim_EthController* ethController,
                                                                const DsVeosCoSim_EthMessageContainer* messageContainer,
                                                                void* userData);

/**
 * \brief Represents a LIN message received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param linController     The LIN controller transmitting the message.
 * \param message           The received message.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_LinMessageReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                       const DsVeosCoSim_LinController* linController,
                                                       const DsVeosCoSim_LinMessage* message,
                                                       void* userData);

/**
 * \brief Represents a LIN message container received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param linController     The LIN controller transmitting the message.
 * \param messageContainer  The received message container.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_LinMessageContainerReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                                const DsVeosCoSim_LinController* linController,
                                                                const DsVeosCoSim_LinMessageContainer* messageContainer,
                                                                void* userData);

/**
 * \brief Represents a FlexRay message received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param frController      The FlexRay controller transmitting the message.
 * \param message           The received message.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_FrMessageReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                      const DsVeosCoSim_FrController* frController,
                                                      const DsVeosCoSim_FrMessage* message,
                                                      void* userData);

/**
 * \brief Represents a FlexRay message container received callback function pointer.
 * \param simulationTime    The current simulation time.
 * \param frController      The FlexRay controller transmitting the message.
 * \param messageContainer  The received message container.
 * \param userData          The user data passed via DsVeosCoSim_Callbacks.
 */
typedef void (*DsVeosCoSim_FrMessageContainerReceivedCallback)(DsVeosCoSim_SimulationTime simulationTime,
                                                               const DsVeosCoSim_FrController* frController,
                                                               const DsVeosCoSim_FrMessageContainer* messageContainer,
                                                               void* userData);

/**
 * \brief Contains the callbacks that can be called during the co-simulation.
 */
typedef struct DsVeosCoSim_Callbacks {
    /**
     * \brief Called when the simulation is started in VEOS.
     */
    DsVeosCoSim_SimulationCallback simulationStartedCallback;

    /**
     * \brief Called when the simulation is stopped in VEOS.
     */
    DsVeosCoSim_SimulationCallback simulationStoppedCallback;

    /**
     * \brief Called when the simulation is terminated in VEOS.
     */
    DsVeosCoSim_SimulationTerminatedCallback simulationTerminatedCallback;

    /**
     * \brief Called when the simulation is paused in VEOS.
     */
    DsVeosCoSim_SimulationCallback simulationPausedCallback;

    /**
     * \brief Called when the simulation is continued in VEOS.
     */
    DsVeosCoSim_SimulationCallback simulationContinuedCallback;

    /**
     * \brief Called at the beginning of a simulation step.
     */
    DsVeosCoSim_SimulationCallback simulationBeginStepCallback;

    /**
     * \brief Called at the end of a simulation step.
     */
    DsVeosCoSim_SimulationCallback simulationEndStepCallback;

    /**
     * \brief Called when an incoming signal value has changed.
     */
    DsVeosCoSim_IncomingSignalChangedCallback incomingSignalChangedCallback;

    /**
     * \brief Called when a CAN message is received from VEOS.
     */
    DsVeosCoSim_CanMessageReceivedCallback canMessageReceivedCallback;

    /**
     * \brief Called when an Ethernet message is received from VEOS.
     */
    DsVeosCoSim_EthMessageReceivedCallback ethMessageReceivedCallback;

    /**
     * \brief Called when a LIN message is received from VEOS.
     */
    DsVeosCoSim_LinMessageReceivedCallback linMessageReceivedCallback;

    /**
     * \brief Arbitrary user data to be passed to every callback.
     */
    void* userData;

    /**
     * \brief Called when a CAN message container is received from VEOS.
     */
    DsVeosCoSim_CanMessageContainerReceivedCallback canMessageContainerReceivedCallback;

    /**
     * \brief Called when an Ethernet message container is received from VEOS.
     */
    DsVeosCoSim_EthMessageContainerReceivedCallback ethMessageContainerReceivedCallback;

    /**
     * \brief Called when a LIN message container is received from VEOS.
     */
    DsVeosCoSim_LinMessageContainerReceivedCallback linMessageContainerReceivedCallback;

    /**
     * \brief Called when a FlexRay message container is received from VEOS.
     */
    DsVeosCoSim_FrMessageContainerReceivedCallback frMessageContainerReceivedCallback;

    /**
     * \brief Called when a FlexRay message is received from VEOS.
     */
    DsVeosCoSim_FrMessageReceivedCallback frMessageReceivedCallback;
} DsVeosCoSim_Callbacks;

/**
 * \brief Contains the data that is required for establishing a connection to VEOS.
 */
typedef struct DsVeosCoSim_ConnectConfig {
    /**
     * \brief The IP address or host name of the VEOS CoSim server.
     */
    const char* remoteIpAddress;

    /**
     * \brief The name of the VEOS CoSim server.
     */
    const char* serverName;

    /**
     * \brief The name of the VEOS CoSim Client.
     */
    const char* clientName;

    /**
     * \brief The TCP port of the VEOS CoSim server.
     */
    uint16_t remotePort;

    /**
     * \brief The port of the VEOS CoSim client. Only change this value if tunneled communication is required.
     */
    uint16_t localPort;
} DsVeosCoSim_ConnectConfig;

/**
 * \brief Set the log callback.
 * \param logCallback   The log callback to which all the log messages will be sent.
 */
DSVEOSCOSIM_DECL void DsVeosCoSim_SetLogCallback(DsVeosCoSim_LogCallback logCallback);

/**
 * \brief Creates a handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Handle DsVeosCoSim_Create(void);

/**
 * \brief Destroys the given handle.
 * \param handle    The handle to destroy.
 */
DSVEOSCOSIM_DECL void DsVeosCoSim_Destroy(DsVeosCoSim_Handle handle);

/**
 * \brief Connects the given handle to a dSPACE VEOS CoSim server.
 * \param handle        The handle.
 * \param connectConfig The data used for connecting.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_Connect(DsVeosCoSim_Handle handle,
                                                        DsVeosCoSim_ConnectConfig connectConfig);

/**
 * \brief Disconnects the given handle from a dSPACE VEOS CoSim server.
 * \param handle    The handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_Disconnect(DsVeosCoSim_Handle handle);

/**
 * \brief Gets a value indicating whether the given handle is connected to a dSPACE VEOS CoSim server.
 * \param handle            The handle.
 * \param connectionState   The connection state as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetConnectionState(DsVeosCoSim_Handle handle,
                                                                   DsVeosCoSim_ConnectionState* connectionState);

/**
 * \brief Runs a callback based co-simulation for the given handle.
 *        This function will only return if DsVeosCoSim_Disconnect is called in one of the callbacks
 *        or the dSPACE VEOS CoSim server is unloaded.
 * \param handle    The handle.
 * \param callbacks The callbacks to register.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_RunCallbackBasedCoSimulation(DsVeosCoSim_Handle handle,
                                                                             DsVeosCoSim_Callbacks callbacks);

/**
 * \brief Starts a polling based co-simulation for the given handle.
 * \param handle    The handle.
 * \param callbacks The callbacks to register.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_StartPollingBasedCoSimulation(DsVeosCoSim_Handle handle,
                                                                              DsVeosCoSim_Callbacks callbacks);

/**
 * \brief Polls a command for the co-simulation for the given handle.
 *        A successful termination is reported as DsVeosCoSim_Command_TerminateFinished;
 *        a termination due to an error is reported as DsVeosCoSim_Command_Terminate.
 * \param handle            The handle.
 * \param simulationTime    The simulation time as an out value.
 * \param command           The command as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_PollCommand(DsVeosCoSim_Handle handle,
                                                            DsVeosCoSim_SimulationTime* simulationTime,
                                                            DsVeosCoSim_Command* command);

/**
 * \brief Polls a command for the co-simulation for the given handle, returning after the given timeout if no command
 *        has arrived.
 *        Termination commands are reported as in DsVeosCoSim_PollCommand.
 * \param handle                The handle.
 * \param simulationTime        The simulation time as an out value.
 * \param command               The command as an out value.
 * \param timeoutInMilliseconds The maximum time to wait in milliseconds. Use 0 for non-blocking.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_PollCommand2(DsVeosCoSim_Handle handle,
                                                             DsVeosCoSim_SimulationTime* simulationTime,
                                                             DsVeosCoSim_Command* command,
                                                             uint32_t timeoutInMilliseconds);

/**
 * \brief Finishes the last polled command.
 * \param handle    The handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_FinishCommand(DsVeosCoSim_Handle handle);

/**
 * \brief Supplies the next simulation time in the next step response only.
 *        To override the server's schedule on later steps, call this function again.
 * \param handle            The handle.
 * \param simulationTime    The next simulation time.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_SetNextSimulationTime(DsVeosCoSim_Handle handle,
                                                                      DsVeosCoSim_SimulationTime simulationTime);

/**
 * \brief Gets the step size of the dSPACE VEOS CoSim server.
 * \param handle                The handle.
 * \param stepSize              The step size.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetStepSize(DsVeosCoSim_Handle handle,
                                                            DsVeosCoSim_SimulationTime* stepSize);

/**
 * \brief Gets all available incoming signals.
 * \param handle                The handle.
 * \param incomingSignalsCount  The incoming signals count.
 * \param incomingSignals       The incoming signals.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetIncomingSignals(DsVeosCoSim_Handle handle,
                                                                   uint32_t* incomingSignalsCount,
                                                                   const DsVeosCoSim_IoSignal** incomingSignals);

/**
 * \brief Reads a value from the incoming signal of the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param incomingSignalId  The incoming signal id.
 * \param length            The read length.
 * \param value             The read value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ReadIncomingSignal(DsVeosCoSim_Handle handle,
                                                                   DsVeosCoSim_IoSignalId incomingSignalId,
                                                                   uint32_t* length,
                                                                   void* value);

/**
 * \brief Gets all available outgoing signals.
 * \param handle                The handle.
 * \param outgoingSignalsCount  The outgoing signals count.
 * \param outgoingSignals       The outgoing signals.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetOutgoingSignals(DsVeosCoSim_Handle handle,
                                                                   uint32_t* outgoingSignalsCount,
                                                                   const DsVeosCoSim_IoSignal** outgoingSignals);

/**
 * \brief Writes the given value to the outgoing signal of the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param outgoingSignalId  The ID of the outgoing signal.
 * \param length            The length of the value to write.
 * \param value             The value to write.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_WriteOutgoingSignal(DsVeosCoSim_Handle handle,
                                                                    DsVeosCoSim_IoSignalId outgoingSignalId,
                                                                    uint32_t length,
                                                                    const void* value);

/**
 * \brief Gets all available CAN controllers.
 * \param handle                The handle.
 * \param canControllersCount   The CAN controllers count.
 * \param canControllers        The CAN controllers.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetCanControllers(DsVeosCoSim_Handle handle,
                                                                  uint32_t* canControllersCount,
                                                                  const DsVeosCoSim_CanController** canControllers);

/**
 * \brief Receives a CAN message from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The received CAN message.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ReceiveCanMessage(DsVeosCoSim_Handle handle,
                                                                  DsVeosCoSim_CanMessage* message);

/**
 * \brief Receives a CAN message container from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The received CAN message container.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_ReceiveCanMessageContainer(DsVeosCoSim_Handle handle, DsVeosCoSim_CanMessageContainer* messageContainer);

/**
 * \brief Transmits the given message to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The message to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_TransmitCanMessage(DsVeosCoSim_Handle handle,
                                                                   const DsVeosCoSim_CanMessage* message);

/**
 * \brief Transmits the given message container to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The message container to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_TransmitCanMessageContainer(DsVeosCoSim_Handle handle,
                                        const DsVeosCoSim_CanMessageContainer* messageContainer);

/**
 * \brief Gets all available Ethernet controllers.
 * \param handle                The handle.
 * \param ethControllersCount   The Ethernet controllers count.
 * \param ethControllers        The Ethernet controllers.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetEthControllers(DsVeosCoSim_Handle handle,
                                                                  uint32_t* ethControllersCount,
                                                                  const DsVeosCoSim_EthController** ethControllers);

/**
 * \brief Receives an Ethernet message from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The received Ethernet message.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ReceiveEthMessage(DsVeosCoSim_Handle handle,
                                                                  DsVeosCoSim_EthMessage* message);

/**
 * \brief Receives an Ethernet message container from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The received Ethernet message container.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_ReceiveEthMessageContainer(DsVeosCoSim_Handle handle, DsVeosCoSim_EthMessageContainer* messageContainer);

/**
 * \brief Transmits the given Ethernet message to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The message to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_TransmitEthMessage(DsVeosCoSim_Handle handle,
                                                                   const DsVeosCoSim_EthMessage* message);

/**
 * \brief Transmits the given Ethernet message container to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The message container to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_TransmitEthMessageContainer(DsVeosCoSim_Handle handle,
                                        const DsVeosCoSim_EthMessageContainer* messageContainer);

/**
 * \brief Gets all available LIN controllers.
 * \param handle                The handle.
 * \param linControllersCount   The LIN controllers count.
 * \param linControllers        The LIN controllers.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetLinControllers(DsVeosCoSim_Handle handle,
                                                                  uint32_t* linControllersCount,
                                                                  const DsVeosCoSim_LinController** linControllers);

/**
 * \brief Receives a LIN message from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The received LIN message.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ReceiveLinMessage(DsVeosCoSim_Handle handle,
                                                                  DsVeosCoSim_LinMessage* message);

/**
 * \brief Receives a LIN message container from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The received LIN message container.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_ReceiveLinMessageContainer(DsVeosCoSim_Handle handle, DsVeosCoSim_LinMessageContainer* messageContainer);

/**
 * \brief Transmits the given LIN message to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The message to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_TransmitLinMessage(DsVeosCoSim_Handle handle,
                                                                   const DsVeosCoSim_LinMessage* message);

/**
 * \brief Transmits the given LIN message container to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The message container to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_TransmitLinMessageContainer(DsVeosCoSim_Handle handle,
                                        const DsVeosCoSim_LinMessageContainer* messageContainer);

/**
 * \brief Gets all available FlexRay controllers.
 * \param handle                The handle.
 * \param frControllersCount    The FlexRay controllers count.
 * \param frControllers         The FlexRay controllers.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetFrControllers(DsVeosCoSim_Handle handle,
                                                                 uint32_t* frControllersCount,
                                                                 const DsVeosCoSim_FrController** frControllers);

/**
 * \brief Receives a FlexRay message from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The received FlexRay message.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ReceiveFrMessage(DsVeosCoSim_Handle handle,
                                                                 DsVeosCoSim_FrMessage* message);

/**
 * \brief Receives a FlexRay message container from the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The received FlexRay message container.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_ReceiveFrMessageContainer(DsVeosCoSim_Handle handle, DsVeosCoSim_FrMessageContainer* messageContainer);

/**
 * \brief Transmits the given FlexRay message to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle    The handle.
 * \param message   The message to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_TransmitFrMessage(DsVeosCoSim_Handle handle,
                                                                  const DsVeosCoSim_FrMessage* message);

/**
 * \brief Transmits the given FlexRay message container to the dSPACE VEOS CoSim server identified by the given handle.
 * \param handle            The handle.
 * \param messageContainer  The message container to transmit.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_TransmitFrMessageContainer(DsVeosCoSim_Handle handle,
                                       const DsVeosCoSim_FrMessageContainer* messageContainer);

/**
 * \brief Gets the round trip time.
 * \param handle                        The handle.
 * \param roundTripTimeInNanoseconds    The round trip time in nanoseconds as out parameter.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetRoundTripTime(DsVeosCoSim_Handle handle,
                                                                 int64_t* roundTripTimeInNanoseconds);

/**
 * \brief Starts the simulation for the given handle.
 * \param handle    The handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_StartSimulation(DsVeosCoSim_Handle handle);

/**
 * \brief Stops the simulation for the given handle.
 * \param handle    The handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_StopSimulation(DsVeosCoSim_Handle handle);

/**
 * \brief Pauses the simulation for the given handle.
 * \param handle    The handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_PauseSimulation(DsVeosCoSim_Handle handle);

/**
 * \brief Continues the simulation for the given handle.
 * \param handle    The handle.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ContinueSimulation(DsVeosCoSim_Handle handle);

/**
 * \brief Terminates the simulation for the given handle.
 * \param handle            The handle.
 * \param terminateReason   The reason for the termination.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_TerminateSimulation(DsVeosCoSim_Handle handle,
                                                                    DsVeosCoSim_TerminateReason terminateReason);

/**
 * \brief Gets the current simulation time for the given handle.
 * \param handle            The handle.
 * \param simulationTime    The current simulation time as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetCurrentSimulationTime(DsVeosCoSim_Handle handle,
                                                                         DsVeosCoSim_SimulationTime* simulationTime);

/**
 * \brief Gets the current simulation state for the given handle.
 * \param handle            The handle.
 * \param simulationState   The simulation state as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_GetSimulationState(DsVeosCoSim_Handle handle,
                                                                   DsVeosCoSim_SimulationState* simulationState);

/**
 * \brief Converts the given result to its string representation.
 * \param result    The result to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_ResultToString(DsVeosCoSim_Result result);

/**
 * \brief Converts the given command to its string representation.
 * \param command   The command to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_CommandToString(DsVeosCoSim_Command command);

/**
 * \brief Converts the given severity to its string representation.
 * \param severity  The severity to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_SeverityToString(DsVeosCoSim_Severity severity);

/**
 * \brief Converts the given terminate reason to its string representation.
 * \param terminateReason   The terminate reason to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_TerminateReasonToString(DsVeosCoSim_TerminateReason terminateReason);

/**
 * \brief Converts the given connection state to its string representation.
 * \param connectionState   The connection state to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_ConnectionStateToString(DsVeosCoSim_ConnectionState connectionState);

/**
 * \brief Converts the given simulation state to its string representation.
 * \param simulationState   The simulation state to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_SimulationStateToString(DsVeosCoSim_SimulationState simulationState);

/**
 * \brief Converts the given data type to its string representation.
 * \param dataType  The data type to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_DataTypeToString(DsVeosCoSim_DataType dataType);

/**
 * \brief Converts the given size kind to its string representation.
 * \param sizeKind  The size kind to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_SizeKindToString(DsVeosCoSim_SizeKind sizeKind);

/**
 * \brief Converts the given LIN controller type to its string representation.
 * \param linControllerType The LIN controller type to convert.
 */
DSVEOSCOSIM_DECL const char* DsVeosCoSim_LinControllerTypeToString(DsVeosCoSim_LinControllerType linControllerType);

/**
 * \brief Gets the size in bytes of the given data type.
 * \param dataType  The data type for which the size is requested.
 */
DSVEOSCOSIM_DECL size_t DsVeosCoSim_GetDataTypeSize(DsVeosCoSim_DataType dataType);

/**
 * \brief Converts the given CAN message container to a CAN message.
 * \param messageContainer  The CAN message container to convert.
 * \param message           The converted CAN message as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteCanMessageContainerToMessage(const DsVeosCoSim_CanMessageContainer* messageContainer,
                                              DsVeosCoSim_CanMessage* message);

/**
 * \brief Converts the given CAN message to a CAN message container.
 * \param message           The CAN message to convert.
 * \param messageContainer  The converted CAN message container as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteCanMessageToMessageContainer(const DsVeosCoSim_CanMessage* message,
                                              DsVeosCoSim_CanMessageContainer* messageContainer);

/**
 * \brief Converts the given Ethernet message container to an Ethernet message.
 * \param messageContainer  The Ethernet message container to convert.
 * \param message           The converted Ethernet message as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteEthMessageContainerToMessage(const DsVeosCoSim_EthMessageContainer* messageContainer,
                                              DsVeosCoSim_EthMessage* message);

/**
 * \brief Converts the given Ethernet message to an Ethernet message container.
 * \param message           The Ethernet message to convert.
 * \param messageContainer  The converted Ethernet message container as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteEthMessageToMessageContainer(const DsVeosCoSim_EthMessage* message,
                                              DsVeosCoSim_EthMessageContainer* messageContainer);

/**
 * \brief Converts the given LIN message container to a LIN message.
 * \param messageContainer  The LIN message container to convert.
 * \param message           The converted LIN message as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteLinMessageContainerToMessage(const DsVeosCoSim_LinMessageContainer* messageContainer,
                                              DsVeosCoSim_LinMessage* message);

/**
 * \brief Converts the given LIN message to a LIN message container.
 * \param message           The LIN message to convert.
 * \param messageContainer  The converted LIN message container as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteLinMessageToMessageContainer(const DsVeosCoSim_LinMessage* message,
                                              DsVeosCoSim_LinMessageContainer* messageContainer);

/**
 * \brief Converts the given FlexRay message container to a FlexRay message.
 * \param messageContainer  The FlexRay message container to convert.
 * \param message           The converted FlexRay message as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteFrMessageContainerToMessage(const DsVeosCoSim_FrMessageContainer* messageContainer,
                                             DsVeosCoSim_FrMessage* message);

/**
 * \brief Converts the given FlexRay message to a FlexRay message container.
 * \param message           The FlexRay message to convert.
 * \param messageContainer  The converted FlexRay message container as an out value.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_WriteFrMessageToMessageContainer(const DsVeosCoSim_FrMessage* message,
                                             DsVeosCoSim_FrMessageContainer* messageContainer);

/*
 * The following functions convert a value into its human-readable string representation.
 * They follow a two-call (query-size) pattern so they are usable from C and C-based wrappers:
 *   1. Call with buffer == NULL to obtain the required buffer size (including the terminating null) in *bufferSize.
 *   2. Call again with a buffer of at least that size.
 * If buffer is NULL or *bufferSize is too small, *bufferSize is set to the required size and DsVeosCoSim_Result_Full
 * is returned. On success the null-terminated string is written to buffer, *bufferSize is set to the written size
 * (including the terminating null) and DsVeosCoSim_Result_Ok is returned.
 */

/**
 * \brief Converts the given simulation time to its string representation.
 * \param simulationTime    The simulation time to convert.
 * \param buffer            The destination buffer, or NULL to query the required size.
 * \param bufferSize        In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_SimulationTimeToString(DsVeosCoSim_SimulationTime simulationTime,
                                                                       char* buffer,
                                                                       uint32_t* bufferSize);

/**
 * \brief Converts the given I/O signal to its string representation.
 * \param ioSignal      The I/O signal to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_IoSignalToString(const DsVeosCoSim_IoSignal* ioSignal,
                                                                 char* buffer,
                                                                 uint32_t* bufferSize);

/**
 * \brief Converts the given CAN controller to its string representation.
 * \param controller    The CAN controller to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_CanControllerToString(const DsVeosCoSim_CanController* controller,
                                                                      char* buffer,
                                                                      uint32_t* bufferSize);

/**
 * \brief Converts the given Ethernet controller to its string representation.
 * \param controller    The Ethernet controller to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_EthControllerToString(const DsVeosCoSim_EthController* controller,
                                                                      char* buffer,
                                                                      uint32_t* bufferSize);

/**
 * \brief Converts the given LIN controller to its string representation.
 * \param controller    The LIN controller to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_LinControllerToString(const DsVeosCoSim_LinController* controller,
                                                                      char* buffer,
                                                                      uint32_t* bufferSize);

/**
 * \brief Converts the given FlexRay controller to its string representation.
 * \param controller    The FlexRay controller to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_FrControllerToString(const DsVeosCoSim_FrController* controller,
                                                                     char* buffer,
                                                                     uint32_t* bufferSize);

/**
 * \brief Converts the given value to its string representation.
 * \param dataType      The data type of the value.
 * \param length        The length of the value in element count.
 * \param value         The value to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_ValueToString(DsVeosCoSim_DataType dataType,
                                                              uint32_t length,
                                                              const void* value,
                                                              char* buffer,
                                                              uint32_t* bufferSize);

/**
 * \brief Converts the given raw data to its string representation.
 * \param data          The data to convert.
 * \param dataLength    The length of the data in bytes.
 * \param separator     The separator between bytes, or 0 for no separator.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_DataToString(const uint8_t* data, size_t dataLength, char separator, char* buffer, uint32_t* bufferSize);

/**
 * \brief Converts the given I/O signal value to its string representation.
 * \param ioSignal      The I/O signal describing the value.
 * \param length        The length of the value in element count.
 * \param value         The value to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_IoDataToString(const DsVeosCoSim_IoSignal* ioSignal,
                                                               uint32_t length,
                                                               const void* value,
                                                               char* buffer,
                                                               uint32_t* bufferSize);

/**
 * \brief Converts the given CAN message to its string representation.
 * \param message       The CAN message to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_CanMessageToString(const DsVeosCoSim_CanMessage* message,
                                                                   char* buffer,
                                                                   uint32_t* bufferSize);

/**
 * \brief Converts the given Ethernet message to its string representation.
 * \param message       The Ethernet message to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_EthMessageToString(const DsVeosCoSim_EthMessage* message,
                                                                   char* buffer,
                                                                   uint32_t* bufferSize);

/**
 * \brief Converts the given LIN message to its string representation.
 * \param message       The LIN message to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_LinMessageToString(const DsVeosCoSim_LinMessage* message,
                                                                   char* buffer,
                                                                   uint32_t* bufferSize);

/**
 * \brief Converts the given FlexRay message to its string representation.
 * \param message       The FlexRay message to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_FrMessageToString(const DsVeosCoSim_FrMessage* message,
                                                                  char* buffer,
                                                                  uint32_t* bufferSize);

/**
 * \brief Converts the given CAN message container to its string representation.
 * \param messageContainer  The CAN message container to convert.
 * \param buffer            The destination buffer, or NULL to query the required size.
 * \param bufferSize        In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_CanMessageContainerToString(const DsVeosCoSim_CanMessageContainer* messageContainer,
                                        char* buffer,
                                        uint32_t* bufferSize);

/**
 * \brief Converts the given Ethernet message container to its string representation.
 * \param messageContainer  The Ethernet message container to convert.
 * \param buffer            The destination buffer, or NULL to query the required size.
 * \param bufferSize        In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_EthMessageContainerToString(const DsVeosCoSim_EthMessageContainer* messageContainer,
                                        char* buffer,
                                        uint32_t* bufferSize);

/**
 * \brief Converts the given LIN message container to its string representation.
 * \param messageContainer  The LIN message container to convert.
 * \param buffer            The destination buffer, or NULL to query the required size.
 * \param bufferSize        In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_LinMessageContainerToString(const DsVeosCoSim_LinMessageContainer* messageContainer,
                                        char* buffer,
                                        uint32_t* bufferSize);

/**
 * \brief Converts the given FlexRay message container to its string representation.
 * \param messageContainer  The FlexRay message container to convert.
 * \param buffer            The destination buffer, or NULL to query the required size.
 * \param bufferSize        In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result
DsVeosCoSim_FrMessageContainerToString(const DsVeosCoSim_FrMessageContainer* messageContainer,
                                       char* buffer,
                                       uint32_t* bufferSize);

/**
 * \brief Converts the given CAN message flags to their string representation.
 * \param flags         The CAN message flags to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_CanMessageFlagsToString(DsVeosCoSim_CanMessageFlags flags,
                                                                        char* buffer,
                                                                        uint32_t* bufferSize);

/**
 * \brief Converts the given Ethernet message flags to their string representation.
 * \param flags         The Ethernet message flags to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_EthMessageFlagsToString(DsVeosCoSim_EthMessageFlags flags,
                                                                        char* buffer,
                                                                        uint32_t* bufferSize);

/**
 * \brief Converts the given LIN message flags to their string representation.
 * \param flags         The LIN message flags to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_LinMessageFlagsToString(DsVeosCoSim_LinMessageFlags flags,
                                                                        char* buffer,
                                                                        uint32_t* bufferSize);

/**
 * \brief Converts the given FlexRay message flags to their string representation.
 * \param flags         The FlexRay message flags to convert.
 * \param buffer        The destination buffer, or NULL to query the required size.
 * \param bufferSize    In: the size of buffer. Out: the required size including the terminating null.
 */
DSVEOSCOSIM_DECL DsVeosCoSim_Result DsVeosCoSim_FrMessageFlagsToString(DsVeosCoSim_FrMessageFlags flags,
                                                                       char* buffer,
                                                                       uint32_t* bufferSize);

// NOLINTEND
