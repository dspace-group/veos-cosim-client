// Copyright dSPACE SE & Co. KG. All rights reserved.

#include "CoSimTypes.hpp"

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <array>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace DsVeosCoSim {

namespace {

[[nodiscard]] bool Equals(const void* expected, const void* actual, size_t size) noexcept
{
    return std::memcmp(expected, actual, size) == 0;
}

template <typename T, size_t TSize>
[[nodiscard]] bool Equals(const std::array<T, TSize>& expected,
                          const std::array<T, TSize>& actual) noexcept
{
    return expected == actual;
}

template <typename TContainer>
[[nodiscard]] auto ConvertContainers(const std::vector<TContainer>& containers)
    -> std::vector<decltype(std::declval<const TContainer&>().Convert())>
{
    using TOut = decltype(std::declval<const TContainer&>().Convert());
    std::vector<TOut> result;
    result.reserve(containers.size());
    for (const auto& container : containers) {
        result.push_back(container.Convert());
    }

    return result;
}

void DataTypeValueToString(std::string& string,
                           DataType dataType,
                           uint32_t index,
                           const void* value)
{
    switch (dataType) {
    case DataType::Bool:
        string.append(fmt::to_string(static_cast<const uint8_t*>(value)[index]));
        return;
    case DataType::Int8:
        string.append(fmt::to_string(static_cast<const int8_t*>(value)[index]));
        return;
    case DataType::Int16:
        string.append(fmt::to_string(static_cast<const int16_t*>(value)[index]));
        return;
    case DataType::Int32:
        string.append(fmt::to_string(static_cast<const int32_t*>(value)[index]));
        return;
    case DataType::Int64:
        string.append(fmt::to_string(static_cast<const int64_t*>(value)[index]));
        return;
    case DataType::UInt8:
        string.append(fmt::to_string(static_cast<const uint8_t*>(value)[index]));
        return;
    case DataType::UInt16:
        string.append(fmt::to_string(static_cast<const uint16_t*>(value)[index]));
        return;
    case DataType::UInt32:
        string.append(fmt::to_string(static_cast<const uint32_t*>(value)[index]));
        return;
    case DataType::UInt64:
        string.append(fmt::to_string(static_cast<const uint64_t*>(value)[index]));
        return;
    case DataType::Float32:
        string.append(fmt::to_string(static_cast<const float*>(value)[index]));
        return;
    case DataType::Float64:
        string.append(fmt::to_string(static_cast<const double*>(value)[index]));
        return;
    }

    string.append("<Invalid DataType>");
}

[[nodiscard]] std::string IoSignalToString(IoSignalId signalId,
                                           uint32_t length,
                                           DataType dataType,
                                           SizeKind sizeKind,
                                           std::string_view name)
{
    return fmt::format(
        R"(IO Signal {{ Id: {}, Length: {}, DataType: {}, SizeKind: {}, Name: "{}" }})",
        signalId,
        length,
        dataType,
        sizeKind,
        name);
}

[[nodiscard]] std::string CanControllerToString(BusControllerId controllerId,
                                                uint32_t queueSize,
                                                uint64_t bitsPerSecond,
                                                uint64_t flexibleDataRateBitsPerSecond,
                                                const std::string& name,
                                                const std::string& channelName,
                                                const std::string& clusterName)
{
    return fmt::format(
        R"(CAN Controller {{ Id: {}, QueueSize: {}, BitsPerSecond: {}, )"
        R"(FlexibleDataRateBitsPerSecond: {}, Name: "{}", ChannelName: "{}", ClusterName: "{}" }})",
        controllerId,
        queueSize,
        bitsPerSecond,
        flexibleDataRateBitsPerSecond,
        name,
        channelName,
        clusterName);
}

[[nodiscard]] std::string CanMessageToString(SimulationTime timestamp,
                                             BusControllerId controllerId,
                                             BusMessageId messageId,
                                             uint32_t length,
                                             const uint8_t* data,
                                             CanMessageFlags flags)
{
    return fmt::format(
        "CAN Message {{ Timestamp: {}, ControllerId: {}, Id: {}, Length: {}, Data: {}, Flags: {} "
        "}}",
        SimulationTimeToString(timestamp),
        controllerId,
        messageId,
        length,
        DataToString(data, length, '-'),
        flags);
}

[[nodiscard]] std::string EthControllerToString(BusControllerId controllerId,
                                                uint32_t queueSize,
                                                uint64_t bitsPerSecond,
                                                std::array<uint8_t, EthAddressLength> macAddress,
                                                const std::string& name,
                                                const std::string& channelName,
                                                const std::string& clusterName)
{
    return fmt::format(
        R"(Ethernet Controller {{ Id: {}, QueueSize: {}, BitsPerSecond: {}, MacAddress: [{}], )"
        R"(Name: "{}", ChannelName: "{}", ClusterName: "{}" }})",
        controllerId,
        queueSize,
        bitsPerSecond,
        DataToString(macAddress.data(), sizeof(macAddress), ':'),
        name,
        channelName,
        clusterName);
}

[[nodiscard]] std::string EthMessageToString(SimulationTime timestamp,
                                             BusControllerId controllerId,
                                             uint32_t length,
                                             const uint8_t* data,
                                             EthMessageFlags flags)
{
    return fmt::format(
        "Ethernet Message {{ Timestamp: {}, ControllerId: {}, Length: {}, Data: {}, Flags: {} }}",
        SimulationTimeToString(timestamp),
        controllerId,
        length,
        DataToString(data, length, '-'),
        flags);
}

[[nodiscard]] std::string LinControllerToString(BusControllerId controllerId,
                                                uint32_t queueSize,
                                                uint64_t bitsPerSecond,
                                                LinControllerType type,
                                                const std::string& name,
                                                const std::string& channelName,
                                                const std::string& clusterName)
{
    return fmt::format(
        R"(LIN Controller {{ Id: {}, QueueSize: {}, BitsPerSecond: {}, Type: {}, Name: "{}", )"
        R"(ChannelName: "{}", ClusterName: "{}" }})",
        controllerId,
        queueSize,
        bitsPerSecond,
        type,
        name,
        channelName,
        clusterName);
}

[[nodiscard]] std::string LinMessageToString(SimulationTime timestamp,
                                             BusControllerId controllerId,
                                             BusMessageId messageId,
                                             uint32_t length,
                                             const uint8_t* data,
                                             LinMessageFlags flags)
{
    return fmt::format(
        "LIN Message {{ Timestamp: {}, ControllerId: {}, Id: {}, Length: {}, Data: {}, Flags: {} "
        "}}",
        SimulationTimeToString(timestamp),
        controllerId,
        messageId,
        length,
        DataToString(data, length, '-'),
        flags);
}

[[nodiscard]] std::string FrControllerToString(BusControllerId controllerId,
                                               uint32_t queueSize,
                                               uint64_t bitsPerSecond,
                                               const std::string& name,
                                               const std::string& channelName,
                                               const std::string& clusterName)
{
    return fmt::format(
        R"(FlexRay Controller {{ Id: {}, QueueSize: {}, BitsPerSecond: {}, Name: "{}", )"
        R"(ChannelName: "{}", ClusterName: "{}" }})",
        controllerId,
        queueSize,
        bitsPerSecond,
        name,
        channelName,
        clusterName);
}

[[nodiscard]] std::string FrMessageToString(SimulationTime timestamp,
                                            BusControllerId controllerId,
                                            BusMessageId messageId,
                                            uint32_t length,
                                            const uint8_t* data,
                                            FrMessageFlags flags)
{
    return fmt::format(
        "FlexRay Message {{ Timestamp: {}, ControllerId: {}, Id: {}, Length: {}, Data: {}, Flags: "
        "{} }}",
        SimulationTimeToString(timestamp),
        controllerId,
        messageId,
        length,
        DataToString(data, length, '-'),
        flags);
}

}  // namespace

[[nodiscard]] IoSignal IoSignalContainer::Convert() const
{
    IoSignal ioSignal{};
    ioSignal.id = id;
    ioSignal.length = length;
    ioSignal.dataType = dataType;
    ioSignal.sizeKind = sizeKind;
    ioSignal.name = name.c_str();
    return ioSignal;
}

[[nodiscard]] CanController CanControllerContainer::Convert() const
{
    CanController canController{};
    canController.id = id;
    canController.queueSize = queueSize;
    canController.bitsPerSecond = bitsPerSecond;
    canController.flexibleDataRateBitsPerSecond = flexibleDataRateBitsPerSecond;
    canController.name = name.c_str();
    canController.channelName = channelName.c_str();
    canController.clusterName = clusterName.c_str();
    return canController;
}

void CanMessage::WriteTo(CanMessageContainer& canMessageContainer) const
{
    canMessageContainer.timestamp = timestamp;
    canMessageContainer.controllerId = controllerId;
    canMessageContainer.id = id;
    canMessageContainer.flags = flags;
    canMessageContainer.length = length;
    memcpy(canMessageContainer.data.data(), data, length);
}

void CanMessageContainer::WriteTo(CanMessage& canMessage) const
{
    canMessage.timestamp = timestamp;
    canMessage.controllerId = controllerId;
    canMessage.id = id;
    canMessage.flags = flags;
    canMessage.length = length;
    canMessage.data = data.data();
}

[[nodiscard]] EthController EthControllerContainer::Convert() const
{
    EthController ethController{};
    ethController.id = id;
    ethController.queueSize = queueSize;
    ethController.bitsPerSecond = bitsPerSecond;
    ethController.macAddress = macAddress;
    ethController.name = name.c_str();
    ethController.channelName = channelName.c_str();
    ethController.clusterName = clusterName.c_str();
    return ethController;
}

void EthMessage::WriteTo(EthMessageContainer& ethMessageContainer) const
{
    ethMessageContainer.timestamp = timestamp;
    ethMessageContainer.controllerId = controllerId;
    ethMessageContainer.flags = flags;
    ethMessageContainer.length = length;
    memcpy(ethMessageContainer.data.data(), data, length);
}

void EthMessageContainer::WriteTo(EthMessage& ethMessage) const
{
    ethMessage.timestamp = timestamp;
    ethMessage.controllerId = controllerId;
    ethMessage.flags = flags;
    ethMessage.length = length;
    ethMessage.data = data.data();
}

[[nodiscard]] LinController LinControllerContainer::Convert() const
{
    LinController controller{};
    controller.id = id;
    controller.queueSize = queueSize;
    controller.bitsPerSecond = bitsPerSecond;
    controller.type = type;
    controller.name = name.c_str();
    controller.channelName = channelName.c_str();
    controller.clusterName = clusterName.c_str();
    return controller;
}

void LinMessage::WriteTo(LinMessageContainer& linMessageContainer) const
{
    linMessageContainer.timestamp = timestamp;
    linMessageContainer.controllerId = controllerId;
    linMessageContainer.id = id;
    linMessageContainer.flags = flags;
    linMessageContainer.length = length;
    memcpy(linMessageContainer.data.data(), data, length);
}

void LinMessageContainer::WriteTo(LinMessage& linMessage) const
{
    linMessage.timestamp = timestamp;
    linMessage.controllerId = controllerId;
    linMessage.id = id;
    linMessage.flags = flags;
    linMessage.length = length;
    linMessage.data = data.data();
}

[[nodiscard]] FrController FrControllerContainer::Convert() const
{
    FrController controller{};
    controller.id = id;
    controller.queueSize = queueSize;
    controller.bitsPerSecond = bitsPerSecond;
    controller.name = name.c_str();
    controller.channelName = channelName.c_str();
    controller.clusterName = clusterName.c_str();
    return controller;
}

void FrMessage::WriteTo(FrMessageContainer& frMessageContainer) const
{
    frMessageContainer.timestamp = timestamp;
    frMessageContainer.controllerId = controllerId;
    frMessageContainer.id = id;
    frMessageContainer.flags = flags;
    frMessageContainer.length = length;
    memcpy(frMessageContainer.data.data(), data, length);
}

void FrMessageContainer::WriteTo(FrMessage& frMessage) const
{
    frMessage.timestamp = timestamp;
    frMessage.controllerId = controllerId;
    frMessage.id = id;
    frMessage.flags = flags;
    frMessage.length = length;
    frMessage.data = data.data();
}

[[nodiscard]] std::string SimulationTimeToString(SimulationTime simulationTime)
{
    std::string str = std::to_string(simulationTime.count());

    size_t length = str.size();
    if (length < 10) {
        size_t countOfMissingZerosInFront = 10 - length;
        str.insert(str.begin(), countOfMissingZerosInFront, '0');
    }

    str.insert(str.size() - 9, 1, '.');
    while (str[str.size() - 1] == '0') {
        str.pop_back();
    }

    if (str[str.size() - 1] == '.') {
        str.pop_back();
    }

    return str;
}

[[nodiscard]] std::string format_as(const IoSignal& ioSignal)
{
    return IoSignalToString(ioSignal.id,
                            ioSignal.length,
                            ioSignal.dataType,
                            ioSignal.sizeKind,
                            ioSignal.name);
}

[[nodiscard]] std::string format_as(const IoSignalContainer& ioSignal)
{
    return IoSignalToString(ioSignal.id,
                            ioSignal.length,
                            ioSignal.dataType,
                            ioSignal.sizeKind,
                            ioSignal.name);
}

[[nodiscard]] std::string format_as(const CanController& canController)
{
    return CanControllerToString(canController.id,
                                 canController.queueSize,
                                 canController.bitsPerSecond,
                                 canController.flexibleDataRateBitsPerSecond,
                                 canController.name,
                                 canController.channelName,
                                 canController.clusterName);
}

[[nodiscard]] std::string format_as(const CanControllerContainer& canController)
{
    return CanControllerToString(canController.id,
                                 canController.queueSize,
                                 canController.bitsPerSecond,
                                 canController.flexibleDataRateBitsPerSecond,
                                 canController.name,
                                 canController.channelName,
                                 canController.clusterName);
}

[[nodiscard]] std::string format_as(const CanMessage& canMessage)
{
    return CanMessageToString(canMessage.timestamp,
                              canMessage.controllerId,
                              canMessage.id,
                              canMessage.length,
                              canMessage.data,
                              canMessage.flags);
}

[[nodiscard]] std::string format_as(const CanMessageContainer& canMessage)
{
    return CanMessageToString(canMessage.timestamp,
                              canMessage.controllerId,
                              canMessage.id,
                              canMessage.length,
                              canMessage.data.data(),
                              canMessage.flags);
}

[[nodiscard]] std::string format_as(const EthController& ethController)
{
    return EthControllerToString(ethController.id,
                                 ethController.queueSize,
                                 ethController.bitsPerSecond,
                                 ethController.macAddress,
                                 ethController.name,
                                 ethController.channelName,
                                 ethController.clusterName);
}

[[nodiscard]] std::string format_as(const EthControllerContainer& ethController)
{
    return EthControllerToString(ethController.id,
                                 ethController.queueSize,
                                 ethController.bitsPerSecond,
                                 ethController.macAddress,
                                 ethController.name,
                                 ethController.channelName,
                                 ethController.clusterName);
}

[[nodiscard]] std::string format_as(const EthMessage& ethMessage)
{
    return EthMessageToString(ethMessage.timestamp,
                              ethMessage.controllerId,
                              ethMessage.length,
                              ethMessage.data,
                              ethMessage.flags);
}

[[nodiscard]] std::string format_as(const EthMessageContainer& ethMessage)
{
    return EthMessageToString(ethMessage.timestamp,
                              ethMessage.controllerId,
                              ethMessage.length,
                              ethMessage.data.data(),
                              ethMessage.flags);
}

[[nodiscard]] std::string format_as(const LinController& linController)
{
    return LinControllerToString(linController.id,
                                 linController.queueSize,
                                 linController.bitsPerSecond,
                                 linController.type,
                                 linController.name,
                                 linController.channelName,
                                 linController.clusterName);
}

[[nodiscard]] std::string format_as(const LinControllerContainer& linController)
{
    return LinControllerToString(linController.id,
                                 linController.queueSize,
                                 linController.bitsPerSecond,
                                 linController.type,
                                 linController.name,
                                 linController.channelName,
                                 linController.clusterName);
}

[[nodiscard]] std::string format_as(const LinMessage& linMessage)
{
    return LinMessageToString(linMessage.timestamp,
                              linMessage.controllerId,
                              linMessage.id,
                              linMessage.length,
                              linMessage.data,
                              linMessage.flags);
}

[[nodiscard]] std::string format_as(const LinMessageContainer& linMessage)
{
    return LinMessageToString(linMessage.timestamp,
                              linMessage.controllerId,
                              linMessage.id,
                              linMessage.length,
                              linMessage.data.data(),
                              linMessage.flags);
}

[[nodiscard]] std::string format_as(const FrController& frController)
{
    return FrControllerToString(frController.id,
                                frController.queueSize,
                                frController.bitsPerSecond,
                                frController.name,
                                frController.channelName,
                                frController.clusterName);
}

[[nodiscard]] std::string format_as(const FrControllerContainer& frController)
{
    return FrControllerToString(frController.id,
                                frController.queueSize,
                                frController.bitsPerSecond,
                                frController.name,
                                frController.channelName,
                                frController.clusterName);
}

[[nodiscard]] std::string format_as(const FrMessage& frMessage)
{
    return FrMessageToString(frMessage.timestamp,
                             frMessage.controllerId,
                             frMessage.id,
                             frMessage.length,
                             frMessage.data,
                             frMessage.flags);
}

[[nodiscard]] std::string format_as(const FrMessageContainer& frMessage)
{
    return FrMessageToString(frMessage.timestamp,
                             frMessage.controllerId,
                             frMessage.id,
                             frMessage.length,
                             frMessage.data.data(),
                             frMessage.flags);
}

[[nodiscard]] std::string format_as(IoSignalId ioSignalId)
{
    return std::to_string(static_cast<uint32_t>(ioSignalId));
}

[[nodiscard]] std::string format_as(BusControllerId busControllerId)
{
    return std::to_string(static_cast<uint32_t>(busControllerId));
}

[[nodiscard]] std::string format_as(BusMessageId busMessageId)
{
    return std::to_string(static_cast<uint32_t>(busMessageId));
}

[[nodiscard]] std::string format_as(CanMessageFlags canMessageFlags)
{
    std::string str;

    if (HasFlag(canMessageFlags, CanMessageFlags::Loopback)) {
        str.append(",Loopback");
    }

    if (HasFlag(canMessageFlags, CanMessageFlags::Error)) {
        str.append(",Error");
    }

    if (HasFlag(canMessageFlags, CanMessageFlags::Drop)) {
        str.append(",Drop");
    }

    if (HasFlag(canMessageFlags, CanMessageFlags::ExtendedId)) {
        str.append(",ExtendedId");
    }

    if (HasFlag(canMessageFlags, CanMessageFlags::BitRateSwitch)) {
        str.append(",BitRateSwitch");
    }

    if (HasFlag(canMessageFlags, CanMessageFlags::FlexibleDataRateFormat)) {
        str.append(",FlexibleDataRateFormat");
    }

    if (HasFlag(canMessageFlags, CanMessageFlags::WakeEvent)) {
        str.append(",WakeEvent");
    }

    if (!str.empty()) {
        str.erase(0, 1);
    }

    return str;
}

[[nodiscard]] std::string format_as(EthMessageFlags ethMessageFlags)
{
    std::string str;

    if (HasFlag(ethMessageFlags, EthMessageFlags::Loopback)) {
        str.append(",Loopback");
    }

    if (HasFlag(ethMessageFlags, EthMessageFlags::Error)) {
        str.append(",Error");
    }

    if (HasFlag(ethMessageFlags, EthMessageFlags::Drop)) {
        str.append(",Drop");
    }

    if (HasFlag(ethMessageFlags, EthMessageFlags::WakeEvent)) {
        str.append(",WakeEvent");
    }

    if (!str.empty()) {
        str.erase(0, 1);
    }

    return str;
}

[[nodiscard]] std::string format_as(LinMessageFlags linMessageFlags)
{
    std::string str;

    if (HasFlag(linMessageFlags, LinMessageFlags::Loopback)) {
        str.append(",Loopback");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::Error)) {
        str.append(",Error");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::Drop)) {
        str.append(",Drop");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::Header)) {
        str.append(",Header");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::Response)) {
        str.append(",Response");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::WakeEvent)) {
        str.append(",WakeEvent");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::SleepEvent)) {
        str.append(",SleepEvent");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::EnhancedChecksum)) {
        str.append(",EnhancedChecksum");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::TransferOnce)) {
        str.append(",TransferOnce");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::ParityFailure)) {
        str.append(",ParityFailure");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::Collision)) {
        str.append(",Collision");
    }

    if (HasFlag(linMessageFlags, LinMessageFlags::NoResponse)) {
        str.append(",NoResponse");
    }

    if (!str.empty()) {
        str.erase(0, 1);
    }

    return str;
}

