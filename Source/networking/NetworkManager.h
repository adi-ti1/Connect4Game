// #ifndef NETWORK_MANAGER_H
// #define NETWORK_MANAGER_H

// #include <string>

// class NetworkManager
// {
// public:

//     static NetworkManager&
//     getInstance();

//     void connect(
//         const std::string& uri
//     );

//     void sendMessage(
//         const std::string& message
//     );

// private:

//     NetworkManager();

// };

// #endif

#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#ifndef GLint
typedef int GLint;
#endif
#include "axmol.h"
#include "network/WebSocket.h"
#include <functional>

class NetworkManager :
    public ax::network::WebSocket::Delegate
{
public:

    std::function<void(
        const std::string&
    )> onMessageReceived;

    static NetworkManager&
    getInstance();

    void connect(
        const std::string& uri
    );

    void disconnect();

    void sendMessage(
        const std::string& message
    );

    virtual void onOpen(
        ax::network::WebSocket* ws
    ) override;

    virtual void onMessage(
        ax::network::WebSocket* ws,
        const ax::network::WebSocket::Data& data
    ) override;

    virtual void onClose(
        ax::network::WebSocket* ws
    ) override;

    virtual void onError(
        ax::network::WebSocket* ws,
        const ax::network::WebSocket::ErrorCode& error
    ) override;

private:

    NetworkManager();

    ax::network::WebSocket* socket;
    std::string lastUri;
    bool hasTriedAlternative;
};

#endif