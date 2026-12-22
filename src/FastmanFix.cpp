#include <mod/amlmod.h>

#include "FastmanFix.h"
#include "Log.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>

namespace
{
    // sem BOM, espacos e \r nas pontas
    std::string Trim(std::string text)
    {
        if (text.rfind("\xEF\xBB\xBF", 0) == 0) text.erase(0, 3);

        const size_t start = text.find_first_not_of(" \t\r");
        if (start == std::string::npos) return "";

        return text.substr(start, text.find_last_not_of(" \t\r") - start + 1);
    }

    std::string Lower(std::string text)
    {
        for (char& c : text) c = (char)std::tolower((unsigned char)c);
        return text;
    }

    // "Coronas = 64" -> true, value = "64"
    bool ReadCoronas(const std::string& line, std::string& value)
    {
        const size_t equals = line.find('=');
        if (equals == std::string::npos || Lower(Trim(line.substr(0, equals))) != "coronas") return false;

        value = Trim(line.substr(equals + 1));
        return true;
    }
}

std::string FastmanFix::GetIniPath()
{
    return std::string(aml->GetAndroidDataRootPath()) + "/files/fastman92limitAdjuster_GTASA.ini";
}

bool FastmanFix::Apply()
{
    const std::string path = GetIniPath();

    std::ifstream input(path, std::ios::binary);
    if (!input) return false; // sem fastman92, nada a fazer

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(input, line)) lines.push_back(line);
    if (input.bad()) return false;
    input.close();

    const std::string eol = (!lines.empty() && !lines[0].empty() && lines[0].back() == '\r') ? "\r" : "";

    bool inSection = false;
    int header = -1, commented = -1, active = -1;
    std::string activeValue;

    for (int i = 0; i < (int)lines.size(); i++)
    {
        const std::string text = Trim(lines[i]);
        if (text.empty()) continue;

        if (text[0] == '[')
        {
            inSection = Lower(text).rfind("[other limits]", 0) == 0;
            if (inSection) header = i;
            continue;
        }

        if (!inSection) continue;

        std::string value;
        if (text[0] == '#' || text[0] == ';')
        {
            if (ReadCoronas(Trim(text.substr(1)), value)) commented = i;
        }
        else if (ReadCoronas(text, value))
        {
            active = i;
            activeValue = value;
        }
    }

    const std::string fixedLine = "Coronas = " + std::to_string(MinCoronas) + eol;

    if (active >= 0)
    {
        // valor que nao e numero, ou ja grande o bastante: fica como esta
        char* end = nullptr;
        const long current = std::strtol(activeValue.c_str(), &end, 10);
        if (end == activeValue.c_str() || current >= MinCoronas) return false;

        lines[active] = fixedLine;
    }
    else if (commented >= 0) lines[commented] = fixedLine;
    else if (header >= 0) lines.insert(lines.begin() + header + 1, fixedLine);
    else
    {
        lines.push_back("[OTHER LIMITS]" + eol);
        lines.push_back(fixedLine);
    }

    // grava num temporario para nao perder o .ini se a escrita falhar
    const std::string tempPath = path + ".tmp";

    std::ofstream output(tempPath, std::ios::binary | std::ios::trunc);
    for (const auto& text : lines) output << text << '\n';
    output.close();

    if (!output || std::rename(tempPath.c_str(), path.c_str()) != 0)
    {
        std::remove(tempPath.c_str());
        Log::Level(LOG_LEVEL::LOG_BOTH) << "FastmanFix: could not write " << path << std::endl;
        return false;
    }

    Log::Level(LOG_LEVEL::LOG_BOTH) << "FastmanFix: Coronas = " << MinCoronas << " set in " << path << std::endl;
    return true;
}
