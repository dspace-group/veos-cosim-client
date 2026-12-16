// Copyright dSPACE SE & Co. KG. All rights reserved.

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include "CoSimServer.hpp"
#include "CoSimTypes.hpp"
#include "Helper.hpp"
#include "Logger.hpp"
#include "Result.hpp"

using namespace DsVeosCoSim;
using namespace std::chrono;
using namespace std::chrono_literals;

namespace {

class ServerWrapper final {
  public:
    ServerWrapper() = default;

    ~ServerWrapper() noexcept
    {
        StopBackgroundThread();
    }

    ServerWrapper(const ServerWrapper&) = delete;
    ServerWrapper& operator=(const ServerWrapper&) = delete;

    ServerWrapper(ServerWrapper&&) = delete;
    ServerWrapper& operator=(ServerWrapper&&) = delete;

    [[nodiscard]] Result Load(const CoSimServerConfig& config)
    {
        _config = config;
        _server = std::make_unique<CoSimServer>();
        std::scoped_lock lock(_mutex);
        return _server->Load(config);
    }

    [[nodiscard]] Result Step(SimulationTime simulationTime, SimulationTime& nextSimulationTime)
    {
        std::scoped_lock lock(_mutex);
        return _server->Step(simulationTime, nextSimulationTime);
    }

    [[nodiscard]] Result Start(SimulationTime simulationTime)
    {
        std::scoped_lock lock(_mutex);
        return _server->Start(simulationTime);
    }

    [[nodiscard]] Result Stop(SimulationTime simulationTime)
    {
        std::scoped_lock lock(_mutex);
        return _server->Stop(simulationTime);
    }

    [[nodiscard]] Result Pause(SimulationTime simulationTime)
    {
        std::scoped_lock lock(_mutex);
        return _server->Pause(simulationTime);
    }

    [[nodiscard]] Result Continue(SimulationTime simulationTime)
    {
        std::scoped_lock lock(_mutex);
        return _server->Continue(simulationTime);
    }

    [[nodiscard]] Result Terminate(SimulationTime simulationTime)
    {
        std::scoped_lock lock(_mutex);
        return _server->Terminate(simulationTime, TerminateReason::Error);
    }

    [[nodiscard]] Result Write(IoSignalId signalId,
                               uint32_t length,
                               const std::vector<uint8_t>& value)
    {
        std::scoped_lock lock(_mutex);
        return _server->Write(signalId, length, value.data());
    }

    [[nodiscard]] Result Transmit(const CanMessageContainer& messageContainer)
    {
        std::scoped_lock lock(_mutex);
        return _server->Transmit(messageContainer);
    }

    [[nodiscard]] Result Transmit(const EthMessageContainer& messageContainer)
    {
        std::scoped_lock lock(_mutex);
        return _server->Transmit(messageContainer);
    }

    [[nodiscard]] Result Transmit(const LinMessageContainer& messageContainer)
    {
        std::scoped_lock lock(_mutex);
        return _server->Transmit(messageContainer);
    }

    [[nodiscard]] Result Transmit(const FrMessageContainer& messageContainer)
    {
        std::scoped_lock lock(_mutex);
        return _server->Transmit(messageContainer);
    }

    void StartBackgroundThread()
    {
        _stopBackgroundThreadFlag = false;
        _backgroundThread = std::thread([&] {
            while (!_stopBackgroundThreadFlag) {
                std::this_thread::sleep_for(100ms);
                std::scoped_lock lock(_mutex);
                SimulationTime roundTripTime{};
                if (!IsOk(_server->BackgroundService(roundTripTime))) {
                    LogError("Error in background task.");
                    return;
                }
            }
        });
    }

    void StopBackgroundThread()
    {
        if (!_backgroundThread.joinable()) {
            return;
        }

        _stopBackgroundThreadFlag = true;
        if (std::this_thread::get_id() == _backgroundThread.get_id()) {
            _backgroundThread.detach();
        } else {
            _backgroundThread.join();
        }
    }

    [[nodiscard]] const std::vector<IoSignalContainer>& GetIncomingSignals() const
    {
        return _config.incomingSignals;
    }

    [[nodiscard]] const std::vector<CanControllerContainer>& GetCanControllers() const
    {
        return _config.canControllers;
    }

    [[nodiscard]] const std::vector<EthControllerContainer>& GetEthControllers() const
    {
        return _config.ethControllers;
    }

    [[nodiscard]] const std::vector<LinControllerContainer>& GetLinControllers() const
    {
        return _config.linControllers;
    }

