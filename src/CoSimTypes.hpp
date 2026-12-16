// Copyright dSPACE SE & Co. KG. All rights reserved.

#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace DsVeosCoSim {

// NOLINTBEGIN
#define ENUM_BITMASK_OPS(TEnum)                                                             \
    constexpr TEnum operator&(TEnum lhs, TEnum rhs)                                         \
    {                                                                                       \
        return static_cast<TEnum>(static_cast<uint32_t>(lhs) & static_cast<uint32_t>(rhs)); \
    }                                                                                       \
                                                                                            \
    constexpr TEnum operator|(TEnum lhs, TEnum rhs)                                         \
    {                                                                                       \
        return static_cast<TEnum>(static_cast<uint32_t>(lhs) | static_cast<uint32_t>(rhs)); \
    }                                                                                       \
                                                                                            \
    constexpr bool HasFlag(TEnum flags, TEnum testFlag)                                     \
    {                                                                                       \
        return (flags & testFlag) == testFlag;                                              \
    }                                                                                       \
                                                                                            \
    constexpr TEnum& operator|=(TEnum& lhs, TEnum rhs)                                      \
    {                                                                                       \
        lhs = lhs | rhs;                                                                    \
        return lhs;                                                                         \
    }                                                                                       \
                                                                                            \
    constexpr TEnum operator~(TEnum lhs)                                                    \
    {                                                                                       \
        return static_cast<TEnum>(~static_cast<uint32_t>(lhs));                             \
    }                                                                                       \
                                                                                            \
    constexpr TEnum ClearFlag(const TEnum flags, const TEnum clearFlag) noexcept            \
    {                                                                                       \
        return flags & ~clearFlag;                                                          \
    }
// NOLINTEND

constexpr uint32_t CanMessageMaxLength = 64U;
constexpr uint32_t EthMessageMaxLength = 9018U;
constexpr uint32_t LinMessageMaxLength = 8U;
constexpr uint32_t FrMessageMaxLength = 254U;
constexpr uint32_t EthAddressLength = 6U;

enum class TerminateReason : uint32_t;

struct IoSignal;
struct CanController;
struct CanMessage;
struct CanMessageContainer;
struct EthController;
struct EthMessage;
struct EthMessageContainer;
struct LinController;
struct LinMessage;
struct LinMessageContainer;
struct FrController;
struct FrMessage;
struct FrMessageContainer;

using SimulationTime = std::chrono::nanoseconds;

using SimulationCallback = std::function<void(SimulationTime simulationTime)>;
using SimulationTerminatedCallback =
    std::function<void(SimulationTime simulationTime, TerminateReason terminateReason)>;
using IncomingSignalChangedCallback = std::function<void(SimulationTime simulationTime,
                                                         const IoSignal& signal,
                                                         uint32_t length,
                                                         const void* value)>;
using CanMessageReceivedCallback = std::function<void(SimulationTime simulationTime,
                                                      const CanController& canController,
                                                      const CanMessage& canMessage)>;
using EthMessageReceivedCallback = std::function<void(SimulationTime simulationTime,
                                                      const EthController& ethController,
                                                      const EthMessage& ethMessage)>;
using LinMessageReceivedCallback = std::function<void(SimulationTime simulationTime,
                                                      const LinController& linController,
                                                      const LinMessage& linMessage)>;
using FrMessageReceivedCallback = std::function<void(SimulationTime simulationTime,
                                                     const FrController& linController,
                                                     const FrMessage& frMessage)>;
using CanMessageContainerReceivedCallback =
    std::function<void(SimulationTime simulationTime,
                       const CanController& canController,
                       const CanMessageContainer& canMessageContainer)>;
using EthMessageContainerReceivedCallback =
    std::function<void(SimulationTime simulationTime,
                       const EthController& ethController,
                       const EthMessageContainer& ethMessageContainer)>;
using LinMessageContainerReceivedCallback =
    std::function<void(SimulationTime simulationTime,
                       const LinController& linController,
                       const LinMessageContainer& linMessageContainer)>;
using FrMessageContainerReceivedCallback =
    std::function<void(SimulationTime simulationTime,
                       const FrController& frController,
                       const FrMessageContainer& frMessageContainer)>;

enum class CoSimType : uint32_t {
    Client,
    Server,
};

[[nodiscard]] constexpr std::string_view format_as(CoSimType coSimType) noexcept
{
    switch (coSimType) {
    case CoSimType::Client:
        return "Client";
    case CoSimType::Server:
        return "Server";
    }

    return "<Invalid CoSimType>";
}

