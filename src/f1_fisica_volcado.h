// Formula One 05: the player car's physics capture (F1_FISICA_VOLCAR=<dir>, a diagnostic, off by default; asked by
// F1 06's odd/tasks/manejo-f105.md L31 U1 as a byte-for-byte reference). Header only and without the runtime, so
// ps2xTest (ps2_f1_fisica_volcado_tests.cpp) tests the same code the game runs.
//
// The calls (Ghidra, project f105, read only): per frame, 0x19B428 calls 0x173268(car) for every car (the
// pointer-to-member at 0x459B60, non-virtual) and then 0x39CC78(world, *0x49ABE8 substeps); each substep ends with
// 0x399240(world + 0xF8 = the car list, first substep flag). 0x399240 integrates every car: with *0x48FACC == 0 and more
// than 3 cars it moves each 0xDB0-byte car to the scratchpad by DMA and does it inline; otherwise it calls 0x3ACEA8 (the
// same list and flag, no DMA). The drivers' input (0x18C668 -> 0x178440(driver), driver = *0x498DB4 + i * 0x328, for
// every driver) ends calling the car's method +0x38/+0x3C (vtable 0x42D620: 0x42D65C = 0x172668) with a0 = the car
// (*(driver + 0x30)) and a1 = the 8-byte input packet; that is the steering model's only call (ra 0x178CF8). The human's
// car is the one whose driver has its bit clear in *(*0x498C0C + 0x27F8) (set = computer driven: both 0x172668 and
// 0x178440 skip the human's input path when it is set).
//
// Every hooked function returns early when the runtime yields at a checkpoint; the rest runs from its resume addresses,
// dispatched without the hook unless those are hooked too, so every table entry of the function's range is hooked and
// the exit is the moment the code is back at the entry's ra with the entry's sp.
#pragma once

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>
#include <string>
#include <vector>

namespace f1::fisica
{
    enum : uint8_t
    {
        kIntegrador = 0, // 0x3ACEA8: all the cars' integration without DMA
        kPasoCoches = 1, // 0x399240: one substep of all the cars (DMA path inline, or 0x3ACEA8)
        kDireccion = 2,  // 0x172668: the steering model (car, input packet), once per frame from 0x178440
        kPorCuadro = 3,  // 0x173268: the per-frame car update, before the substeps
        kNumFunciones = 4
    };
    enum : uint8_t
    {
        kEntrada = 0,
        kSalida = 1
    };

    struct Funcion
    {
        uint32_t inicio; // the function
        uint32_t fin;    // its end (the generated sub_XXXXXXXX's "Address: a - b")
        const char *nombre;
    };

    inline constexpr Funcion kFunciones[kNumFunciones] = {
        {0x003ACEA8u, 0x003AF7C0u, "integrador"},
        {0x00399240u, 0x0039BC68u, "paso"},
        {0x00172668u, 0x00172CE8u, "direccion"},
        {0x00173268u, 0x001737D0u, "cuadro"},
    };

    constexpr uint32_t kRetornoEntradaJugador = 0x00178CF8u; // 0x178440's call to the car's method +0x3C
    constexpr uint32_t kSubpasos = 0x0049ABE8u;              // int: substeps per frame
    constexpr uint32_t kPaso = 0x0049ABECu;                  // float: the substep's time
    constexpr uint32_t kSinDma = 0x0048FACCu;                // 0x399240 uses 0x3ACEA8 when it is not 0
    constexpr uint32_t kConductores = 0x00498DB4u;           // pointer to the 0x328-byte drivers
    constexpr uint32_t kTamConductor = 0x328u;
    constexpr uint32_t kMaxConductores = 20u;                // the game asserts above index 0x13
    constexpr uint32_t kPartida = 0x00498C0Cu;               // pointer; +0x27F8 the computer-driven bits
    constexpr uint32_t kMascaraIA = 0x27F8u;
    constexpr uint32_t kCocheConductor = 0xC50u;             // car + 0xC50: its driver
    constexpr uint32_t kConductorCoche = 0x30u;              // driver + 0x30: its car