    [[nodiscard]] const std::vector<FrControllerContainer>& GetFrControllers() const
    {
        return _config.frControllers;
    }

  private:
    std::unique_ptr<CoSimServer> _server;
    std::mutex _mutex;
    CoSimServerConfig _config;

    std::atomic<bool> _stopBackgroundThreadFlag{};
    std::thread _backgroundThread;
};

bool SendIoData;
bool SendCanMessages;
bool SendEthMessages;
bool SendLinMessages;
bool SendFrMessages;
bool PrintStepsPerSecond;

int64_t PerformanceStepCount;
std::chrono::steady_clock::time_point PerformanceMeasurementStart;
bool PerformanceMeasurementActive;
std::chrono::steady_clock::time_point LastPerformancePrintTime;

bool StopSimulationThreadFlag;
std::thread SimulationThread;
std::thread::id SimulationThreadId;

SimulationTime CurrentTime;

SimulationTime SendLastHalfSecond = -1s;
int64_t SendCounter = 0;

std::unique_ptr<ServerWrapper> Server;

std::mutex LockState;
SimulationState State;

void PrintStatus(bool value, std::string_view what)
{
    if (value) {
        LogInfo("Enabled sending {}.", what);
    } else {
        LogInfo("Disabled sending {}.", what);
    }
}

void SwitchSendingIoSignals()
{
    SendIoData = !SendIoData;
    PrintStatus(SendIoData, "IO data");
}

void SwitchSendingCanMessages()
{
    SendCanMessages = !SendCanMessages;
    PrintStatus(SendCanMessages, "CAN messages");
}

void SwitchSendingEthMessages()
{
    SendEthMessages = !SendEthMessages;
    PrintStatus(SendEthMessages, "Ethernet messages");
}

void SwitchSendingLinMessages()
{
    SendLinMessages = !SendLinMessages;
    PrintStatus(SendLinMessages, "LIN messages");
}

void SwitchSendingFrMessages()
{
    SendFrMessages = !SendFrMessages;
    PrintStatus(SendFrMessages, "FlexRay messages");
}

void StartPerformanceMeasurement()
{
    PerformanceStepCount = 0;
    PerformanceMeasurementStart = std::chrono::steady_clock::now();
    PerformanceMeasurementActive = true;
    LastPerformancePrintTime = {};
    SendLastHalfSecond = -1s;
    SendCounter = 0;
}

void StopPerformanceMeasurement()
{
    if (!PerformanceMeasurementActive) {
        return;
    }

    PerformanceMeasurementActive = false;

    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() -
                                                   PerformanceMeasurementStart)
                         .count();
    if (seconds > 0.0) {
        LogInfo("Performance: {:.1f} steps per second average ({} steps in {:.3f} s).",
                static_cast<double>(PerformanceStepCount) / seconds,
                PerformanceStepCount,
                seconds);
    }
}

void PrintCurrentStepsPerSecond()
{
    if (!PerformanceMeasurementActive || !PrintStepsPerSecond) {
        return;
    }

    auto now = std::chrono::steady_clock::now();

    if (now - LastPerformancePrintTime < 1s) {
        return;
    }

    LastPerformancePrintTime = now;

    double seconds = std::chrono::duration<double>(now - PerformanceMeasurementStart).count();
    if (seconds > 0.0) {
        LogInfo("Steps per second: {:.1f} ({} steps in {:.1f} s).",
                static_cast<double>(PerformanceStepCount) / seconds,
                PerformanceStepCount,
                seconds);
    }
}

void SwitchPrintingStepsPerSecond()
{
    PrintStepsPerSecond = !PrintStepsPerSecond;
    if (PrintStepsPerSecond) {
        LogInfo("Enabled printing steps per second.");
    } else {
        LogInfo("Disabled printing steps per second.");
    }
}

[[nodiscard]] Result WriteOutGoingSignal(const IoSignalContainer& ioSignal)
{
    size_t length = GetDataTypeSize(ioSignal.dataType) * ioSignal.length;
    std::vector<uint8_t> data = GenerateBytes(length);

    return Server->Write(ioSignal.id, ioSignal.length, data);
}

[[nodiscard]] Result TransmitCanMessage(const CanControllerContainer& controller)
{
    CanMessageContainer messageContainer{};
    FillWithRandom(messageContainer, controller.id);

    return Server->Transmit(messageContainer);
}

[[nodiscard]] Result TransmitEthMessage(const EthControllerContainer& controller)
{
    EthMessageContainer messageContainer{};
    FillWithRandom(messageContainer, controller.id);

    return Server->Transmit(messageContainer);
}

