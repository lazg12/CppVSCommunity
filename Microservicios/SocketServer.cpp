/**
 * @file SocketServer.cpp
 * @brief Implementacion de la clase SocketServer usando la API Winsock2.
 * @author Luis Zambrano Gahón
 * @date Martes 11/ago/2026
 * @version 1.2.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */


#include "Logger.h"
#include "SocketServer.h"

#include <iostream>

SocketServer::SocketServer(int port)
    : m_listenSocket(INVALID_SOCKET), m_port(port), m_isInitialized(false) {
    m_isInitialized = initWinsock();
}

SocketServer::~SocketServer() {
    stop();
    if (m_isInitialized) {
        WSACleanup();
    }
}

bool SocketServer::initWinsock() {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        Logger::fatal("Error al inicializar Winsock: " + std::to_string(result));
        return false;
    }
    return true;
}

bool SocketServer::start() {
    if (!m_isInitialized) {
        Logger::error("Winsock no se pudo inicializar previamente.");
        return false;
    }

    m_listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_listenSocket == INVALID_SOCKET) {
        Logger::error("Error al crear el socket: " + std::to_string(WSAGetLastError()));
        return false;
    }

    sockaddr_in serverAddr = {};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(m_port);

    if (bind(m_listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        Logger::error("Fallo la vinculacion (bind) en el puerto " + std::to_string(m_port) + ". Codigo: " + std::to_string(WSAGetLastError()));
        stop();
        return false;
    }

    if (listen(m_listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        Logger::error("Fallo la escucha (listen). Codigo: " + std::to_string(WSAGetLastError()));
        stop();
        return false;
    }

    Logger::success("Servidor escuchando exitosamente en el puerto " + std::to_string(m_port) + "...");
    return true;
}

void SocketServer::stop() {
    if (m_listenSocket != INVALID_SOCKET) {
        closesocket(m_listenSocket);
        m_listenSocket = INVALID_SOCKET;
        Logger::info("Socket del servidor cerrado correctamente.");
    }
}

SOCKET SocketServer::acceptClient() const {
    sockaddr_in clientAddr = {};
    int clientAddrSize = sizeof(clientAddr);

    SOCKET clientSocket = accept(m_listenSocket, (sockaddr*)&clientAddr, &clientAddrSize);

    if (clientSocket == INVALID_SOCKET) {
        Logger::error("Fallo al aceptar cliente: " + std::to_string(WSAGetLastError()));
        return INVALID_SOCKET;
    }

    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
    Logger::info("Cliente conectado desde IP: " + std::string(clientIP));

    return clientSocket;
}

std::string SocketServer::receiveData(SOCKET clientSocket) const {
    char buffer[1024] = {};
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        return std::string(buffer);
    }
    else if (bytesReceived == 0) {
        Logger::warning("El cliente cerro la conexion.");
    }
    else {
        Logger::error("Error al recibir datos. Codigo: " + std::to_string(WSAGetLastError()));
    }

    return "";
}

void SocketServer::sendData(SOCKET clientSocket, const std::string& message) const {
    int bytesSent = send(clientSocket, message.c_str(), static_cast<int>(message.length()), 0);
    if (bytesSent == SOCKET_ERROR) {
        Logger::error("Error al enviar respuesta. Codigo: " + std::to_string(WSAGetLastError()));
    }
}