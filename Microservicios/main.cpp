/**
 * @file main.cpp
 * @brief Punto de entrada principal para el microservicio ServicioUsuarios.
 * @author Luis Zambrano Gahón
 * @date Lunes 10/ago/2026
 * @version 1.1.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

#include "SocketServer.h"
#include <iostream>

int main() {
    const int PORT = 8081;

    std::cout << "==========================================" << std::endl;
    std::cout << "   Iniciando ServicioUsuarios (Winsock)   " << std::endl;
    std::cout << "==========================================" << std::endl;

    SocketServer server(PORT);

    if (!server.start()) {
        std::cerr << "[FATAL] No se pudo iniciar el servidor en el puerto " << PORT << std::endl;
        return 1;
    }

    std::cout << "[INFO] Esperando conexiones en http://localhost:8081 ..." << std::endl;

    // Bucle para aceptar 1 cliente de prueba
    SOCKET clientSocket = server.acceptClient();
    if (clientSocket != INVALID_SOCKET) {
        // Recibir mensaje
        std::string request = server.receiveData(clientSocket);
        std::cout << "\n[PETICION RECIBIDA]:\n" << request << std::endl;

        // Responder al cliente (Formato HTTP básico)
        std::string httpResponse =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Content-Length: 38\r\n"
            "Connection: close\r\n\r\n"
            "Servidor Microservicios C++ Responde OK!";

        server.sendData(clientSocket, httpResponse);

        // Cierra la conexión con el cliente
        closesocket(clientSocket);
    }

    server.stop();
    std::cout << "[INFO] Servidor finalizado con exito." << std::endl;
    return 0;
}