[[nodiscard]] Result TransmitLinMessage(const LinControllerContainer& controller)
{
    LinMessageContainer messageContainer{};
    FillWithRandom(messageContainer, controller.id);

    return Server->Transmit(messageContainer);
}

[[nodiscard]] Result TransmitFrMessage(const FrControllerContainer& controller)
{
    FrMessageContainer messageContainer{};
    FillWithRandom(messageContainer, controller.id);

    return Server->Transmit(messageContainer);
}

[[nodiscard]] Result SendSomeData(SimulationTime simulationTime)
{
    SimulationTime currentHalfSecond = simulationTime / 500000000;
    if (currentHalfSecond == SendLastHalfSecond) {
        return CreateOk();
    }

    SendLastHalfSecond = currentHalfSecond;
    SendCounter++;

    if (SendIoData && ((SendCounter % 5) == 0)) {
        for (const IoSignalContainer& signal : Server->GetIncomingSignals()) {
            CheckResult(WriteOutGoingSignal(signal));
        }
    }

    if (SendCanMessages && ((SendCounter % 5) == 1)) {
        for (const CanControllerContainer& controller : Server->GetCanControllers()) {
            CheckResult(TransmitCanMessage(controller));
        }
    }

    if (SendEthMessages && ((SendCounter % 5) == 2)) {
        for (const EthControllerContainer& controller : Server->GetEthControllers()) {
            CheckResult(TransmitEthMessage(controller));
        }
    }

    if (SendLinMessages && ((SendCounter % 5) == 3)) {
        for (const LinControllerContainer& controller : Server->GetLinControllers()) {
            CheckResult(TransmitLinMessage(controller));
        }
    }

    if (SendFrMessages && ((SendCounter % 5) == 4)) {
        for (const FrControllerContainer& controller : Server->GetFrControllers()) {
            CheckResult(TransmitFrMessage(controller));
        }
    }

    return CreateOk();
}

[[nodiscard]] Result DoSimulationLoop()
{
    while (!StopSimulationThreadFlag) {
        CheckResult(SendSomeData(CurrentTime));

        SimulationTime nextSimulationTime{};
        CheckResult(Server->Step(CurrentTime, nextSimulationTime));

        PerformanceStepCount++;
        PrintCurrentStepsPerSecond();

        if (nextSimulationTime > CurrentTime) {
            CurrentTime = nextSimulationTime;
        } else {
            CurrentTime += 1ms;
        }
    }

    return CreateOk();
}

[[nodiscard]] Result DoSimulation()
{
    StartPerformanceMeasurement();

    SimulationThreadId = std::this_thread::get_id();

    Result result = DoSimulationLoop();

    StopPerformanceMeasurement();

    return result;
}

void StopSimulationThread()
{
    StopSimulationThreadFlag = true;

    if (SimulationThreadId == std::this_thread::get_id()) {
        // It's called from inside the simulation thread. That won't work. So let the next
        // simulation thread starter join this thread
        return;
    }

    if (SimulationThread.joinable()) {
        SimulationThread.join();
    }

    SimulationThread = {};
    SimulationThreadId = {};
}

void StartSimulationThread()
{
    StopSimulationThread();

    StopSimulationThreadFlag = false;
    SimulationThread = std::thread(DoSimulation);
}

[[nodiscard]] Result StartOrPauseSimulation()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {
    case SimulationState::Running:
        LogInfo("Pausing ...");

        StopSimulationThread();
        CheckResult(Server->Pause(CurrentTime));
        State = SimulationState::Paused;

        LogInfo("Paused.");
        break;
    case SimulationState::Stopped:
        LogInfo("Starting ...");

        CurrentTime = 0s;
        CheckResult(Server->Start(CurrentTime));
        State = SimulationState::Running;
        StartSimulationThread();

        LogInfo("Started.");
        break;
    case SimulationState::Paused:
        LogInfo("Continuing ...");

        CheckResult(Server->Continue(CurrentTime));
        State = SimulationState::Running;
        StartSimulationThread();

        LogInfo("Continued.");
        break;
    default:
        LogError("Could not start or pause in state {}.", state);
        break;
    }

    return CreateOk();
}

void OnSimulationStarted()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {  // NOLINT(clang-diagnostic-switch-enum)
    case SimulationState::Stopped:
        CurrentTime = 0s;
        if (!IsOk(Server->Start(CurrentTime))) {
            LogError("Could not start.");
            return;
        }

        State = SimulationState::Running;
        StartSimulationThread();
        break;
    case SimulationState::Paused:
        if (!IsOk(Server->Continue(CurrentTime))) {
            LogError("Could not continue.");
            return;
        }

        State = SimulationState::Running;
        StartSimulationThread();
        break;
    default:
        // Ignored
        break;
    }
}