[[nodiscard]] std::string format_as(FrMessageFlags frMessageFlags)
{
    std::string str;

    if (HasFlag(frMessageFlags, FrMessageFlags::Loopback)) {
        str.append(",Loopback");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::Error)) {
        str.append(",Error");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::Drop)) {
        str.append(",Drop");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::Startup)) {
        str.append(",Startup");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::SyncFrame)) {
        str.append(",SyncFrame");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::NullFrame)) {
        str.append(",NullFrame");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::PayloadPreamble)) {
        str.append(",PayloadPreamble");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::TransferOnce)) {
        str.append(",TransferOnce");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::ChannelA)) {
        str.append(",ChannelA");
    }

    if (HasFlag(frMessageFlags, FrMessageFlags::ChannelB)) {
        str.append(",ChannelB");
    }

    if (!str.empty()) {
        str.erase(0, 1);
    }

    return str;
}

[[nodiscard]] std::string format_as(const std::vector<IoSignalContainer>& ioSignalContainers)
{
    return fmt::format("[{}]", fmt::join(ioSignalContainers, ", "));
}

[[nodiscard]] std::string format_as(
    const std::vector<CanControllerContainer>& canControllerContainers)
{
    return fmt::format("[{}]", fmt::join(canControllerContainers, ", "));
}

