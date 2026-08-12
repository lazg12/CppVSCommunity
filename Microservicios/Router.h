/**
 * @file Router.h
 * @brief Clase Enrutadora HTTP para mapear endpoints y generar respuestas JSON.
 * @author Luis Zambrano Gahón
 * @date 2026-08-11
 * @version 1.4.0
 */

#ifndef ROUTER_H
#define ROUTER_H

#include "HttpRequest.h"

#include <functional>
#include <string>
#include <unordered_map>

using RouteHandler = std::function<std::string(const HttpRequest&)>;

class Router {
private:
    std::unordered_map<std::string, RouteHandler> routes;

    static HttpRequest parseRequest(const std::string& rawRequest);
    static std::string buildHttpResponse(int statusCode, const std::string& statusMessage, const std::string& jsonBody);

public:
    Router();
    void addRoute(const std::string& method, const std::string& path, RouteHandler handler);
    std::string routeRequest(const std::string& rawRequest);
};

#endif // ROUTER_H
