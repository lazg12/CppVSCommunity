/**
 * @file Router.cpp
 * @brief Implementación del parser HTTP y despachador de rutas.
 * @author Luis Zambrano Gahón
 * @date 2026-08-11
 * @version 1.4.0
 */


#include "Logger.h"
#include "Router.h"

#include <sstream>

Router::Router() {
    // Ruta por defecto: Estado del servicio
    addRoute("GET", "/", [](const HttpRequest&) {
        return buildHttpResponse(200, "OK", R"({"status":"active","version":"1.4.0","service":"ServicioUsuarios"})");
        });

    // Endpoint API: Listar Usuarios
    addRoute("GET", "/api/v1/usuarios", [](const HttpRequest&) {
        return buildHttpResponse(200, "OK", R"([{"id":1,"nombre":"Luis Zambrano","rol":"Admin"},{"id":2,"nombre":"Ana Lopez","rol":"User"}])");
        });
}

HttpRequest Router::parseRequest(const std::string& rawRequest) {
    HttpRequest req;
    std::istringstream stream(rawRequest);
    stream >> req.method >> req.path;
    return req;
}

std::string Router::buildHttpResponse(int statusCode, const std::string& statusMessage, const std::string& jsonBody) {
    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusMessage << "\r\n"
        << "Content-Type: application/json; charset=utf-8\r\n"
        << "Content-Length: " << jsonBody.length() << "\r\n"
        << "Access-Control-Allow-Origin: *\r\n"
        << "Connection: close\r\n\r\n"
        << jsonBody;
    return response.str();
}

void Router::addRoute(const std::string& method, const std::string& path, RouteHandler handler) {
    std::string key = method + " " + path;
    routes[key] = handler;
}

std::string Router::routeRequest(const std::string& rawRequest) {
    HttpRequest req = parseRequest(rawRequest);
    std::string key = req.method + " " + req.path;

    Logger::info("Procesando Endpoint: [" + req.method + "] " + req.path);

    if (routes.find(key) != routes.end()) {
        return routes[key](req);
    }

    // Respuesta 404 para rutas inexistentes
    return buildHttpResponse(404, "Not Found", R"({"error":"Endpoint no encontrado","code":404})");
}