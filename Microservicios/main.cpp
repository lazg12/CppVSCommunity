/**
 * @file main.cpp
 * @brief Punto de entrada principal con trazabilidad de logs por colores.
 * @author Luis Zambrano Gahón
 * @date Martes 11/ago/2026
 * @version 1.2.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

#include "Logger.h"
#include "SocketServer.h"

#include <iostream>



int main() {
    const int PORT = 8081;

    std::cout << "==========================================" << std::endl;
    std::cout << "   Iniciando ServicioUsuarios (Winsock)   " << std::endl;
    std::cout << "==========================================" << std::endl;

    SocketServer server(PORT);

    if (!server.start()) {
        Logger::fatal("No se pudo iniciar el servidor en el puerto " + std::to_string(PORT));
        return 1;
    }

    Logger::info("Esperando conexiones en http://localhost:8081 ...");

    SOCKET clientSocket = server.acceptClient();
    if (clientSocket != INVALID_SOCKET) {
        std::string request = server.receiveData(clientSocket);
        Logger::request("Peticion HTTP recibida:\n" + request);

        std::string httpResponse =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Content-Length: 38\r\n"
            "Connection: close\r\n\r\n"
            "Servidor Microservicios C++ Responde OK!";

        server.sendData(clientSocket, httpResponse);
        Logger::success("Respuesta HTTP 200 OK enviada con exito.");

        closesocket(clientSocket);
    }

    server.stop();
    Logger::info("Servidor finalizado con exito.");
    return 0;
}