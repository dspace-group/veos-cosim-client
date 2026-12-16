// Copyright dSPACE SE & Co. KG. All rights reserved.

#include <fmt/format.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "Channel.hpp"
#include "CheckedAssertions.hpp"
#include "CoSimTypes.hpp"
#include "Helper.hpp"
#include "Protocol.hpp"
#include "Result.hpp"
#include "SignalExchange.hpp"
#include "SignalExchangeLocalWin.hpp"
#include "TestHelper.hpp"

using namespace DsVeosCoSim;
using namespace testing;

namespace {

constexpr std::array CoSimTypes{CoSimType::Client, CoSimType::Server};

constexpr std::array SignalExchangeConnectionKinds{ConnectionKind::Local, ConnectionKind::Remote};

constexpr std::array DataTypes{
    DataType::Bool,
    DataType::Int8,
    DataType::Int16,
    DataType::Int32,
    DataType::Int64,
    DataType::UInt8,
    DataType::UInt16,
    DataType::UInt32,
    DataType::UInt64,
    DataType::Float32,
    DataType::Float64,
};

struct EventData {
    IoSignalContainer signal{};
    std::vector<uint8_t> data;
};

[[nodiscard]] std::vector<uint8_t> GenerateNonzeroIoData(const IoSignalContainer& signal)
{
    auto data = GenerateIoData(signal);
    if (std::all_of(data.begin(), data.end(), [](uint8_t value) { return value == 0; })) {
        data.front() = 1;
    }

    return data;
}

#ifdef _WIN32

[[nodiscard]] IoSignalContainer CreateLayoutSignal(uint32_t id)
{
    IoSignalContainer signal = CreateSignal(DataType::UInt32, SizeKind::Fixed);
    signal.id = static_cast<IoSignalId>(id);
    signal.length = 1;
    return signal;
}

TEST(TestLocalSignalExchange, SharedMemoryLayoutFollowsSignalListOrder)
{
    auto firstSignal = CreateLayoutSignal(1);
    auto secondSignal = CreateLayoutSignal(2);
    auto thirdSignal = CreateLayoutSignal(9);
    std::string name = GenerateString("SignalExchangeLayout");
    std::unique_ptr<IProtocol> protocol;
    AssertOk(CreateProtocol(ProtocolVersionLatest, protocol));
    std::unique_ptr<SignalExchangeDetail::ISignalExchangePart> signalExchange;
    AssertOk(SignalExchangeDetail::LocalSignalExchangePart::Create(
        *protocol,
        {firstSignal.Convert(), secondSignal.Convert(), thirdSignal.Convert()},
        name,
        signalExchange));

    uint32_t length{};
    const void* firstData{};
    const void* secondData{};
    const void* thirdData{};
    AssertOk(signalExchange->Read(firstSignal.id, length, &firstData));
    AssertOk(signalExchange->Read(secondSignal.id, length, &secondData));
    AssertOk(signalExchange->Read(thirdSignal.id, length, &thirdData));

    // Each signal occupies two buffers, each containing a length and its payload.
    constexpr std::ptrdiff_t SignalStorageSize = 2 * (sizeof(uint32_t) + sizeof(uint32_t));
    EXPECT_CHECKED_EQ(static_cast<const uint8_t*>(secondData) - static_cast<const uint8_t*>(firstData),
                      SignalStorageSize);
    EXPECT_CHECKED_EQ(static_cast<const uint8_t*>(thirdData) - static_cast<const uint8_t*>(secondData),
                      SignalStorageSize);
}

#endif

void SwitchSignals(std::vector<IoSignal>& incomingSignals, std::vector<IoSignal>& outgoingSignals, CoSimType coSimType)
{
    if (coSimType == CoSimType::Server) {
        std::swap(incomingSignals, outgoingSignals);
    }
}

class TestSignalExchangeWithCoSimType : public TestWithParam<std::tuple<CoSimType, ConnectionKind>> {
  protected:
    std::unique_ptr<IProtocol> _protocol;

