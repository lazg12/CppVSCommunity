/**
 * @file SocketServer.cpp
 * @brief Implementación de SocketServer con integración del Router HTTP (v1.4.0).
 * @author Luis Zambrano Gahón
 * @date 2026-08-11
 * @version 1.4.0
 */


#include "Logger.h"
#include "Router.h"
#include "SocketServer.h"

#include <cstring>
#include <iostream>
#include <thread>


#pragma comment(lib, "ws2_32.lib")

constexpr int BUFFER_SIZE = 1024;

// Instancia única del enrutador para procesar peticiones
static Router router;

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
        std::string rawRequest(buffer);

        // El enrutador analiza la ruta y genera la respuesta HTTP/JSON
        std::string httpResponse = router.routeRequest(rawRequest);

        send(clientSocket, httpResponse.c_str(), static_cast<int>(httpResponse.length()), 0);
        Logger::success("Respuesta enviada correctamente.");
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
            if (isRunning) Logger::fatal("Error al aceptar conexión cliente.");
            continue;
        }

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