    constexpr uint32_t kRamJuego = 32u * 1024u * 1024u;
    constexpr uint32_t kSprBase = 0x70000000u;
    constexpr uint32_t kSprTam = 16u * 1024u;
    constexpr uint32_t kSprInicio = 0x70003000u; // the recorded scratchpad window (the world and track blocks)
    constexpr uint32_t kSprBytes = 0x100u;
    constexpr uint32_t kTamCoche = 0xDB0u;
    constexpr uint32_t kPaqueteBytes = 16u;
    constexpr uint32_t kCabecera = 0x40u;
    constexpr uint32_t kTamRegistro = kCabecera + kPaqueteBytes + kSprBytes + kTamCoche; // 0xF00
    constexpr uint16_t kVersion = 1u;

    constexpr uint32_t kPasosPorDefecto = 600u;
    constexpr uint32_t kPasosMaximo = 100000u;

    // F1_FISICA_PASOS: 1..100000 substeps, anything else the default 600.
    inline uint32_t pasos(const char *valor)
    {
        if (valor == nullptr || *valor == '\0')
            return kPasosPorDefecto;
        char *fin = nullptr;
        const long n = std::strtol(valor, &fin, 10);
        if (fin == valor || *fin != '\0' || n < 1 || n > static_cast<long>(kPasosMaximo))
            return kPasosPorDefecto;
        return static_cast<uint32_t>(n);
    }

    // F1_FISICA_DESDE: seconds since the program started before the capture may start (default 0).
    inline double desde(const char *valor)
    {
        if (valor == nullptr || *valor == '\0')
            return 0.0;
        char *fin = nullptr;
        const double s = std::strtod(valor, &fin);
        if (fin == valor || *fin != '\0' || !(s > 0.0))
            return 0.0;
        return s;
    }

    // n bytes of guest memory at dir: the scratchpad (0x70000000, 16 KB) or the 32 MB of RAM through any of its
    // segments (the top 3 bits dropped). Outside both, or past their end, out gets zeros and the result is false.
    inline bool copiarGuest(const uint8_t *rdram, const uint8_t *spr, uint32_t dir, uint32_t n, uint8_t *out)
    {
        if (dir >= kSprBase && dir < kSprBase + kSprTam)
        {
            const uint32_t o = dir - kSprBase;
            if (spr != nullptr && n <= kSprTam - o)
            {
                std::memcpy(out, spr + o, n);
                return true;
            }
        }
        else if (rdram != nullptr && (dir >> 29) != 3u) // 0x60000000-0x7FFFFFFF is not RAM
        {
            const uint32_t o = dir & 0x1FFFFFFFu;
            if (o < kRamJuego && n <= kRamJuego - o)
            {
                std::memcpy(out, rdram + o, n);
                return true;
            }
        }
        std::memset(out, 0, n);
        return false;
    }

    inline uint32_t leer32(const uint8_t *rdram, const uint8_t *spr, uint32_t dir)
    {
        uint8_t b[4];
        copiarGuest(rdram, spr, dir, 4u, b);
        uint32_t v = 0u;
        std::memcpy(&v, b, 4u);
        return v;
    }

    inline uint64_t leer64(const uint8_t *rdram, const uint8_t *spr, uint32_t dir)
    {
        uint8_t b[8];
        copiarGuest(rdram, spr, dir, 8u, b);
        uint64_t v = 0u;
        std::memcpy(&v, b, 8u);
        return v;
    }

    // The driver's index in the array at *0x498DB4 (0..19), as the game's (driver - base) / 0x328.
    inline std::optional<uint32_t> indiceConductor(uint32_t conductor, uint32_t base)
    {
        if (conductor < base || (conductor - base) % kTamConductor != 0u)
            return std::nullopt;
        const uint32_t i = (conductor - base) / kTamConductor;
        if (i >= kMaxConductores)
            return std::nullopt;
        return i;
    }

    // Bit i of *(*0x498C0C + 0x27F8): set for a computer-driven driver.
    inline bool esIA(uint64_t mascara, uint32_t indice)
    {
        return indice < 64u && ((mascara >> indice) & 1u) != 0u;
    }