enum class ConnectionKind : uint32_t {
    Remote,
    Local,
};

[[nodiscard]] constexpr std::string_view format_as(ConnectionKind connectionKind) noexcept
{
    switch (connectionKind) {
    case ConnectionKind::Remote:
        return "Remote";
    case ConnectionKind::Local:
        return "Local";
    }

    return "<Invalid ConnectionKind>";
}

enum class Command : uint32_t {
    None,
    Step,
    Start,
    Stop,
    Terminate,
    Pause,
    Continue,
    TerminateFinished,
    Ping,
};

[[nodiscard]] constexpr std::string_view format_as(Command command) noexcept
{
    switch (command) {
    case Command::None:
        return "None";
    case Command::Step:
        return "Step";
    case Command::Start:
        return "Start";
    case Command::Stop:
        return "Stop";
    case Command::Terminate:
        return "Terminate";
    case Command::Pause:
        return "Pause";
    case Command::Continue:
        return "Continue";
    case Command::TerminateFinished:
        return "TerminateFinished";
    case Command::Ping:
        return "Ping";
    }

    return "<Invalid Command>";
}

enum class TerminateReason : uint32_t {
    Finished,
    Error,
};

[[nodiscard]] constexpr std::string_view format_as(TerminateReason terminateReason) noexcept
{
    switch (terminateReason) {
    case TerminateReason::Finished:
        return "Finished";
    case TerminateReason::Error:
        return "Error";
    }

    return "<Invalid TerminateReason>";
}

enum class ConnectionState : uint32_t {
    Disconnected,
    Connected,
};

[[nodiscard]] constexpr std::string_view format_as(ConnectionState connectionState) noexcept
{
    switch (connectionState) {
    case ConnectionState::Disconnected:
        return "Disconnected";
    case ConnectionState::Connected:
        return "Connected";
    }

    return "<Invalid ConnectionState>";
}

enum class SimulationState : uint32_t {
    Unloaded,
    Stopped,
    Running,
    Paused,
    Terminated,
};

[[nodiscard]] constexpr std::string_view format_as(SimulationState simulationState) noexcept
{
    switch (simulationState) {
    case SimulationState::Unloaded:
        return "Unloaded";
    case SimulationState::Stopped:
        return "Stopped";
    case SimulationState::Running:
        return "Running";
    case SimulationState::Paused:
        return "Paused";
    case SimulationState::Terminated:
        return "Terminated";
    }

    return "<Unknown SimulationState>";
}

enum class Mode : uint32_t {
};

[[nodiscard]] constexpr std::string_view format_as([[maybe_unused]] Mode mode) noexcept
{
    return "<Unused>";
}

enum class IoSignalId : uint32_t {
};

enum class DataType : uint32_t {
    Bool = 1,
    Int8,
    Int16,
    Int32,
    Int64,
    UInt8,
    UInt16,
    UInt32,
    UInt64,
    Float32,
    Float64,
};

[[nodiscard]] constexpr std::string_view format_as(DataType dataType) noexcept
{
    switch (dataType) {
    case DataType::Bool:
        return "Bool";
    case DataType::Int8:
        return "Int8";
    case DataType::Int16:
        return "Int16";
    case DataType::Int32:
        return "Int32";
    case DataType::Int64:
        return "Int64";
    case DataType::UInt8:
        return "UInt8";
    case DataType::UInt16:
        return "UInt16";
    case DataType::UInt32:
        return "UInt32";
    case DataType::UInt64:
        return "UInt64";
    case DataType::Float32:
        return "Float32";
    case DataType::Float64:
        return "Float64";
    }

    return "<Invalid DataType>";
}

enum class SizeKind : uint32_t {
    Fixed = 1,
    Variable,
};

[[nodiscard]] constexpr std::string_view format_as(SizeKind sizeKind) noexcept
{
    switch (sizeKind) {
    case SizeKind::Fixed:
        return "Fixed";
    case SizeKind::Variable:
        return "Variable";
    }

    return "<Invalid SizeKind>";
}

enum class BusControllerId : uint32_t {
};

enum class BusMessageId : uint32_t {
};

enum class LinControllerType : uint32_t {
    Responder = 1,
    Commander,
};

[[nodiscard]] constexpr std::string_view format_as(LinControllerType linControllerType) noexcept
{
    switch (linControllerType) {
    case LinControllerType::Responder:
        return "Responder";
    case LinControllerType::Commander:
        return "Commander";
    }

    return "<Invalid LinControllerType>";
}

