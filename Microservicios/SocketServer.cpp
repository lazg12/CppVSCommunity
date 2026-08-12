#include "SocketServer.h"
#include "Logger.h"
#include <iostream>
#include <thread>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

constexpr int BUFFER_SIZE = 1024;

SocketServer::SocketServer(int port)
    : port(port), serverSocket(INVALID_SOCKET), isRunning(false) {}

SocketServer::~SocketServer() {
    stop();
}

bool SocketServer::initWinsock() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        Logger::fatal("Error al inicializar Winsock.");
        return false;
    }
    return true;
}

void SocketServer::handleClient(SOCKET clientSocket) {
    char buffer[BUFFER_SIZE] = { 0 };
    int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);

    if (bytesReceived > 0) {
        std::string request(buffer);
        Logger::request("Peticion HTTP recibida en hilo [" + std::to_string(std::hash<std::thread::id>{}(std::this_thread::get_id())) + "]:\n" + request);

        std::string httpResponse =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Connection: close\r\n\r\n"
            "¡Servidor TCP Multicliente v1.3.0 activo!";

        send(clientSocket, httpResponse.c_str(), static_cast<int>(httpResponse.length()), 0);
        Logger::success("Respuesta HTTP 200 OK enviada.");
    }

    closesocket(clientSocket);
}

bool SocketServer::start() {
    if (!initWinsock()) return false;

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        Logger::fatal("Error al crear el socket del servidor.");
        stop();
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        Logger::fatal("Error en bind al puerto " + std::to_string(port));
        stop();
        return false;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        Logger::fatal("Error en listen.");
        stop();
        return false;
    }

    isRunning = true;
    Logger::info("Esperando conexiones concurrentes en http://localhost:" + std::to_string(port) + " ...");

    while (isRunning) {
        sockaddr_in clientAddr{};
        int clientSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientSize);

        if (clientSocket == INVALID_SOCKET) {
            if (isRunning) Logger::fatal("Error al aceptar conexion cliente.");
            continue;
        }

        // Cada cliente se atiende en su propio hilo sin bloquear al servidor
        std::thread clientThread(SocketServer::handleClient, clientSocket);
        clientThread.detach();
    }

    return true;
}

void SocketServer::stop() {
    if (serverSocket != INVALID_SOCKET) {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }
    WSACleanup();
    isRunning = false;
}