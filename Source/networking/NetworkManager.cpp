// #include "NetworkManager.h"

// #include "axmol.h"

// USING_NS_AX;

// NetworkManager&
// NetworkManager::getInstance()
// {
//     static NetworkManager instance;

//     return instance;
// }

// NetworkManager::NetworkManager()
// {
// }

// void NetworkManager::connect(
//     const std::string& uri
// )
// {
//     AXLOG(
//         "Connecting to: %s",
//         uri.c_str()
//     );
// }

// void NetworkManager::sendMessage(
//     const std::string& message
// )
// {
//     AXLOG(
//         "Sending message: %s",
//         message.c_str()
//     );
// }


#ifndef GLint
typedef int GLint;
#endif
#include "NetworkManager.h"

USING_NS_AX;
//what it does: creates a singleton instance of the network manager
NetworkManager&
NetworkManager::getInstance()
{
    static NetworkManager instance;

    return instance;
}

NetworkManager::NetworkManager()
{
    socket = nullptr;
    onMessageReceived = nullptr;
    hasTriedAlternative = false;
}

void NetworkManager::connect(
    const std::string& uri
)
{
    lastUri = uri;
    hasTriedAlternative = false;

    socket = new ax::network::WebSocket();

    socket->open(
        this,
        uri
    );

    AXLOG(
        "Connecting to %s",
        uri.c_str()
    );
}

void NetworkManager::disconnect()
{
    if (socket)
    {
        socket->close();
        auto ws = socket;
        ax::Director::getInstance()->getScheduler()->performFunctionInCocosThread([ws]() {
            delete ws;
        });
        socket = nullptr;
    }
}

void NetworkManager::sendMessage(
    const std::string& message
)
{
    if (socket)
    {
        socket->send(message);

        AXLOG(
            "Sent: %s",
            message.c_str()
        );
    }
}

void NetworkManager::onOpen(
    ax::network::WebSocket* ws
)
{
    AXLOG(
        "WebSocket Connected"
    );
}

void NetworkManager::onMessage(
    ax::network::WebSocket* ws,
    const ax::network::WebSocket::Data& data
)
{
    std::string message(
        data.bytes,
        data.len
    );

    AXLOG(
        "Received: %s",
        message.c_str()
    );
    
    if (onMessageReceived)
    {
        ax::Director::getInstance()->getScheduler()->performFunctionInCocosThread([this, message]() {
            if (onMessageReceived)
            {
                onMessageReceived(message);
            }
        });
    }
}

void NetworkManager::onClose(
    ax::network::WebSocket* ws
)
{
    AXLOG(
        "WebSocket Closed"
    );
}

void NetworkManager::onError(
    ax::network::WebSocket* ws,
    const ax::network::WebSocket::ErrorCode& error
)
{
    AXLOG(
        "WebSocket Error"
    );

    if (!hasTriedAlternative)
    {
        std::string altUri = lastUri;
        bool found = false;

        size_t pos = altUri.find("10.0.2.2");
        if (pos != std::string::npos)
        {
            altUri.replace(pos, 8, "127.0.0.1");
            found = true;
        }
        else
        {
            pos = altUri.find("127.0.0.1");
            if (pos != std::string::npos)
            {
                altUri.replace(pos, 9, "10.0.2.2");
                found = true;
            }
        }

        if (found)
        {
            hasTriedAlternative = true;
            AXLOG("Connection failed. Retrying with alternative URI: %s", altUri.c_str());

            disconnect();

            socket = new ax::network::WebSocket();
            socket->open(this, altUri);
        }
    }
}