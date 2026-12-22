#include <mod/amlmod.h>

#include "Localization.h"
#include "Log.h"
#include "menuSZK/mszk.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <vector>

namespace
{
    struct GameText
    {
        std::string key;
        std::string gxtKey;                 // "GVX<i>" (o jogo aceita ate 7 letras)
        std::vector<unsigned short> wide;
    };

    std::deque<GameText> s_gameTexts; // deque: os ponteiros continuam validos
}

std::string Localization::Get(const std::string& key)
{
    if (key.empty() || !menuSZK) return key;
    return menuSZK->GetLocalizationText("giroflex." + key);
}

std::string Localization::Get(const std::string& key, int num1, int num2)
{
    std::string text = Get(key);
    size_t pos;
    int used = 0;
    while ((pos = text.find("~1~")) != std::string::npos)
        text.replace(pos, 3, std::to_string(used++ == 0 ? num1 : num2));
    return text;
}

const char* Localization::GameTextKey(const std::string& key)
{
    for (auto& t : s_gameTexts)
        if (t.key == key) return t.gxtKey.c_str();

    s_gameTexts.push_back({ key, "GVX" + std::to_string(s_gameTexts.size()), {} });
    return s_gameTexts.back().gxtKey.c_str();
}

DECL_HOOK(unsigned short*, CText_Get, void* self, const char* key)
{
    if (key && strncmp(key, "GVX", 3) == 0)
    {
        const size_t index = (size_t)atoi(key + 3);
        if (index < s_gameTexts.size())
        {
            auto& entry = s_gameTexts[index];

            // o jogo recebe o texto com ~1~ (ele mesmo troca pelos numeros)
            const std::string text = Localization::Get(entry.key);
            std::vector<unsigned short> wide;
            for (unsigned char c : text) wide.push_back(c);
            wide.push_back(0);

            if (entry.wide != wide) entry.wide = wide;
            return entry.wide.data();
        }
    }
    return CText_Get(self, key);
}

void Localization::InstallHook(void* hGTASA)
{
    uintptr_t addr = aml->GetSym(hGTASA, "_ZN5CText3GetEPKc");
    if (addr) HOOK(CText_Get, addr);
    else Log::Level(LOG_LEVEL::LOG_BOTH) << "Localization: CText::Get not found" << std::endl;
}
