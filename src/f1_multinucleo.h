// Formula One 05: the game side of the asynchronous VIF1/VU1/GIF worker (patches 0254-0258, F1 06's 0242-0250;
// odd/tasks/multinucleo.md T3). Header only and without the runtime, so scripts/pruebas/probar-multinucleo.sh tests the
// same rules src/f1_overrides.cpp runs.
//
// Only with the runtime's worker (PS2X_VIF1_ASINC=1, set by settings.ini's multinucleo option, on by default since T5,
// or by hand, which wins; ps2Vif1AsyncWorkerCreated): without it nothing is hooked.
//
// The race's frame end (static listing, multinucleo.md L5): sub_0012DDF0 picks sub_0012DC20 or sub_0012DD30, which wait
// for list N (sub_002CF8C8 -> sub_002CF830, spinning while *0x41C688 != 0), start PATH3 (sub_002CF900) and wait for the
// VBLANK (sub_002CFA70, WaitSema) or not (sub_002CFA98); then sub_002C9210 and sub_002CF338 start list N+1. That path
// builds frame N+1 while list N is drawn. The other frame loops (sub_00100730, sub_00129950, sub_0012B178,
// sub_00136070, sub_001E2980, sub_001E44E8, sub_002C8E78, sub_002C8FF0, sub_0013CEC0...) wait right after starting their
// list (no overlap) and run in the menus and loading screens, where the game also writes PMODE/DISPFB and reads D2.
//
// The gate (F1 06: ps2x::raceOnScreen() at the end of every frame; never true in F1 05): the worker is allowed while the
// frame ends through sub_0012DDF0 AND the player is driving (f1::controles::conduciendo, odd/notas/conduccion-f105.md:
// validated off in menus, loading, grid setup, pause and its menus, replay and its pause, disqualification notices and
// results). It is decided at the entry of sub_0012DDF0; any other frame loop (sub_002CF8C8 or sub_002CF338 called from
// anywhere but the race's frame end, except sub_002CF8C8 inside sub_002CFB20, the start of every list) closes it at once.
#pragma once

#include <cstdint>

namespace f1::multinucleo
{
    constexpr uint32_t kFinCarrera = 0x0012DDF0u;    // the race's frame end
    constexpr uint32_t kEsperaListas = 0x002CF8C8u;  // wait for list N (every frame loop calls it)
    constexpr uint32_t kEsperaBucle = 0x002CF830u;   // its spin on *0x41C688 (lists pending)
    constexpr uint32_t kLanzarLista = 0x002CF338u;   // start list N+1 (most frame loops call it)
    constexpr uint32_t kListasPendientes = 0x0041C688u; // decremented by the VIF1 handler sub_002CCD58 (MARK 0x1000)

    // ra at the entry of sub_002CF8C8 from sub_0012DC20 (jal 0x12dc98) and sub_0012DD30 (jal 0x12dd78), and of
    // sub_002CF338 from sub_0012DDF0 (jal 0x12ded0).
    constexpr uint32_t kRetornoEsperaDc20 = 0x0012DCA0u;
    constexpr uint32_t kRetornoEsperaDd30 = 0x0012DD80u;
    constexpr uint32_t kRetornoLanzarDdf0 = 0x0012DED8u;

    // PS2X_VIF1_ASINC as the runtime reads it (ps2_runtime.cpp): "1..." is on, anything else (or unset) off.
    inline bool activoTexto(const char *texto)
    {
        return texto != nullptr && texto[0] == '1';
    }

    // Whether the call of `funcion` (kEsperaListas or kLanzarLista) that returns to `retorno` belongs to the race's
    // frame end (sub_0012DDF0 and the two functions it picks).
    inline bool retornoDeCarrera(uint32_t funcion, uint32_t retorno)
    {
        if (funcion == kEsperaListas)
            return retorno == kRetornoEsperaDc20 || retorno == kRetornoEsperaDd30;
        if (funcion == kLanzarLista)
            return retorno == kRetornoLanzarDdf0;
        return false;
    }

    // ra at the entry of sub_002CF8C8 from sub_002CFB20 (jal 0x2cfb68), the start of any list (sub_002CF338 ->
    // sub_002D36A0 -> sub_002CFB20 waits for the lists before it): part of starting a list, not a frame loop (the
    // t3-asinc run of 2026-12-02 closed the gate there on every race frame, right before list N+1 started).
    constexpr uint32_t kRetornoEsperaInicio = 0x002CFB70u;

    // Whether a call of `funcion` (kEsperaListas or kLanzarLista) returning to `retorno` comes from a frame loop other
    // than the race's, so it closes the gate.
    inline bool cierra(uint32_t funcion, uint32_t retorno)
    {
        if (funcion == kEsperaListas && retorno == kRetornoEsperaInicio)
            return false;
        return !retornoDeCarrera(funcion, retorno);
    }

    // T5 (F1 06's patch 0246): the effective multinucleo option, read on every race frame end. The runtime's options
    // model when there is one (settings.ini, PS2X_VIF1_ASINC over it, and the PC GRAPHICS row live: `valor` is its
    // number, 0 or 1); without it, the variable as the runtime read it at start.
    inline bool opcionEncendida(bool hayModelo, float valor, const char *variable)
    {
        return hayModelo ? valor >= 0.5f : activoTexto(variable);
    }

    // The gate opens only with the hooks in place, the option on and the player driving: turning the option off closes
    // it at the next frame end of the race (Puerta::finDeCarrera).
    inline bool permiteTrabajador(bool ganchos, bool opcion, bool conduce)
    {
        return ganchos && opcion && conduce;
    }

    struct Puerta
    {
        bool abierta = false;
        uint64_t cambios = 0u;

        // Entry of sub_0012DDF0: open while the player is driving, closed otherwise. True = it changed.
        bool finDeCarrera(bool conduce) { return poner(conduce); }

        // sub_002CF8C8 / sub_002CF338 entered with return address `retorno`: closed when `cierra` (another frame loop).
        bool llamada(uint32_t funcion, uint32_t retorno)
        {
            return cierra(funcion, retorno) ? poner(false) : false;
        }

    private:
        bool poner(bool nueva)
        {
            if (nueva == abierta)
                return false;
            abierta = nueva;
            ++cambios;
            return true;
        }
    };
}
