#pragma once

#include <string>

// Aumenta o limite de coronas no .ini do fastman92 limit adjuster (as luzes sumiam com o padrao de 64)
class FastmanFix {
public:
    static constexpr int MinCoronas = 500;

    // true se o arquivo foi alterado (so vale depois de reiniciar o jogo)
    static bool Apply();

private:
    static std::string GetIniPath();
};