[[nodiscard]] std::string format_as(
    const std::vector<EthControllerContainer>& ethControllerContainers)
{
    return fmt::format("[{}]", fmt::join(ethControllerContainers, ", "));
}

[[nodiscard]] std::string format_as(
    const std::vector<LinControllerContainer>& linControllerContainers)
{
    return fmt::format("[{}]", fmt::join(linControllerContainers, ", "));
}

[[nodiscard]] std::string format_as(
    const std::vector<FrControllerContainer>& frControllerContainers)
{
    return fmt::format("[{}]", fmt::join(frControllerContainers, ", "));
}

[[nodiscard]] bool operator==(const IoSignal& first, const IoSignal& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (first.dataType != second.dataType) {
        return false;
    }

    if (first.sizeKind != second.sizeKind) {
        return false;
    }

    if (strcmp(first.name, second.name) != 0) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const IoSignalContainer& first,
                              const IoSignalContainer& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (first.dataType != second.dataType) {
        return false;
    }

    if (first.sizeKind != second.sizeKind) {
        return false;
    }

    if (first.name != second.name) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const CanController& first, const CanController& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (first.flexibleDataRateBitsPerSecond != second.flexibleDataRateBitsPerSecond) {
        return false;
    }

    if (strcmp(first.name, second.name) != 0) {
        return false;
    }

    if (strcmp(first.channelName, second.channelName) != 0) {
        return false;
    }

    if (strcmp(first.clusterName, second.clusterName) != 0) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const CanControllerContainer& first,
                              const CanControllerContainer& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (first.flexibleDataRateBitsPerSecond != second.flexibleDataRateBitsPerSecond) {
        return false;
    }

    if (first.name != second.name) {
        return false;
    }

    if (first.channelName != second.channelName) {
        return false;
    }

    if (first.clusterName != second.clusterName) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const CanMessage& first, const CanMessage& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.id != second.id) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data, second.data, first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const CanMessageContainer& first,
                              const CanMessageContainer& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.id != second.id) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data.data(), second.data.data(), first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const EthController& first, const EthController& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (!Equals(first.macAddress, second.macAddress)) {
        return false;
    }

    if (strcmp(first.name, second.name) != 0) {
        return false;
    }

    if (strcmp(first.channelName, second.channelName) != 0) {
        return false;
    }

    if (strcmp(first.clusterName, second.clusterName) != 0) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const EthControllerContainer& first,
                              const EthControllerContainer& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (!Equals(first.macAddress, second.macAddress)) {
        return false;
    }

    if (first.name != second.name) {
        return false;
    }

    if (first.channelName != second.channelName) {
        return false;
    }

    if (first.clusterName != second.clusterName) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const EthMessage& first, const EthMessage& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data, second.data, first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const EthMessageContainer& first,
                              const EthMessageContainer& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data.data(), second.data.data(), first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const LinController& first, const LinController& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (first.type != second.type) {
        return false;
    }

    if (strcmp(first.name, second.name) != 0) {
        return false;
    }

    if (strcmp(first.channelName, second.channelName) != 0) {
        return false;
    }

    if (strcmp(first.clusterName, second.clusterName) != 0) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const LinControllerContainer& first,
                              const LinControllerContainer& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (first.type != second.type) {
        return false;
    }

    if (first.name != second.name) {
        return false;
    }

    if (first.channelName != second.channelName) {
        return false;
    }

    if (first.clusterName != second.clusterName) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const LinMessage& first, const LinMessage& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.id != second.id) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data, second.data, first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const LinMessageContainer& first,
                              const LinMessageContainer& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.id != second.id) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data.data(), second.data.data(), first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const FrController& first, const FrController& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (strcmp(first.name, second.name) != 0) {
        return false;
    }

    if (strcmp(first.channelName, second.channelName) != 0) {
        return false;
    }

    if (strcmp(first.clusterName, second.clusterName) != 0) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const FrControllerContainer& first,
                              const FrControllerContainer& second) noexcept
{
    if (first.id != second.id) {
        return false;
    }

    if (first.queueSize != second.queueSize) {
        return false;
    }

    if (first.bitsPerSecond != second.bitsPerSecond) {
        return false;
    }

    if (first.name != second.name) {
        return false;
    }

    if (first.channelName != second.channelName) {
        return false;
    }

    if (first.clusterName != second.clusterName) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const FrMessage& first, const FrMessage& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.id != second.id) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data, second.data, first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] bool operator==(const FrMessageContainer& first,
                              const FrMessageContainer& second) noexcept
{
    if (first.timestamp != second.timestamp) {
        return false;
    }

    if (first.controllerId != second.controllerId) {
        return false;
    }

    if (first.id != second.id) {
        return false;
    }

    if (first.flags != second.flags) {
        return false;
    }

    if (first.length != second.length) {
        return false;
    }

    if (!Equals(first.data.data(), second.data.data(), first.length)) {
        return false;
    }

    return true;
}