enum class CanMessageFlags : uint32_t {
    Loopback = 1,
    Error = 2,
    Drop = 4,
    ExtendedId = 8,
    BitRateSwitch = 16,
    FlexibleDataRateFormat = 32,
    WakeEvent = 64,
};

ENUM_BITMASK_OPS(CanMessageFlags);

enum class EthMessageFlags : uint32_t {
    Loopback = 1,
    Error = 2,
    Drop = 4,
    WakeEvent = 8,
};

ENUM_BITMASK_OPS(EthMessageFlags);

enum class LinMessageFlags : uint32_t {
    Loopback = 1,
    Error = 2,
    Drop = 4,
    Header = 8,
    Response = 16,
    WakeEvent = 32,
    SleepEvent = 64,
    EnhancedChecksum = 128,
    TransferOnce = 256,
    ParityFailure = 512,
    Collision = 1024,
    NoResponse = 2048,
};

ENUM_BITMASK_OPS(LinMessageFlags);

enum class FrMessageFlags : uint32_t {
    Loopback = 1,
    Error = 2,
    Drop = 4,
    Startup = 8,
    SyncFrame = 16,
    NullFrame = 32,
    PayloadPreamble = 64,
    TransferOnce = 128,
    ChannelA = 256,
    ChannelB = 512,
};

ENUM_BITMASK_OPS(FrMessageFlags);

enum class FrameKind : uint32_t {
    Ok = 1,
    Error,

    Connect,
    ConnectOk,

    Ping,
    PingOk,

    Start,
    Stop,
    Terminate,
    Pause,
    Continue,

    Step,
    StepOk,

    GetPort,
    GetPortOk,
    SetPort,
    UnsetPort,
};

[[nodiscard]] constexpr std::string_view format_as(FrameKind frameKind) noexcept
{
    switch (frameKind) {
    case FrameKind::Ping:
        return "Ping";
    case FrameKind::PingOk:
        return "PingOk";
    case FrameKind::Ok:
        return "Ok";
    case FrameKind::Error:
        return "Error";
    case FrameKind::Start:
        return "Start";
    case FrameKind::Stop:
        return "Stop";
    case FrameKind::Terminate:
        return "Terminate";
    case FrameKind::Pause:
        return "Pause";
    case FrameKind::Continue:
        return "Continue";
    case FrameKind::Step:
        return "Step";
    case FrameKind::StepOk:
        return "StepOk";
    case FrameKind::Connect:
        return "Connect";
    case FrameKind::ConnectOk:
        return "ConnectOk";
    case FrameKind::GetPort:
        return "GetPort";
    case FrameKind::GetPortOk:
        return "GetPortOk";
    case FrameKind::SetPort:
        return "SetPort";
    case FrameKind::UnsetPort:
        return "UnsetPort";
    }

    return "<Invalid FrameKind>";
}

struct Callbacks {
    SimulationCallback simulationStartedCallback;
    SimulationCallback simulationStoppedCallback;
    SimulationTerminatedCallback simulationTerminatedCallback;
    SimulationCallback simulationPausedCallback;
    SimulationCallback simulationContinuedCallback;
    SimulationCallback simulationBeginStepCallback;
    SimulationCallback simulationEndStepCallback;
    IncomingSignalChangedCallback incomingSignalChangedCallback;
    CanMessageReceivedCallback canMessageReceivedCallback;
    LinMessageReceivedCallback linMessageReceivedCallback;
    EthMessageReceivedCallback ethMessageReceivedCallback;
    FrMessageReceivedCallback frMessageReceivedCallback;
    CanMessageContainerReceivedCallback canMessageContainerReceivedCallback;
    LinMessageContainerReceivedCallback linMessageContainerReceivedCallback;
    EthMessageContainerReceivedCallback ethMessageContainerReceivedCallback;
    FrMessageContainerReceivedCallback frMessageContainerReceivedCallback;
};

struct ConnectConfig {
    std::string remoteIpAddress;
    std::string serverName;
    std::string clientName;
    uint16_t remotePort{};
    uint16_t localPort{};
};

struct IoSignal {
    IoSignalId id{};
    uint32_t length{};
    DataType dataType{};
    SizeKind sizeKind{};
    const char* name{};
};

struct IoSignalContainer {
    IoSignalId id{};
    uint32_t length{};
    DataType dataType{};
    SizeKind sizeKind{};
    std::string name;

    [[nodiscard]] IoSignal Convert() const;
};

