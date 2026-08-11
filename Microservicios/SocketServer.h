/**
 * @file SocketServer.h
 * @brief Servidor TCP purista basado en la API Winsock2 de Windows.
 * @details Esta clase encapsula la creación, gestión y escucha de un servidor de Sockets TCP en Windows. Permite iniciar y detener el servidor de manera sencilla.
 * @author Luis Zambrano Gahón
 * @date Lunes 10/ago/2026
 * @version 1.0.0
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

    /**
     * @brief Inicializa la DLL de Winsock en Windows.
     * @return true si WSAStartup tuvo éxito, false en caso contrario.
     */
    bool initWinsock();

public:
    /**
     * @brief Constructor de la clase SocketServer.
     * @param[in] port Puerto TCP donde escuchará el servidor (ej. 8081).
     */
    explicit SocketServer(int port);

    /**
     * @brief Destructor de la clase, liquida los sockets y cierra Winsock.
     */
    ~SocketServer();

    /**
     * @brief Configura el socket, aplica bind() y lo pone en modo listen().
     * @return true si el servidor arrancó correctamente.
     */
    bool start();

    /**
     * @brief Detiene el servidor y cierra el socket principal.
     */
    void stop();
};

#endif // SOCKET_SERVER_H