    struct Registro
    {
        uint8_t funcion = 0;
        uint8_t fase = kEntrada;
        uint32_t secuencia = 0;     // record number in the file, from 0
        uint32_t llamada = 0;       // call number, the same in its entry and exit
        uint32_t subpasos = 0;      // 0x399240 entries recorded before this call's entry
        uint32_t cuadros = 0;       // player 0x173268 entries recorded before this call's entry
        uint32_t direccion = 0;     // the function
        uint32_t ra = 0, a0 = 0, a1 = 0, sp = 0; // at the entry
        uint32_t coche = 0;         // the player's car
        uint32_t nSubpasos = 0;     // *0x49ABE8 now
        uint32_t paso = 0;          // *0x49ABEC now (float bits)
        uint32_t sinDma = 0;        // *0x48FACC now
        uint32_t reanudaciones = 0; // exit: resumed parts run between the entry and the exit
        std::array<uint8_t, kPaqueteBytes> paquete{}; // 0x172668: 16 bytes at a1 (the 8-byte packet and 8 more)
    };

    inline void poner16(std::vector<uint8_t> &b, size_t o, uint16_t v)
    {
        std::memcpy(b.data() + o, &v, 2u);
    }

    inline void poner32(std::vector<uint8_t> &b, size_t o, uint32_t v)
    {
        std::memcpy(b.data() + o, &v, 4u);
    }

    // One fixed kTamRegistro-byte record (little endian; layout in formato()).
    inline std::vector<uint8_t> codificar(const Registro &r, const uint8_t *spr100, const uint8_t *coche)
    {
        std::vector<uint8_t> b(kTamRegistro, 0u);
        std::memcpy(b.data(), "F1FS", 4u);
        poner16(b, 0x04, kVersion);
        b[0x06] = r.funcion;
        b[0x07] = r.fase;
        poner32(b, 0x08, r.secuencia);
        poner32(b, 0x0C, r.llamada);
        poner32(b, 0x10, r.subpasos);
        poner32(b, 0x14, r.cuadros);
        poner32(b, 0x18, r.direccion);
        poner32(b, 0x1C, r.ra);
        poner32(b, 0x20, r.a0);
        poner32(b, 0x24, r.a1);
        poner32(b, 0x28, r.sp);
        poner32(b, 0x2C, r.coche);
        poner32(b, 0x30, r.nSubpasos);
        poner32(b, 0x34, r.paso);
        poner32(b, 0x38, r.sinDma);
        poner32(b, 0x3C, r.reanudaciones);
        std::memcpy(b.data() + kCabecera, r.paquete.data(), kPaqueteBytes);
        std::memcpy(b.data() + kCabecera + kPaqueteBytes, spr100, kSprBytes);
        std::memcpy(b.data() + kCabecera + kPaqueteBytes + kSprBytes, coche, kTamCoche);
        return b;
    }

    inline std::string hex32(uint32_t v)
    {
        char t[16];
        std::snprintf(t, sizeof(t), "0x%08X", v);
        return t;
    }

    inline std::string cabeceraLineas()
    {
        return "# secuencia\tfuncion\tfase\tllamada\tsubpasos_antes\tcuadros_antes\tra\ta0\ta1\tsp\t*0x49ABE8\t"
               "*0x49ABEC\t*0x48FACC\treanudaciones\tpaquete(16 bytes en a1)\n";
    }