struct CanController {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    uint64_t flexibleDataRateBitsPerSecond{};
    const char* name{};
    const char* channelName{};
    const char* clusterName{};
};

struct CanControllerContainer {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    uint64_t flexibleDataRateBitsPerSecond{};
    std::string name;
    std::string channelName;
    std::string clusterName;

    [[nodiscard]] CanController Convert() const;
};

struct CanMessage {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    BusMessageId id{};
    CanMessageFlags flags{};
    uint32_t length{};
    const uint8_t* data{};

    void WriteTo(CanMessageContainer& canMessageContainer) const;
};

struct CanMessageContainer {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    uint32_t reserved{};
    BusMessageId id{};
    CanMessageFlags flags{};
    uint32_t length{};
    std::array<uint8_t, CanMessageMaxLength> data{};

    void WriteTo(CanMessage& canMessage) const;
};

struct EthController {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    std::array<uint8_t, EthAddressLength> macAddress{};
    const char* name{};
    const char* channelName{};
    const char* clusterName{};
};

struct EthControllerContainer {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    std::array<uint8_t, EthAddressLength> macAddress{};
    std::string name;
    std::string channelName;
    std::string clusterName;

    [[nodiscard]] EthController Convert() const;
};

struct EthMessage {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    uint32_t reserved{};
    EthMessageFlags flags{};
    uint32_t length{};
    const uint8_t* data{};

    void WriteTo(EthMessageContainer& ethMessageContainer) const;
};

struct EthMessageContainer {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    uint32_t reserved{};
    EthMessageFlags flags{};
    uint32_t length{};
    std::array<uint8_t, EthMessageMaxLength> data{};

    void WriteTo(EthMessage& ethMessage) const;
};

struct LinController {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    LinControllerType type{};
    const char* name{};
    const char* channelName{};
    const char* clusterName{};
};

struct LinControllerContainer {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    LinControllerType type{};
    std::string name;
    std::string channelName;
    std::string clusterName;

    [[nodiscard]] LinController Convert() const;
};

struct LinMessage {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    BusMessageId id{};
    LinMessageFlags flags{};
    uint32_t length{};
    const uint8_t* data{};

    void WriteTo(LinMessageContainer& linMessageContainer) const;
};

struct LinMessageContainer {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    uint32_t reserved{};
    BusMessageId id{};
    LinMessageFlags flags{};
    uint32_t length{};
    std::array<uint8_t, LinMessageMaxLength> data{};

    void WriteTo(LinMessage& linMessage) const;
};

struct FrController {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    const char* name{};
    const char* channelName{};
    const char* clusterName{};
};

struct FrControllerContainer {
    BusControllerId id{};
    uint32_t queueSize{};
    uint64_t bitsPerSecond{};
    std::string name;
    std::string channelName;
    std::string clusterName;

    [[nodiscard]] FrController Convert() const;
};

struct FrMessage {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    BusMessageId id{};
    FrMessageFlags flags{};
    uint32_t length{};
    const uint8_t* data{};

    void WriteTo(FrMessageContainer& frMessageContainer) const;
};

struct FrMessageContainer {
    SimulationTime timestamp{};
    BusControllerId controllerId{};
    uint32_t reserved{};
    BusMessageId id{};
    FrMessageFlags flags{};
    uint32_t length{};
    std::array<uint8_t, FrMessageMaxLength> data{};

    void WriteTo(FrMessage& frMessage) const;
};

[[nodiscard]] std::string SimulationTimeToString(SimulationTime simulationTime);

[[nodiscard]] std::string format_as(const IoSignal& ioSignal);
[[nodiscard]] std::string format_as(const IoSignalContainer& ioSignal);
[[nodiscard]] std::string format_as(const CanController& canController);
[[nodiscard]] std::string format_as(const CanControllerContainer& canController);
[[nodiscard]] std::string format_as(const CanMessage& canMessage);
[[nodiscard]] std::string format_as(const CanMessageContainer& canMessage);
[[nodiscard]] std::string format_as(const EthController& ethController);
[[nodiscard]] std::string format_as(const EthControllerContainer& ethController);
[[nodiscard]] std::string format_as(const EthMessage& ethMessage);
[[nodiscard]] std::string format_as(const EthMessageContainer& ethMessage);
[[nodiscard]] std::string format_as(const LinController& linController);
[[nodiscard]] std::string format_as(const LinControllerContainer& linController);
[[nodiscard]] std::string format_as(const LinMessage& linMessage);
[[nodiscard]] std::string format_as(const LinMessageContainer& linMessage);
[[nodiscard]] std::string format_as(const FrController& frController);
[[nodiscard]] std::string format_as(const FrControllerContainer& frController);
[[nodiscard]] std::string format_as(const FrMessage& frMessage);
[[nodiscard]] std::string format_as(const FrMessageContainer& frMessage);
[[nodiscard]] std::string format_as(IoSignalId ioSignalId);
[[nodiscard]] std::string format_as(BusControllerId busControllerId);
[[nodiscard]] std::string format_as(BusMessageId busMessageId);
[[nodiscard]] std::string format_as(CanMessageFlags canMessageFlags);
[[nodiscard]] std::string format_as(EthMessageFlags ethMessageFlags);
[[nodiscard]] std::string format_as(LinMessageFlags linMessageFlags);
[[nodiscard]] std::string format_as(FrMessageFlags frMessageFlags);

