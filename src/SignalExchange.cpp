// Copyright dSPACE SE & Co. KG. All rights reserved.

#include "SignalExchange.hpp"

#include <fmt/format.h>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "Channel.hpp"
#include "CoSimTypes.hpp"
#include "Protocol.hpp"
#include "Result.hpp"
#include "SignalExchangeCommon.hpp"
#include "SignalExchangeLocalWin.hpp"
#include "SignalExchangeLocked.hpp"
#include "SignalExchangeRemote.hpp"

namespace DsVeosCoSim {

using SignalExchangeDetail::ISignalExchangePart;

#ifdef _WIN32

using SignalExchangeDetail::LocalSignalExchangePart;

#endif

using SignalExchangeDetail::LockedSignalExchangePart;
using SignalExchangeDetail::RemoteSignalExchangePart;

namespace {

[[nodiscard]] Result CreateSignalExchangePart(
    CoSimType coSimType,
    [[maybe_unused]] ConnectionKind connectionKind,
    [[maybe_unused]] std::string_view name,
    const std::vector<IoSignal>& signals,
    IProtocol& protocol,
    [[maybe_unused]] bool isWritePart,
    std::unique_ptr<ISignalExchangePart>& signalExchangePart)
{
#ifdef _WIN32
    if (connectionKind == ConnectionKind::Local) {
        std::string partName = fmt::format("{}.{}", name, isWritePart ? "Outgoing" : "Incoming");
        if (coSimType == CoSimType::Server) {
            partName = fmt::format("{}.{}", name, isWritePart ? "Incoming" : "Outgoing");
        }

        CheckResult(LocalSignalExchangePart::Create(protocol,
                                                    signals,
                                                    std::move(partName),
                                                    signalExchangePart));
    } else {
#endif
        CheckResult(RemoteSignalExchangePart::Create(protocol, signals, signalExchangePart));
#ifdef _WIN32
    }
#endif

    if (coSimType == CoSimType::Client) {
        signalExchangePart =
            std::make_unique<LockedSignalExchangePart>(std::move(signalExchangePart));
    }

    return CreateOk();
}

}  // namespace

SignalExchange::SignalExchange(std::unique_ptr<ISignalExchangePart> writePart,
                               std::unique_ptr<ISignalExchangePart> readPart)
    : _writePart(std::move(writePart))
    , _readPart(std::move(readPart))
{
}

SignalExchange::~SignalExchange() noexcept = default;

void SignalExchange::ClearData() const
{
    _readPart->ClearData();
    _writePart->ClearData();
}

[[nodiscard]] Result SignalExchange::Write(IoSignalId signalId,
                                           uint32_t length,
                                           const void* value) const
{
    return _writePart->Write(signalId, length, value);
}

[[nodiscard]] Result SignalExchange::Read(IoSignalId signalId, uint32_t& length, void* value) const
{
    return _readPart->Read(signalId, length, value);
}

[[nodiscard]] Result SignalExchange::Read(IoSignalId signalId,
                                          uint32_t& length,
                                          const void** value) const
{
    return _readPart->Read(signalId, length, value);
}

[[nodiscard]] Result SignalExchange::Serialize(ChannelWriter& writer) const
{
    return _writePart->Serialize(writer);
}

[[nodiscard]] Result SignalExchange::Deserialize(ChannelReader& reader,
                                                 SimulationTime simulationTime,
                                                 const Callbacks& callbacks) const
{
    return _readPart->Deserialize(reader, simulationTime, callbacks);
}

[[nodiscard]] Result CreateSignalExchange(CoSimType coSimType,
                                          ConnectionKind connectionKind,
                                          std::string_view name,
                                          const std::vector<IoSignal>& incomingSignals,
                                          const std::vector<IoSignal>& outgoingSignals,
                                          IProtocol& protocol,
                                          std::unique_ptr<SignalExchange>& signalExchange)
{
    const std::vector<IoSignal>* writeSignals = &outgoingSignals;
    const std::vector<IoSignal>* readSignals = &incomingSignals;
    if (coSimType == CoSimType::Server) {
        writeSignals = &incomingSignals;
        readSignals = &outgoingSignals;
    }

    std::unique_ptr<ISignalExchangePart> writePart;
    CheckResult(CreateSignalExchangePart(coSimType,
                                         connectionKind,
                                         name,
                                         *writeSignals,
                                         protocol,
                                         true,
                                         writePart));

    std::unique_ptr<ISignalExchangePart> readPart;
    CheckResult(CreateSignalExchangePart(coSimType,
                                         connectionKind,
                                         name,
                                         *readSignals,
                                         protocol,
                                         false,
                                         readPart));

    signalExchange = std::make_unique<SignalExchange>(std::move(writePart), std::move(readPart));
    signalExchange->ClearData();
    return CreateOk();
}

}  // namespace DsVeosCoSim
