#pragma once

#include <string>

// Textos do mod em mods/data/localization/giroflexVSL/<idioma>.ini, traduzidos pelo menuSZK_v2
// (mesmo esquema do mod Policia). No codigo os textos sao sempre pela chave: "close", "add"...
namespace Localization
{
	std::string Get(const std::string& key);                       // [giroflex] <key>
	std::string Get(const std::string& key, int num1, int num2);   // ~1~ vira num1, num2

	// textos desenhados pelo jogo: chave GXT temporaria, resolvida pelo hook do CText::Get
	const char* GameTextKey(const std::string& key);
	void InstallHook(void* hGTASA);
}
