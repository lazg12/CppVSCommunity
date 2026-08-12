/**
 * @file main.cpp
 * @brief Punto de entrada principal para la v1.3.0 multicliente.
 * @author Luis Zambrano Gahón
 * @date 2026-08-11
 * @version 1.3.0
 */


#include "Logger.h"
#include "SocketServer.h"

#include <iostream>

int main() {
    constexpr int PORT = 8081;

    std::cout << "==========================================" << std::endl;
    std::cout << "   Iniciando ServicioUsuarios (Winsock)   " << std::endl;
    std::cout << "==========================================" << std::endl;

    SocketServer server(PORT);

    if (!server.start()) {
        Logger::fatal("No se pudo iniciar el servidor en el puerto " + std::to_string(PORT));
        return 1;
    }

    return 0;
}