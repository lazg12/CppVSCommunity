/**
 * @file HttpRequest.h
 * @brief Estructura para representar una petición HTTP parseada.
 * @author Luis Zambrano Gahón
 * @date 2026-08-11
 * @version 1.4.0
 */

#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <string>

struct HttpRequest {
    std::string method; // GET, POST, PUT, DELETE
    std::string path;   // /api/v1/usuarios, /health, etc.
    std::string body;   // Cuerpo de la petición (JSON)
};

#endif // HTTP_REQUEST_H