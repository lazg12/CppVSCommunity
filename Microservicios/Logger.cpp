/**
 * @file Logger.cpp
 * @brief Implementacion del Logger con asignacion de atributos de color Win32.
 * @author Luis Zambrano Gahón
 * @date Martes 11/ago/2026
 * @version 1.2.0
 * @copyright Copyright (c) 2026 Luis Zambrano Gahón. All rights reserved. MIT.
 */

#include "Logger.h"

#include <iostream>



void Logger::setColor(WORD color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void Logger::resetColor() {
    // Restaurar a blanco grisáceo estándar (0x07)
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void Logger::log(LogLevel level, const std::string& message) {
    switch (level) {
    case LogLevel::INFO:
        setColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY); // Cyan
        std::cout << "[INFO] ";
        break;
    case LogLevel::SUCCESS:
        setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY); // Verde brillante
        std::cout << "[SUCCESS] ";
        break;
    case LogLevel::WARNING:
        setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY); // Amarillo
        std::cout << "[WARN] ";
        break;
    case LogLevel::ERR:
        setColor(FOREGROUND_RED | FOREGROUND_INTENSITY); // Rojo
        std::cerr << "[ERROR] ";
        break;
    case LogLevel::FATAL:
        setColor(BACKGROUND_RED | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY); // Fondo Rojo
        std::cerr << "[FATAL] ";
        break;
    case LogLevel::REQUEST:
        setColor(FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY); // Magenta
        std::cout << "[PETICION] ";
        break;
    }

    resetColor();
    if (level == LogLevel::ERR || level == LogLevel::FATAL) {
        std::cerr << message << std::endl;
    }
    else {
        std::cout << message << std::endl;
    }
}

void Logger::info(const std::string& message) { log(LogLevel::INFO, message); }
void Logger::success(const std::string& message) { log(LogLevel::SUCCESS, message); }
void Logger::warning(const std::string& message) { log(LogLevel::WARNING, message); }
void Logger::error(const std::string& message) { log(LogLevel::ERR, message); }
void Logger::fatal(const std::string& message) { log(LogLevel::FATAL, message); }
void Logger::request(const std::string& message) { log(LogLevel::REQUEST, message); }