    void SetUp() override
    {
        AssertOk(CreateProtocol(ProtocolVersionLatest, _protocol));
    }
};

INSTANTIATE_TEST_SUITE_P(Test,
                         TestSignalExchangeWithCoSimType,
                         testing::Combine(testing::ValuesIn(CoSimTypes),
                                          testing::ValuesIn(SignalExchangeConnectionKinds)),
                         [](const testing::TestParamInfo<std::tuple<CoSimType, ConnectionKind>>& info) {
                             return fmt::format("{}_{}", std::get<0>(info.param), std::get<1>(info.param));
                         });

TEST_P(TestSignalExchangeWithCoSimType, CreateWithZeroIoSignalInfos)
{
    // Arrange
    auto [coSimType, connectionKind] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    std::unique_ptr<SignalExchange> signalExchange;

    // Act
    Result result = CreateSignalExchange(coSimType, connectionKind, name, {}, {}, *_protocol, signalExchange);

    // Assert
    AssertOk(result);
}

class TestSignalExchange : public TestWithParam<std::tuple<CoSimType, ConnectionKind, DataType>> {
  protected:
    static std::unique_ptr<Channel> _senderChannel;
    static std::unique_ptr<Channel> _receiverChannel;
    std::unique_ptr<IProtocol> _protocol;

    static void SetUpTestSuite()
    {
        std::unique_ptr<ChannelServer> remoteServer;
        AssertOk(CreateTcpChannelServer(0, {"127.0.0.1"}, remoteServer));
        uint16_t port = remoteServer->GetLocalPort();

        AssertOk(TryConnectToTcpChannel("127.0.0.1", port, 0, DefaultTimeoutInMilliseconds, _senderChannel));
        AssertOk(remoteServer->TryAccept(_receiverChannel));
    }

    static void TearDownTestSuite()
    {
        _senderChannel->Disconnect();
        _receiverChannel->Disconnect();

        _senderChannel.reset();
        _receiverChannel.reset();
    }

    void SetUp() override
    {
        AssertOk(CreateProtocol(ProtocolVersionLatest, _protocol));
    }

    static void Transfer(SignalExchange& writerSignalExchange, SignalExchange& readerSignalExchange)
    {
        ChannelReader& reader = _receiverChannel->GetReader();
        ChannelWriter& writer = _senderChannel->GetWriter();

        AssertOk(writerSignalExchange.Serialize(writer));
        AssertOk(writer.EndWrite());

        AssertOk(readerSignalExchange.Deserialize(reader, GenerateSimulationTime(), {}));
    }

    static void TransferWithEvents(SignalExchange& writerSignalExchange,
                                   SignalExchange& readerSignalExchange,
                                   std::deque<EventData> expectedCallbacks)
    {
        ChannelReader& reader = _receiverChannel->GetReader();
        ChannelWriter& writer = _senderChannel->GetWriter();

        SimulationTime simulationTime = GenerateSimulationTime();

        Callbacks callbacks{};
        callbacks.incomingSignalChangedCallback =
            [&](SimulationTime simTime, const IoSignal& changedIoSignal, uint32_t length, const void* value) {
                ASSERT_CHECKED_EQ(simTime, simulationTime);
                ASSERT_FALSE(expectedCallbacks.empty());
                auto [signal, data] = expectedCallbacks.front();
                ASSERT_CHECKED_EQ(signal.id, changedIoSignal.id);
                ASSERT_CHECKED_EQ(signal.length, length);
                std::vector<uint8_t> receivedData;
                receivedData.resize(length * GetDataTypeSize(changedIoSignal.dataType));
                memcpy(receivedData.data(), value, receivedData.size());
                ASSERT_THAT(receivedData, ContainerEq(data));
                expectedCallbacks.pop_front();
            };

        AssertOk(writerSignalExchange.Serialize(writer));
        AssertOk(writer.EndWrite());

        AssertOk(readerSignalExchange.Deserialize(reader, simulationTime, callbacks));

        ASSERT_TRUE(expectedCallbacks.empty()) << "Not all expected callbacks were called.";
    }
};

std::unique_ptr<Channel> TestSignalExchange::_senderChannel;
std::unique_ptr<Channel> TestSignalExchange::_receiverChannel;

INSTANTIATE_TEST_SUITE_P(,
                         TestSignalExchange,
                         testing::Combine(testing::ValuesIn(CoSimTypes),
                                          testing::ValuesIn(SignalExchangeConnectionKinds),
                                          testing::ValuesIn(DataTypes)),
                         [](const testing::TestParamInfo<std::tuple<CoSimType, ConnectionKind, DataType>>& info) {
                             return fmt::format("{}_{}_{}",
                                                std::get<0>(info.param),
                                                std::get<1>(info.param),
                                                std::get<2>(info.param));
                         });

TEST_P(TestSignalExchange, InitialDataOfFixedSizedSignal)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector incomingSignals = {signal.Convert()};
    std::vector<IoSignal> outgoingSignals;
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> signalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  signalExchange));

    std::vector<uint8_t> initialValue = CreateZeroedIoData(signal);

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    // Act
    Result result = signalExchange->Read(signal.id, readLength, readValue.data());

    // Assert
    AssertOk(result);
    ASSERT_CHECKED_EQ(signal.length, readLength);
    ASSERT_THAT(readValue, ContainerEq(initialValue));
}

