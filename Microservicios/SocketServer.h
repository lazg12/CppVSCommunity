/**
 * @file SocketServer.h
 * @brief Servidor TCP purista basado en la API Winsock2 de Windows.
 * @author Luis Zambrano Gahón
 * @date Lunes 10/ago/2026
 * @version 1.1.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

#ifndef SOCKET_SERVER_H
#define SOCKET_SERVER_H

#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>


#pragma comment(lib, "Ws2_32.lib")

 /**
  * @class SocketServer
  * @brief Encapsula la creación, gestión y escucha de un servidor de Sockets TCP.
  * @note Requiere la librería Ws2_32.lib en Windows.
  */
class SocketServer {
private:
    SOCKET m_listenSocket;
    int m_port;
    bool m_isInitialized;

    bool initWinsock();

public:
    explicit SocketServer(int port);
    ~SocketServer();

    bool start();
    void stop();

    /**
     * @brief Espera y acepta una conexión entrante de un cliente TCP.
     * @return El socket correspondiente al cliente conectado.
     */
    SOCKET acceptClient() const;

    /**
     * @brief Recibe datos enviados por un cliente.
     * @param[in] clientSocket Socket del cliente conectado.
     * @return Cadena con el mensaje recibido.
     */
    std::string receiveData(SOCKET clientSocket) const;

    /**
     * @brief Envía un mensaje de texto a un cliente.
     * @param[in] clientSocket Socket del cliente destino.
     * @param[in] message Mensaje a enviar.
     */
    void sendData(SOCKET clientSocket, const std::string& message) const;
};

#endif // SOCKET_SERVER_H