    // The record as one line of lineas.txt.
    inline std::string lineaRegistro(const Registro &r)
    {
        float paso = 0.0f;
        std::memcpy(&paso, &r.paso, 4u);
        char f[32];
        std::snprintf(f, sizeof(f), "%g", static_cast<double>(paso));
        std::string paquete;
        for (const uint8_t c : r.paquete)
        {
            char h[4];
            std::snprintf(h, sizeof(h), "%02x", c);
            paquete += h;
        }
        const char *nombre = r.funcion < kNumFunciones ? kFunciones[r.funcion].nombre : "?";
        return std::to_string(r.secuencia) + '\t' + nombre + '\t' + (r.fase == kEntrada ? "entrada" : "salida") + '\t' +
               std::to_string(r.llamada) + '\t' + std::to_string(r.subpasos) + '\t' + std::to_string(r.cuadros) +
               '\t' + hex32(r.ra) + '\t' + hex32(r.a0) + '\t' + hex32(r.a1) + '\t' + hex32(r.sp) + '\t' +
               std::to_string(r.nSubpasos) + '\t' + f + '\t' + std::to_string(r.sinDma) + '\t' +
               std::to_string(r.reanudaciones) + '\t' + paquete + '\n';
    }

    inline std::string nombreRam(uint32_t subpaso)
    {
        char t[40];
        std::snprintf(t, sizeof(t), "ram-subpaso-%04u.bin", subpaso);
        return t;
    }

    // A call recorded at its entry whose exit has not been seen yet.
    struct Llamada
    {
        bool activa = false;
        uint32_t numero = 0, ra = 0, sp = 0, a0 = 0, a1 = 0;
        uint32_t subpasos = 0, cuadros = 0, reanudaciones = 0;
    };

    // What is recorded. Only the EE thread uses it.
    struct Captura
    {
        uint32_t pasos = kPasosPorDefecto;
        double desde = 0.0;
        uint32_t coche = 0;            // the player's car, 0 until found
        bool empezada = false;
        bool acabada = false;
        uint32_t subpasos = 0;         // 0x399240 entries recorded
        uint32_t subpasosAcabados = 0; // and exits
        uint32_t cuadros = 0;          // the player's 0x173268 entries recorded
        uint32_t llamadas = 0;         // calls recorded (entries)
        uint32_t secuencia = 0;        // records written (the caller numbers them)
        uint32_t salidasPerdidas = 0;  // a recorded call entered again before its exit was seen
        std::array<Llamada, kNumFunciones> pendientes{};

        // The entry of function k (a0, a1, ra, sp, t = seconds since the program started): true if it is recorded,
        // with pendientes[k] set. The capture starts at the player's first 0x173268 from `desde` on (a frame's start)
        // and records no new call once `pasos` substeps have returned. Calls of one function never nest here, so a new
        // entry of k (recorded or not: another car's) means a still pending call of k returned unseen: it is dropped
        // and counted in salidasPerdidas, and the resumed parts that follow are not taken as its.
        bool entrar(uint8_t k, uint32_t a0, uint32_t a1, uint32_t ra, uint32_t sp, double t)
        {
            if (k >= kNumFunciones)
                return false;
            if (pendientes[k].activa)
            {
                ++salidasPerdidas;
                pendientes[k].activa = false;
            }
            if (acabada || coche == 0u)
                return false;
            if ((k == kDireccion || k == kPorCuadro) && a0 != coche)
                return false;
            if (!empezada)
            {
                if (k != kPorCuadro || t < desde)
                    return false;
                empezada = true;
            }
            if (k == kPasoCoches && subpasos >= pasos)
                return false;
            Llamada &p = pendientes[k];
            p = Llamada{};
            p.activa = true;
            p.numero = llamadas++;
            p.ra = ra;
            p.sp = sp;
            p.a0 = a0;
            p.a1 = a1;
            p.subpasos = subpasos;
            p.cuadros = cuadros;
            if (k == kPasoCoches)
                ++subpasos;
            else if (k == kPorCuadro)
                ++cuadros;
            return true;
        }

        // A resumed part of function k ran (dispatched by one of its resume addresses).
        void reanudar(uint8_t k)
        {
            if (k < kNumFunciones && pendientes[k].activa)
                ++pendientes[k].reanudaciones;
        }

        // After the original returned with pc and sp: true if that is the recorded call's exit (back at its ra with
        // its sp); pendientes[k] then keeps its data with activa false.
        bool salir(uint8_t k, uint32_t pc, uint32_t sp)
        {
            if (k >= kNumFunciones)
                return false;
            Llamada &p = pendientes[k];
            if (!p.activa || pc != p.ra || sp != p.sp)
                return false;
            p.activa = false;
            if (k == kPasoCoches && ++subpasosAcabados >= pasos)
                acabada = true;
            return true;
        }