[[nodiscard]] std::vector<IoSignal> Convert(
    const std::vector<IoSignalContainer>& ioSignalContainers)
{
    return ConvertContainers(ioSignalContainers);
}

[[nodiscard]] std::vector<CanController> Convert(
    const std::vector<CanControllerContainer>& canControllerContainers)
{
    return ConvertContainers(canControllerContainers);
}

[[nodiscard]] std::vector<EthController> Convert(
    const std::vector<EthControllerContainer>& ethControllerContainers)
{
    return ConvertContainers(ethControllerContainers);
}

[[nodiscard]] std::vector<LinController> Convert(
    const std::vector<LinControllerContainer>& linControllerContainers)
{
    return ConvertContainers(linControllerContainers);
}

[[nodiscard]] std::vector<FrController> Convert(
    const std::vector<FrControllerContainer>& frControllerContainers)
{
    return ConvertContainers(frControllerContainers);
}

[[nodiscard]] size_t GetDataTypeSize(DataType dataType)
{
    switch (dataType) {
    case DataType::Bool:
    case DataType::Int8:
    case DataType::UInt8:
        return 1;
    case DataType::Int16:
    case DataType::UInt16:
        return 2;
    case DataType::Int32:
    case DataType::UInt32:
    case DataType::Float32:
        return 4;
    case DataType::Int64:
    case DataType::UInt64:
    case DataType::Float64:
        return 8;
    }

    return 0;
}

[[nodiscard]] std::string ValueToString(DataType dataType, uint32_t length, const void* value)
{
    std::string str;
    for (uint32_t i = 0; i < length; i++) {
        if (i > 0) {
            str.append(" ");
        }

        DataTypeValueToString(str, dataType, i, value);
    }

    return str;
}

[[nodiscard]] std::string IoDataToString(const IoSignal& ioSignal,
                                         uint32_t length,
                                         const void* value)
{
    return fmt::format("IO Data {{ Id: {}, Length: {}, Data: {} }}",
                       ioSignal.id,
                       length,
                       ValueToString(ioSignal.dataType, length, value));
}

[[nodiscard]] std::string DataToString(const uint8_t* data, size_t dataLength, char separator)
{
    fmt::memory_buffer result;
    for (uint32_t i = 0; i < dataLength; i++) {
        fmt::format_to(std::back_inserter(result), "{:02x}", data[i]);
        if ((i < (dataLength - 1)) && (separator != 0)) {
            fmt::format_to(std::back_inserter(result), "{}", separator);
        }
    }

    return fmt::to_string(result);
}

}  // namespace DsVeosCoSim