[[nodiscard]] Result StopSimulation()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {  // NOLINT(clang-diagnostic-switch-enum)
    case SimulationState::Stopped:
        break;
    case SimulationState::Running:
        LogInfo("Stopping ...");

        StopSimulationThread();
        CheckResult(Server->Stop(CurrentTime));
        State = SimulationState::Stopped;

        LogInfo("Stopped.");
        break;
    case SimulationState::Paused:
        LogInfo("Stopping ...");

        CheckResult(Server->Stop(CurrentTime));
        State = SimulationState::Stopped;

        LogInfo("Stopped.");
        break;
    default:
        LogError("Could not stop in state {}.", state);
        break;
    }

    return CreateOk();
}

void OnSimulationStopped()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {  // NOLINT(clang-diagnostic-switch-enum)
    case SimulationState::Running:
        StopSimulationThread();
        if (!IsOk(Server->Stop(CurrentTime))) {
            LogError("Could not stop.");
        }

        State = SimulationState::Stopped;
        break;
    case SimulationState::Paused:
        if (!IsOk(Server->Stop(CurrentTime))) {
            LogError("Could not stop.");
        }

        State = SimulationState::Stopped;
        break;
    default:
        // Ignored
        break;
    }
}

void OnSimulationPaused()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {  // NOLINT(clang-diagnostic-switch-enum, readability-trivial-switch)
    case SimulationState::Running:
        if (!IsOk(Server->Pause(CurrentTime))) {
            LogError("Could not pause.");
        }

        StopSimulationThread();
        State = SimulationState::Paused;
        break;
    default:
        // Ignored
        break;
    }
}

[[nodiscard]] Result TerminateSimulation()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {  // NOLINT(clang-diagnostic-switch-enum)
    case SimulationState::Terminated:
        break;
    case SimulationState::Paused:
    case SimulationState::Stopped:
    case SimulationState::Running:
        LogInfo("Terminating ...");

        StopSimulationThread();
        CheckResult(Server->Terminate(CurrentTime));
        State = SimulationState::Terminated;

        LogInfo("Terminated.");
        break;
    default:
        LogError("Could not terminate in state {}.", state);
        break;
    }

    return CreateOk();
}

void OnSimulationTerminated()
{
    std::scoped_lock lock(LockState);

    SimulationState state = State;
    switch (state) {  // NOLINT(clang-diagnostic-switch-enum)
    case SimulationState::Paused:
    case SimulationState::Stopped:
    case SimulationState::Running:
        if (!IsOk(Server->Terminate(CurrentTime))) {
            LogError("Could not terminate.");
        }

        StopSimulationThread();
        State = SimulationState::Terminated;
        break;
    default:
        // Ignored
        break;
    }
}

void OnSimulationStartedCallback([[maybe_unused]] SimulationTime simulationTime)
{
    LogInfo("Received simulation started event.");
    std::thread(OnSimulationStarted).detach();
}

void OnSimulationStoppedCallback([[maybe_unused]] SimulationTime simulationTime)
{
    LogInfo("Received simulation stopped event.");
    std::thread(OnSimulationStopped).detach();
}

void OnSimulationPausedCallback([[maybe_unused]] SimulationTime simulationTime)
{
    LogInfo("Received simulation paused event.");
    std::thread(OnSimulationPaused).detach();
}

void OnSimulationContinuedCallback([[maybe_unused]] SimulationTime simulationTime)
{
    LogInfo("Received simulation continued event.");
    std::thread(OnSimulationStarted).detach();
}

void OnSimulationTerminatedCallback([[maybe_unused]] SimulationTime simulationTime,
                                    [[maybe_unused]] TerminateReason terminateReason)
{
    LogInfo("Received simulation terminated event.");
    std::thread(OnSimulationTerminated).detach();
}

void OnIncomingSignalChanged([[maybe_unused]] SimulationTime simulationTime,
                             const IoSignal& signal,
                             uint32_t length,
                             const void* value)
{
    LogIoData(IoDataToString(signal, length, value));
}

void OnCanMessageContainerReceived([[maybe_unused]] SimulationTime simulationTime,
                                   [[maybe_unused]] const CanController& controller,
                                   const CanMessageContainer& messageContainer)
{
    LogCanMessage(format_as(messageContainer));
}