        // Right after a recorded 0x399240 entry: the RAM is dumped there once, at substep pasos / 2.
        bool ramAhora() const
        {
            return pendientes[kPasoCoches].activa && pendientes[kPasoCoches].subpasos == pasos / 2u &&
                   pendientes[kPasoCoches].reanudaciones == 0u && subpasos == pasos / 2u + 1u;
        }

        bool cerrable() const
        {
            if (!acabada)
                return false;
            for (const Llamada &p : pendientes)
                if (p.activa)
                    return false;
            return true;
        }
    };

    // FORMATO.txt, written next to the capture.
    inline std::string formato()
    {
        return "F1 05 player car physics capture (F1_FISICA_VOLCAR, src/f1_fisica_volcado.h)\n"
               "\n"
               "fisica.bin: records of 3840 bytes (0xF00), one after the other, no file header, little endian.\n"
               "Each call is recorded twice: at its entry (before the original runs) and at its exit (when the code\n"
               "is back at the entry's ra with the entry's sp, also when the call was resumed after a checkpoint).\n"
               "\n"
               "offset size  field\n"
               "0x000  4     magic \"F1FS\"\n"
               "0x004  2     version (1)\n"
               "0x006  1     function: 0 = 0x3ACEA8 integrator without DMA, 1 = 0x399240 one substep of all cars,\n"
               "             2 = 0x172668 steering model, 3 = 0x173268 per-frame car update\n"
               "0x007  1     phase: 0 = entry, 1 = exit\n"
               "0x008  4     sequence: record number in the file, from 0\n"
               "0x00C  4     call number (the same in a call's entry and exit records)\n"
               "0x010  4     0x399240 entries recorded before this call's entry (for a 0x399240 record: its substep\n"
               "             index from 0; for a 0x3ACEA8 record: its substep index + 1)\n"
               "0x014  4     player 0x173268 entries recorded before this call's entry (for a 0x173268 record: its\n"
               "             frame index from 0)\n"
               "0x018  4     function address\n"
               "0x01C  4     ra at the entry\n"
               "0x020  4     a0 at the entry (0x172668/0x173268: the car; 0x399240/0x3ACEA8: the car list, world+0xF8)\n"
               "0x024  4     a1 at the entry (0x172668: the input packet pointer; 0x399240/0x3ACEA8: 1 on the\n"
               "             frame's first substep)\n"
               "0x028  4     sp at the entry\n"
               "0x02C  4     the player's car address (the 0xDB0 bytes below are always this car)\n"
               "0x030  4     *0x49ABE8 (int, substeps per frame) when the record was taken\n"
               "0x034  4     *0x49ABEC (float bits, substep time) when the record was taken\n"
               "0x038  4     *0x48FACC (0x399240 calls 0x3ACEA8 instead of its DMA path when not 0, or with <= 3 cars)\n"
               "0x03C  4     exit records: resumed parts run between the entry and the exit (0 = ran in one go)\n"
               "0x040  16    0x172668: the 16 bytes at a1 (packet: s8 +0, s8 +1, s16 +2 steering, u32 +4 flags);\n"
               "             zeros for the other functions\n"
               "0x050  256   scratchpad 0x70003000..0x700030FF when the record was taken\n"
               "0x150  3504  the player's car object (0xDB0 bytes) when the record was taken\n"
               "\n"
               "lineas.txt: one tab separated line per record (same fields, without the memory blocks).\n"
               "ram-subpaso-NNNN.bin: the 32 MB of EE RAM (0x00000000..0x01FFFFFF) followed by the 16 KB scratchpad\n"
               "(0x70000000..0x70003FFF), taken right after the entry record of substep NNNN (0x399240 entry, before\n"
               "the original ran): the same moment as that record.\n"
               "resumen.txt: the player car identification, the callers and counts, and the capture's totals.\n";
    }
}
