/**
 * @file SocketServer.cpp
 * @brief Implementación de la clase SocketServer usando la API Winsock2.
 * @author Luis Zambrano Gahón
 * @date Lunes 10/ago/2026
 * @version 1.0.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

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
        std::cerr << "[ERROR] Error al inicializar Winsock: " << result << std::endl;
        return false;
    }
    return true;
}

bool SocketServer::start() {
    if (!m_isInitialized) {
        std::cerr << "[ERROR] Winsock no se pudo inicializar previamente." << std::endl;
        return false;
    }

    // 1. Crear el socket de escucha (IPv4, TCP, Protocolo IP predeterminado)
    m_listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_listenSocket == INVALID_SOCKET) {
        std::cerr << "[ERROR] Error al crear el socket: " << WSAGetLastError() << std::endl;
        return false;
    }

    // 2. Configurar la estructura de la dirección del servidor (IP y Puerto)
    sockaddr_in serverAddr = {}; // Inicializa a cero todos los campos de la estructura
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Escuchar en cualquier interfaz de red local
    serverAddr.sin_port = htons(m_port);      // Convertir el puerto al orden de bytes de la red (Network Byte Order)

    // 3. Vincular (bind) el socket al puerto
    if (bind(m_listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "[ERROR] Falló la vinculación (bind) en el puerto " << m_port
            << ". Código: " << WSAGetLastError() << std::endl;
        stop();
        return false;
    }

    // 4. Poner el socket en modo de escucha (listen)
    if (listen(m_listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "[ERROR] Falló la escucha (listen). Código: " << WSAGetLastError() << std::endl;
        stop();
        return false;
    }

    std::cout << "[INFO] Servidor escuchando exitosamente en el puerto " << m_port << "..." << std::endl;
    return true;
}

void SocketServer::stop() {
    if (m_listenSocket != INVALID_SOCKET) {
        closesocket(m_listenSocket);
        m_listenSocket = INVALID_SOCKET;
        std::cout << "[INFO] Socket del servidor cerrado correctamente." << std::endl;
    }
}


SOCKET SocketServer::acceptClient() const {
    sockaddr_in clientAddr = {};
    int clientAddrSize = sizeof(clientAddr);

    // Queda a la espera bloqueante hasta que un cliente se conecte
    SOCKET clientSocket = accept(m_listenSocket, (sockaddr*)&clientAddr, &clientAddrSize);

    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "[ERROR] Fallo al aceptar cliente: " << WSAGetLastError() << std::endl;
        return INVALID_SOCKET;
    }

    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
    std::cout << "[INFO] Cliente conectado desde IP: " << clientIP << std::endl;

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
        std::cout << "[INFO] El cliente cerró la conexión." << std::endl;
    }
    else {
        std::cerr << "[ERROR] Error al recibir datos. Código: " << WSAGetLastError() << std::endl;
    }

    return "";
}

void SocketServer::sendData(SOCKET clientSocket, const std::string& message) const {
    int bytesSent = send(clientSocket, message.c_str(), static_cast<int>(message.length()), 0);
    if (bytesSent == SOCKET_ERROR) {
        std::cerr << "[ERROR] Error al enviar respuesta. Código: " << WSAGetLastError() << std::endl;
    }
}