TEST_P(TestSignalExchange, InitialDataOfVariableSizedSignal)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);

    std::vector incomingSignals = {signal.Convert()};
    std::vector<IoSignal> outgoingSignals;
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> signalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  signalExchange));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    // Act
    Result result = signalExchange->Read(signal.id, readLength, readValue.data());

    // Assert
    AssertOk(result);
    ASSERT_CHECKED_EQ(uint32_t{0}, readLength);
}

TEST_P(TestSignalExchange, WriteFixedSizedDataAndRead)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    Transfer(*writerSignalExchange, *readerSignalExchange);

    // Act
    AssertOk(readerSignalExchange->Read(signal.id, readLength, readValue.data()));

    // Assert
    ASSERT_CHECKED_EQ(signal.length, readLength);
    ASSERT_THAT(readValue, ContainerEq(writeValue));
}

TEST_P(TestSignalExchange, WriteFixedSizedDataTwiceAndReadLatestValue)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Second write with different data
    writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    Transfer(*writerSignalExchange, *readerSignalExchange);

    // Act
    AssertOk(readerSignalExchange->Read(signal.id, readLength, readValue.data()));

    // Assert
    ASSERT_CHECKED_EQ(signal.length, readLength);
    ASSERT_THAT(readValue, ContainerEq(writeValue));
}

TEST_P(TestSignalExchange, WriteFixedSizedDataAndReceiveEvent)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateNonzeroIoData(signal);

    // Act and assert
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));
    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});
}

TEST_P(TestSignalExchange, WriteFixedSizedDataTwiceAndReceiveOneEvent)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    writeValue[0] = 1;

    // Act and assert
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Second write with different data
    writeValue[0]++;
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Act and assert
    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});
}

TEST_P(TestSignalExchange, NoNewEventIfFixedSizedDataDoesNotChangeWithSharedMemory)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);
    signal.length = GenerateRandom(2U, 10U);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateNonzeroIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});

    // Second write with same data
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Act and assert
    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {});
}

TEST_P(TestSignalExchange, WriteVariableSizedDataAndRead)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    Transfer(*writerSignalExchange, *readerSignalExchange);

    // Act
    AssertOk(readerSignalExchange->Read(signal.id, readLength, readValue.data()));

    // Assert
    ASSERT_CHECKED_EQ(signal.length, readLength);
    ASSERT_THAT(readValue, ContainerEq(writeValue));
}

TEST_P(TestSignalExchange, WriteVariableSizedDataTwiceAndReadLatestValue)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Second write with different data
    writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    Transfer(*writerSignalExchange, *readerSignalExchange);

    // Act
    AssertOk(readerSignalExchange->Read(signal.id, readLength, readValue.data()));

    // Assert
    ASSERT_CHECKED_EQ(signal.length, readLength);
    ASSERT_THAT(readValue, ContainerEq(writeValue));
}

TEST_P(TestSignalExchange, WriteVariableSizedDataAndReceiveEvent)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);

    // Act and assert
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});
}

TEST_P(TestSignalExchange, WriteVariableSizedDataTwiceAndReceiveOneEvent)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);

    // Act and assert
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Second write with different data
    writeValue[0]++;
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Act and assert
    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});
}

TEST_P(TestSignalExchange, WriteVariableSizedDataWhereOnlyOneElementChangedAndReceiveEvent)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);
    signal.length = GenerateRandom(2U, 10U);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});

    // Act and assert

    ++writeValue[0];  // Only change one byte, so that only element is changed
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});
}

