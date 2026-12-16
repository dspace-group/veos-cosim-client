// Copyright dSPACE SE & Co. KG. All rights reserved.

#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Channel.hpp"
#include "Logger.hpp"
#include "Result.hpp"
#include "Socket.hpp"

namespace DsVeosCoSim {

constexpr int32_t DefaultReadPacketSize = 1024;

class SocketChannelWriter final : public ChannelWriter {  // NOLINT(misc-use-internal-linkage)
  public:
    explicit SocketChannelWriter(SocketClient& client)
        : _client(client)
    {
    }

    ~SocketChannelWriter() noexcept override = default;

    SocketChannelWriter(const SocketChannelWriter&) = delete;
    SocketChannelWriter& operator=(const SocketChannelWriter&) = delete;

    SocketChannelWriter(SocketChannelWriter&&) = delete;
    SocketChannelWriter& operator=(SocketChannelWriter&&) = delete;

    [[nodiscard]] Result EndWrite() override
    {
        uint8_t* buffer = _writeBuffer.data();

        // Write header
        WriteScalarToBuffer(buffer, _writeIndex);

        CheckResult(Send(buffer, static_cast<size_t>(_writeIndex)));

        _writeIndex = HeaderSize;
        return CreateOk();
    }

  protected:
    [[nodiscard]] Result Send(const uint8_t* buffer, size_t size) override
    {
        return _client.Send(buffer, size);
    }

  private:
    SocketClient& _client;
};

class SocketChannelReader final : public ChannelReader {  // NOLINT(misc-use-internal-linkage)
  public:
    explicit SocketChannelReader(SocketClient& client)
        : _client(client)
    {
        _defaultSizeToRead = DefaultReadPacketSize;
    }

    ~SocketChannelReader() noexcept override = default;

    SocketChannelReader(const SocketChannelReader&) = delete;
    SocketChannelReader& operator=(const SocketChannelReader&) = delete;

    SocketChannelReader(SocketChannelReader&&) = delete;
    SocketChannelReader& operator=(SocketChannelReader&&) = delete;

    void EndRead() const override
    {
        if (_readIndex != _endFrameIndex) {
            // Runtime safety check that remains active in release builds
            throw std::runtime_error("Not all data has been read.");
        }
    }

  protected:
    [[nodiscard]] Result WaitForDataInternal(uint32_t timeoutInMilliseconds) override
    {
        return _client.WaitForData(timeoutInMilliseconds);
    }

    [[nodiscard]] Result Receive(void* destination, size_t size, size_t& receivedSize) override
    {
        return _client.Receive(destination, size, receivedSize);
    }

  private:
    SocketClient& _client;
};

class SocketChannel final : public Channel {  // NOLINT(misc-use-internal-linkage)
  public:
    explicit SocketChannel(SocketClient client)
        : _client(std::move(client))
        , _writer(_client)
        , _reader(_client)
    {
    }

    ~SocketChannel() noexcept override = default;

    SocketChannel(const SocketChannel&) = delete;
    SocketChannel& operator=(const SocketChannel&) = delete;

    SocketChannel(SocketChannel&&) = delete;
    SocketChannel& operator=(SocketChannel&&) = delete;

    [[nodiscard]] Result GetRemoteAddress(std::string& remoteAddress) const override
    {
        return _client.GetRemoteAddress(remoteAddress);
    }

    void Disconnect() override
    {
        _client.Disconnect();
    }

    [[nodiscard]] ChannelWriter& GetWriter() override
    {
        return _writer;
    }

    [[nodiscard]] ChannelReader& GetReader() override
    {
        return _reader;
    }

  private:
    SocketClient _client;

    SocketChannelWriter _writer;
    SocketChannelReader _reader;
};

class TcpChannelServer final : public ChannelServer {  // NOLINT(misc-use-internal-linkage)
  public:
    TcpChannelServer(std::vector<SocketListener> listeners,
                     uint16_t port,
                     TcpConnectionCheck checkConnection)
        : _listeners(std::move(listeners))
        , _port(port)
        , _checkConnection(std::move(checkConnection))
    {
    }

    ~TcpChannelServer() noexcept override = default;

    TcpChannelServer(const TcpChannelServer&) = delete;
    TcpChannelServer& operator=(const TcpChannelServer&) = delete;

    TcpChannelServer(TcpChannelServer&&) = delete;
    TcpChannelServer& operator=(TcpChannelServer&&) = delete;