void OnEthMessageContainerReceived([[maybe_unused]] SimulationTime simulationTime,
                                   [[maybe_unused]] const EthController& controller,
                                   const EthMessageContainer& messageContainer)
{
    LogEthMessage(format_as(messageContainer));
}

void OnLinMessageContainerReceived([[maybe_unused]] SimulationTime simulationTime,
                                   [[maybe_unused]] const LinController& controller,
                                   const LinMessageContainer& messageContainer)
{
    LogLinMessage(format_as(messageContainer));
}

void OnFrMessageContainerReceived([[maybe_unused]] SimulationTime simulationTime,
                                  [[maybe_unused]] const FrController& controller,
                                  const FrMessageContainer& messageContainer)
{
    LogFrMessage(format_as(messageContainer));
}

[[nodiscard]] Result LoadSimulation(bool isClientOptional, const std::string& name)
{
    LogInfo("Loading ...");

    if (State != SimulationState::Unloaded) {
        LogError("Could not load in state {}.", State);
        return CreateOk();
    }

    CoSimServerConfig config{};
    config.serverName = name;
    config.listenAddresses = {"127.0.0.1"};
    config.isClientOptional = isClientOptional;
    config.stepSize = 1ms;
    config.startPortMapper = true;
    config.simulationStartedCallback = OnSimulationStartedCallback;
    config.simulationStoppedCallback = OnSimulationStoppedCallback;
    config.simulationPausedCallback = OnSimulationPausedCallback;
    config.simulationContinuedCallback = OnSimulationContinuedCallback;
    config.simulationTerminatedCallback = OnSimulationTerminatedCallback;
    config.canMessageContainerReceivedCallback = OnCanMessageContainerReceived;
    config.ethMessageContainerReceivedCallback = OnEthMessageContainerReceived;
    config.linMessageContainerReceivedCallback = OnLinMessageContainerReceived;
    config.frMessageContainerReceivedCallback = OnFrMessageContainerReceived;
    config.incomingSignalChangedCallback = OnIncomingSignalChanged;
    config.canControllers = CreateCanControllers(2);
    config.ethControllers = CreateEthControllers(2);
    config.linControllers = CreateLinControllers(2);
    config.frControllers = CreateFrControllers(2);
    config.incomingSignals = CreateSignals(2);
    config.outgoingSignals = CreateSignals(2);

    Server = std::make_unique<ServerWrapper>();
    CheckResult(Server->Load(config));

    State = SimulationState::Stopped;

    Server->StartBackgroundThread();

    LogInfo("Loaded.");
    return CreateOk();
}

void UnloadSimulation()
{
    LogInfo("Unloading ...");

    StopSimulationThread();
    Server.reset();

    State = SimulationState::Unloaded;

    LogInfo("Unloaded.");
}

[[nodiscard]] Result HostServer(bool isClientOptional, const std::string& name)
{
    CheckResult(LoadSimulation(isClientOptional, name));

    while (true) {
        switch (GetChar()) {
        case CTRL('c'):  // NOLINT(bugprone-signed-bitwise)
            return CreateOk();
        case 'l':
            CheckResult(LoadSimulation(isClientOptional, name));
            break;
        case 'u':
            UnloadSimulation();
            break;
        case 's':
        case 'p':
        case 'k':
        case ' ':
            CheckResult(StartOrPauseSimulation());
            break;
        case 't':
            CheckResult(StopSimulation());
            break;
        case CTRL('t'):  // NOLINT(bugprone-signed-bitwise)
            CheckResult(TerminateSimulation());
            break;
        case '1':
            SwitchSendingIoSignals();
            break;
        case '2':
            SwitchSendingCanMessages();
            break;
        case '3':
            SwitchSendingEthMessages();
            break;
        case '4':
            SwitchSendingLinMessages();
            break;
        case '5':
            SwitchSendingFrMessages();
            break;
        case '9':
            SwitchPrintingStepsPerSecond();
            break;
        default:
            LogError("Unknown key.");
            break;
        }
    }
}

}  // namespace

int main(int argc, char** argv)
{
    InitializeOutput();

    std::string name = "CoSimTest";
    bool isClientOptional = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--name") == 0) {
            if (++i < argc) {
                name = argv[i];
            } else {
                LogError("No name specified.");
                return 1;
            }
        }

        if (strcmp(argv[i], "--client-optional") == 0) {
            isClientOptional = true;
        }
    }

    Result result = HostServer(isClientOptional, name);

    UnloadSimulation();

    return IsOk(result) ? 0 : 1;
}
