#pragma once

// Faz, em C++, o que o GiroflexVSL.csa fazia a cada frame (32 e 64 bits).
namespace Driver
{
	void Init(void* hGTASA); // simbolos proprios
	void Process();          // chamar no onScriptProcess do menuSZK (opcodes liberados)
}