    [[nodiscard]] uint16_t GetLocalPort() const override
    {
        return _port;
    }

    [[nodiscard]] Result TryAccept(std::unique_ptr<Channel>& channel) override
    {
        for (const SocketListener& listener : _listeners) {
            if (!listener.IsRunning()) {
                continue;
            }

            SocketClient client{};
            Result result = listener.TryAccept(client);
            if (IsOk(result)) {
                if (_checkConnection) {
                    std::string remoteAddress;
                    CheckResult(client.GetRemoteAddress(remoteAddress));
                    const auto ipAddress = remoteAddress.substr(0, remoteAddress.rfind(':'));
                    if (!_checkConnection(ipAddress)) {
                        LogWarning("Rejected TCP connection from {}.", remoteAddress);
                        continue;
                    }
                }

                channel = std::make_unique<SocketChannel>(std::move(client));
                return CreateOk();
            }

            if (!IsNotConnected(result)) {
                return result;
            }
        }

        return CreateNotConnected();
    }

  private:
    std::vector<SocketListener> _listeners;
    uint16_t _port{};
    TcpConnectionCheck _checkConnection;
};

#ifndef _WIN32

class LocalChannelServer final : public ChannelServer {
  public:
    explicit LocalChannelServer(SocketListener listener)
        : _listener(std::move(listener))
    {
    }

    ~LocalChannelServer() noexcept override = default;

    LocalChannelServer(const LocalChannelServer&) = delete;
    LocalChannelServer& operator=(const LocalChannelServer&) = delete;

    LocalChannelServer(LocalChannelServer&&) = delete;
    LocalChannelServer& operator=(LocalChannelServer&&) = delete;

    [[nodiscard]] uint16_t GetLocalPort() const override
    {
        return {};
    }

    [[nodiscard]] Result TryAccept(std::unique_ptr<Channel>& channel) override
    {
        SocketClient client;
        CheckResult(_listener.TryAccept(client));
        channel = std::make_unique<SocketChannel>(std::move(client));
        return CreateOk();
    }

  private:
    SocketListener _listener;
};

#endif

[[nodiscard]] Result TryConnectToTcpChannel(const std::string& remoteIpAddress,
                                            uint16_t remotePort,
                                            uint16_t localPort,
                                            uint32_t timeoutInMilliseconds,
                                            std::unique_ptr<Channel>& channel)
{
    CheckResult(StartupNetwork());

    SocketClient client{};
    CheckResult(SocketClient::TryConnect(remoteIpAddress,
                                         remotePort,
                                         localPort,
                                         timeoutInMilliseconds,
                                         client));
    channel = std::make_unique<SocketChannel>(std::move(client));
    return CreateOk();
}

[[nodiscard]] Result CreateTcpChannelServer(uint16_t port,
                                            const std::vector<std::string>& listenAddresses,
                                            std::unique_ptr<ChannelServer>& server,
                                            TcpConnectionCheck checkConnection)
{
    CheckResult(StartupNetwork());

    std::vector<SocketListener> listeners;
    for (const std::string& listenAddress : listenAddresses) {
        SocketListener listener;
        CheckResult(SocketListener::Create(listenAddress, port, listener));
        CheckResult(listener.GetLocalPort(port));
        listeners.push_back(std::move(listener));
    }

    // Without any listener, there is no port
    if (listeners.empty()) {
        port = 0;
    }

    server =
        std::make_unique<TcpChannelServer>(std::move(listeners), port, std::move(checkConnection));
    return CreateOk();
}

#ifndef _WIN32

[[nodiscard]] Result TryConnectToLocalChannel(const std::string& name,
                                              std::unique_ptr<Channel>& channel)
{
    CheckResult(StartupNetwork());

    if (!IsLocalSocketSupported()) {
        return CreateOk();
    }

    SocketClient client{};
    CheckResult(SocketClient::TryConnect(name, client));
    channel = std::make_unique<SocketChannel>(std::move(client));
    return CreateOk();
}

[[nodiscard]] Result CreateLocalChannelServer(const std::string& name,
                                              std::unique_ptr<ChannelServer>& server)
{
    CheckResult(StartupNetwork());

    if (!IsLocalSocketSupported()) {
        return CreateOk();
    }

    SocketListener listener;
    CheckResult(SocketListener::Create(name, listener));
    server = std::make_unique<LocalChannelServer>(std::move(listener));
    return CreateOk();
}

#endif

}  // namespace DsVeosCoSim