[[nodiscard]] std::string format_as(const std::vector<IoSignalContainer>& ioSignalContainers);
[[nodiscard]] std::string format_as(
    const std::vector<CanControllerContainer>& canControllerContainers);
[[nodiscard]] std::string format_as(
    const std::vector<EthControllerContainer>& ethControllerContainers);
[[nodiscard]] std::string format_as(
    const std::vector<LinControllerContainer>& linControllerContainers);
[[nodiscard]] std::string format_as(
    const std::vector<FrControllerContainer>& frControllerContainers);

[[nodiscard]] bool operator==(const IoSignal& first, const IoSignal& second) noexcept;
[[nodiscard]] bool operator==(const IoSignalContainer& first,
                              const IoSignalContainer& second) noexcept;
[[nodiscard]] bool operator==(const CanController& first, const CanController& second) noexcept;
[[nodiscard]] bool operator==(const CanControllerContainer& first,
                              const CanControllerContainer& second) noexcept;
[[nodiscard]] bool operator==(const CanMessage& first, const CanMessage& second) noexcept;
[[nodiscard]] bool operator==(const CanMessageContainer& first,
                              const CanMessageContainer& second) noexcept;
[[nodiscard]] bool operator==(const EthController& first, const EthController& second) noexcept;
[[nodiscard]] bool operator==(const EthControllerContainer& first,
                              const EthControllerContainer& second) noexcept;
[[nodiscard]] bool operator==(const EthMessage& first, const EthMessage& second) noexcept;
[[nodiscard]] bool operator==(const EthMessageContainer& first,
                              const EthMessageContainer& second) noexcept;
[[nodiscard]] bool operator==(const LinController& first, const LinController& second) noexcept;
[[nodiscard]] bool operator==(const LinControllerContainer& first,
                              const LinControllerContainer& second) noexcept;
[[nodiscard]] bool operator==(const LinMessage& first, const LinMessage& second) noexcept;
[[nodiscard]] bool operator==(const LinMessageContainer& first,
                              const LinMessageContainer& second) noexcept;
[[nodiscard]] bool operator==(const FrController& first, const FrController& second) noexcept;
[[nodiscard]] bool operator==(const FrControllerContainer& first,
                              const FrControllerContainer& second) noexcept;
[[nodiscard]] bool operator==(const FrMessage& first, const FrMessage& second) noexcept;
[[nodiscard]] bool operator==(const FrMessageContainer& first,
                              const FrMessageContainer& second) noexcept;

[[nodiscard]] std::vector<IoSignal> Convert(
    const std::vector<IoSignalContainer>& ioSignalContainers);
[[nodiscard]] std::vector<CanController> Convert(
    const std::vector<CanControllerContainer>& canControllerContainers);
[[nodiscard]] std::vector<EthController> Convert(
    const std::vector<EthControllerContainer>& ethControllerContainers);
[[nodiscard]] std::vector<LinController> Convert(
    const std::vector<LinControllerContainer>& linControllerContainers);
[[nodiscard]] std::vector<FrController> Convert(
    const std::vector<FrControllerContainer>& frControllerContainers);
[[nodiscard]] size_t GetDataTypeSize(DataType dataType);

[[nodiscard]] std::string ValueToString(DataType dataType, uint32_t length, const void* value);
[[nodiscard]] std::string IoDataToString(const IoSignal& ioSignal,
                                         uint32_t length,
                                         const void* value);
[[nodiscard]] std::string DataToString(const uint8_t* data, size_t dataLength, char separator);

}  // namespace DsVeosCoSim
