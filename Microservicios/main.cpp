/**
 * @file main.cpp
 * @brief Punto de entrada principal para el microservicio ServicioUsuarios.
 * @author Luis Zambrano Gahón
 * @date Lunes 10/ago/2026
 * @version 1.0.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

#include "SocketServer.h"
#include <iostream>


int main() {
    const int PORT = 8081;

    std::cout << "==========================================" << std::endl;
    std::cout << "   Iniciando ServicioUsuarios (Winsock)   " << std::endl;
    std::cout << "==========================================" << std::endl;

    // Instanciar el servidor en el puerto 8081
    SocketServer server(PORT);

    // Iniciar la escucha
    if (!server.start()) {
        std::cerr << "[FATAL] No se pudo iniciar el servidor en el puerto " << PORT << std::endl;
        return 1;
    }

    std::cout << "\nPresiona ENTER para detener el servidor..." << std::endl;
    std::cin.get(); // Mantiene la consola abierta esperando una tecla

    // Detener el servidor limpia y explícitamente
    server.stop();

    std::cout << "[INFO] Servidor finalizado con exito." << std::endl;
    return 0;
}