TEST_P(TestSignalExchange, WriteVariableSizedDataWithOnlyChangedLengthAndReceiveEventWithSharedMemory)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);
    signal.length = GenerateRandom(2U, 10U);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    IoSignalContainer signalCopy = signal;
    signalCopy.length--;

    std::vector<uint8_t> writeValue = GenerateIoData(signalCopy);
    AssertOk(writerSignalExchange->Write(signal.id, signalCopy.length, writeValue.data()));

    // Act and assert
    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signalCopy, writeValue}});
}

TEST_P(TestSignalExchange, NoNewEventIfVariableSizedDataDoesNotChangeWithSharedMemory)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Variable);
    signal.length = GenerateRandom(2U, 10U);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {{signal, writeValue}});

    // Second write with same data
    AssertOk(writerSignalExchange->Write(signal.id, signal.length, writeValue.data()));

    // Act and assert
    TransferWithEvents(*writerSignalExchange, *readerSignalExchange, {});
}

TEST_P(TestSignalExchange, WriteMultipleSignalsAndReceiveMultipleEvents)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal1 = CreateSignal(dataType, SizeKind::Fixed);
    IoSignalContainer signal2 = CreateSignal(dataType, SizeKind::Fixed);
    IoSignalContainer signal3 = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal1.Convert(), signal2.Convert(), signal3.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> writerSignalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  writerSignalExchange));

    std::unique_ptr<SignalExchange> readerSignalExchange;
    AssertOk(CreateSignalExchange(GetCounterPart(coSimType),
                                  connectionKind,
                                  GetCounterPart(name, connectionKind),
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  readerSignalExchange));

    std::vector<uint8_t> value1 = GenerateNonzeroIoData(signal1);
    std::vector<uint8_t> value2 = GenerateNonzeroIoData(signal2);
    std::vector<uint8_t> value3 = GenerateNonzeroIoData(signal3);

    // Act and assert
    AssertOk(writerSignalExchange->Write(signal1.id, signal1.length, value1.data()));
    AssertOk(writerSignalExchange->Write(signal2.id, signal2.length, value2.data()));
    AssertOk(writerSignalExchange->Write(signal3.id, signal3.length, value3.data()));

    TransferWithEvents(*writerSignalExchange,
                       *readerSignalExchange,
                       {{signal1, value1}, {signal2, value2}, {signal3, value3}});
}

TEST_P(TestSignalExchange, WriteToInvalidSignalIdShouldFail)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> signalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  signalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);
    IoSignalId invalidId{99999};  // Non-existent ID

    // Act
    Result result = signalExchange->Write(invalidId, signal.length, writeValue.data());

    // Assert
    AssertError(result);
}

TEST_P(TestSignalExchange, ReadFromInvalidSignalIdShouldFail)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals = {signal.Convert()};
    std::vector<IoSignal> outgoingSignals;
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> signalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  signalExchange));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);
    IoSignalId invalidId{99999};  // Non-existent ID

    // Act
    Result result = signalExchange->Read(invalidId, readLength, readValue.data());

    // Assert
    AssertError(result);
}

TEST_P(TestSignalExchange, WriteToIncomingSignalShouldFail)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals = {signal.Convert()};  // Signal is incoming
    std::vector<IoSignal> outgoingSignals;
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> signalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  signalExchange));

    std::vector<uint8_t> writeValue = GenerateIoData(signal);

    // Act
    Result result = signalExchange->Write(signal.id, signal.length, writeValue.data());

    // Assert
    AssertError(result);
}

TEST_P(TestSignalExchange, ReadFromOutgoingSignalShouldFail)
{
    // Arrange
    auto [coSimType, connectionKind, dataType] = GetParam();

    std::string name = GenerateString("SignalExchange名前");

    IoSignalContainer signal = CreateSignal(dataType, SizeKind::Fixed);

    std::vector<IoSignal> incomingSignals;
    std::vector outgoingSignals = {signal.Convert()};  // Signal is outgoing
    SwitchSignals(incomingSignals, outgoingSignals, coSimType);

    std::unique_ptr<SignalExchange> signalExchange;
    AssertOk(CreateSignalExchange(coSimType,
                                  connectionKind,
                                  name,
                                  incomingSignals,
                                  outgoingSignals,
                                  *_protocol,
                                  signalExchange));

    uint32_t readLength{};
    std::vector<uint8_t> readValue = CreateZeroedIoData(signal);

    // Act
    Result result = signalExchange->Read(signal.id, readLength, readValue.data());

    // Assert
    AssertError(result);
}

}  // namespace
