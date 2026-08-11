/**
 * @file Logger.h
 * @brief Modulo de logging con soporte de colores en consola usando Win32 API.
 * @author Luis Zambrano Gahón
 * @date Martes 11/ago/2026
 * @version 1.2.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

#ifndef LOGGER_H
#define LOGGER_H

 // Evita colisiones entre windows.h y Winsock2
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <string>
#include <windows.h>


/**
 * @enum LogLevel
 * @brief Define los niveles de severidad e intensidad de los mensajes.
 */
enum class LogLevel {
    INFO,
    SUCCESS,
    WARNING,
    ERR,
    FATAL,
    REQUEST
};

/**
 * @class Logger
 * @brief Clase utilitaria estatica para la impresion de mensajes coloreados.
 */
class Logger {
private:
    static void setColor(WORD color);
    static void resetColor();

public:
    /**
     * @brief Imprime un mensaje en la consola formateado con color segun su nivel.
     * @param[in] level Nivel de severidad del mensaje.
     * @param[in] message Contenido del mensaje a imprimir.
     */
    static void log(LogLevel level, const std::string& message);

    static void info(const std::string& message);
    static void success(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);
    static void fatal(const std::string& message);
    static void request(const std::string& message);
};

#endif // LOGGER_H
