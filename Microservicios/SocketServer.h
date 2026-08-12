/**
 * @file SocketServer.h
 * @brief Declaración de la clase SocketServer para el servidor TCP multicliente.
 * @author Luis Zambrano Gahón
 * @date 2026-08-11
 * @version 1.3.0
 * @copyright MIT License
 */

#ifndef SOCKET_SERVER_H
#define SOCKET_SERVER_H

#include <winsock2.h>
#include <ws2tcpip.h>

class SocketServer {
private:
    int port;
    SOCKET serverSocket;
    bool isRunning;

    bool initWinsock();
    static void handleClient(SOCKET clientSocket);

public:
    explicit SocketServer(int port = 8080);
    ~SocketServer();

    bool start();
    void stop();
};

#endif // SOCKET_SERVER_H