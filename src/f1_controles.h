// Formula One 05: the pure part of the PC controls (odd/tasks/controles-pc.md T3, S2): remapping the driving buttons
// with their pressure, choosing a button by pressing it (with F1 06's conflict rule), the wait for that button and the
// "driving" gate. Header only and with no runtime dependency (only <cstdint>), so scripts/probar-controles.sh tests the
// same code the game runs.
//
// Ported from F1 06 (its src/f1_overrides.cpp, block F1CONTROLES-PURO-INICIO/-FIN; read-only copy in
// logs/f106-ref/controles-cpp-3320-3900.cpp) with the same behaviour. Differences: the actions and their game buttons
// are one table (kAccion) instead of kBotonDelJuego plus separate names; F1 06's driving gate (Conduccion/activa,
// with F1 06's addresses and HUD notices) is replaced by conduciendo(), F1 05's gate (odd/notas/conduccion-f105.md).
#pragma once

#include <cstdint>

namespace f1::controles
{
    // The DualShock 2 buttons an action can take; the number is the settings.ini value (boton_* keys) and the order
    // of F1 06's choices: cruz cuadrado circulo l1 r1 l2 r2 triangulo.
    enum Boton : int
    {
        kCruz,
        kCuadrado,
        kCirculo,
        kL1,
        kR1,
        kL2,
        kR2,
        kTriangulo,
        kBotones
    };
    constexpr const char *kNombreBoton[kBotones] = {"cruz", "cuadrado", "circulo", "l1",
                                                    "r1",   "l2",       "r2",      "triangulo"};

    // The actions (rows of CONTROLES PC, settings.ini boton_<clave>) and each one's button in the original game. The
    // camera goes last: it is not a driving action (kConduccion) and asentarCamara gives it a button.
    struct Accion
    {
        const char *clave;
        int botonDelJuego;
    };
    // F1 05's own buttons, controller configuration A/B of its controls screen (controles-pc.md L8,
    // Options/ControllerDualShock2.lua): X accelerate, square brake, R1 gear up, L1 gear down, R2 look back, triangle
    // change view. They differ from F1 06's (R2/L2 gears, R1 look back). ps2_options.cpp's boton_* defaults (patch
    // 0248) are the same.
    constexpr Accion kAccion[] = {
        {"acelerar", kCruz},     {"frenar", kCuadrado}, {"subir_marcha", kR1},
        {"bajar_marcha", kL1},   {"mirar_atras", kR2},  {"camara", kTriangulo},
    };
    constexpr int kAcciones = static_cast<int>(sizeof(kAccion) / sizeof(kAccion[0]));
    constexpr int kCamara = kAcciones - 1;
    constexpr int kConduccion = kAcciones - 1; // the ones before the camera
    static_assert(kAcciones == 6, "six actions, as F1 06");
    static_assert(kAccion[kCamara].clave[0] == 'c' && kAccion[kCamara].clave[1] == 'a' &&
                      kAccion[kCamara].clave[2] == 'm',
                  "the camera is the last action");

    struct BotonPad
    {
        uint8_t bit;     // of report byte 3, active low
        uint8_t presion; // pressure byte
    };
    constexpr BotonPad kBoton[kBotones] = {{6u, 14u}, {7u, 15u}, {5u, 13u}, {2u, 16u},
                                           {3u, 18u}, {0u, 17u}, {1u, 19u}, {4u, 12u}};

    inline bool eleccionValida(const int elegido[kAcciones])
    {
        for (int a = 0; a < kAcciones; ++a)
        {
            if (elegido[a] < 0 || elegido[a] >= kBotones)
                return false;
            for (int b = 0; b < a; ++b)
                if (elegido[b] == elegido[a])
                    return false;
        }
        return true;
    }

    inline bool esDelJuego(const int elegido[kAcciones])
    {
        for (int a = 0; a < kAcciones; ++a)
            if (elegido[a] != kAccion[a].botonDelJuego)
                return false;
        return true;
    }

    // Among the driving actions: the physical button freed by the one using button b (which is none of theirs in the
    // game): that action's game button or, if another uses it, that one's, and so on (the chain ends because they are
    // distinct). -1 if none uses b.
    inline int libreDe(const int elegido[kAcciones], int b)
    {
        int accion = -1;
        for (int a = 0; a < kConduccion; ++a)
            if (elegido[a] == b)
                accion = a;
        for (int paso = 0; accion >= 0 && paso < kConduccion; ++paso)
        {
            const int libre = kAccion[accion].botonDelJuego;
            accion = -1;
            for (int a = 0; a < kConduccion; ++a)
                if (elegido[a] == libre)
                    accion = a;
            if (accion < 0)
                return libre;
        }
        return -1;
    }

    // Settings without boton_camara: if the camera shares a button with a driving action (and those are valid and
    // distinct), it goes to its game button if free or else to the button freed by the action using it. Else nothing.
    inline void asentarCamara(int elegido[kAcciones])
    {
        for (int a = 0; a < kConduccion; ++a)
        {
            if (elegido[a] < 0 || elegido[a] >= kBotones)
                return;
            for (int b = 0; b < a; ++b)
                if (elegido[b] == elegido[a])
                    return;
        }
        bool choca = false;
        for (int a = 0; a < kConduccion; ++a)
            choca = choca || elegido[a] == elegido[kCamara];
        if (!choca)
            return;
        const int delJuego = kAccion[kCamara].botonDelJuego;
        const int libre = libreDe(elegido, delJuego);
        elegido[kCamara] = libre < 0 ? delJuego : libre;
    }

    // informe: the first 20 bytes of scePadRead's report. An invalid choice (outside 0-7 or two actions on one button)
    // changes nothing. It is a permutation: each action's game button gets the chosen physical one (its byte 3 bit and
    // its pressure byte, so the triggers give progressive throttle and brake on any action), and a physical button no
    // action has as its game button reads released if some action uses it.
    inline void reasignar(uint8_t *informe, const int elegido[kAcciones])
    {
        if (!eleccionValida(elegido) || esDelJuego(elegido))
            return;
        const uint8_t byte3 = informe[3];
        uint8_t presion[kBotones];
        for (int b = 0; b < kBotones; ++b)
            presion[b] = informe[kBoton[b].presion];
        uint8_t salida = byte3;
        for (int b = 0; b < kBotones; ++b)
        {
            int fuente = b; // -1: released
            bool delJuego = false;
            for (int a = 0; a < kAcciones; ++a)
                if (kAccion[a].botonDelJuego == b)
                {
                    fuente = elegido[a];
                    delJuego = true;
                }
            if (!delJuego)
                for (int a = 0; a < kAcciones; ++a)
                    if (elegido[a] == b)
                        fuente = -1;
            const uint8_t mascara = static_cast<uint8_t>(1u << kBoton[b].bit);
            const bool pulsado = fuente >= 0 && (byte3 & (1u << kBoton[fuente].bit)) == 0u;
            salida = static_cast<uint8_t>(pulsado ? (salida & ~mascara) : (salida | mascara));
            informe[kBoton[b].presion] = fuente >= 0 ? presion[fuente] : 0u;
        }
        informe[3] = salida;
    }

    // Choosing by pressing (F1 06's controles-en-pausa S6): button b goes to the action; if another had it, that one
    // goes back to its game button if free or else to the first free in kOrdenLibre (X, square, circle, triangle, L1,
    // R1, L2, R2). Returns the moved action, -1 if none (free button or its own) or -2 changing nothing: invalid
    // choice, action or button out of range, or the action or the moved one fixed by its environment variable (fija).
    constexpr int kOrdenLibre[kBotones] = {kCruz, kCuadrado, kCirculo, kTriangulo, kL1, kR1, kL2, kR2};
    inline int asignarPulsando(int elegido[kAcciones], int accion, int boton, const bool fija[kAcciones])
    {
        if (accion < 0 || accion >= kAcciones || boton < 0 || boton >= kBotones || !eleccionValida(elegido) ||
            fija[accion])
            return -2;
        int otra = -1;
        for (int a = 0; a < kAcciones; ++a)
            if (a != accion && elegido[a] == boton)
                otra = a;
        if (otra >= 0 && fija[otra])
            return -2;
        elegido[accion] = boton;
        if (otra < 0)
            return -1;
        const auto libre = [&](int b)
        {
            for (int a = 0; a < kAcciones; ++a)
                if (a != otra && elegido[a] == b)
                    return false;
            return true;
        };
        int nuevo = kAccion[otra].botonDelJuego;
        for (int k = 0; k < kBotones && !libre(nuevo); ++k)
            nuevo = kOrdenLibre[k];
        elegido[otra] = nuevo;
        return otra;
    }

    // CONTROLES PC's writes of a choice (controles-pc T8): elegido and otra are asignarPulsando's result from antes.
    // escribir(a, b) sets action a to button b in the runtime options (true if done; there a button another action
    // holds swaps them, setMenuOption) and leer(a) is action a's button there now. First the moved one, to a button that
    // is free or the action's own (then the swap already gives the action its button), then the action if it still
    // lacks it. If that second write fails, the moved one goes back to its button (free then), so a failure leaves the
    // options as before; neither order leaves two actions on one button. False on -2 or any failed write.
    template <class Escribir, class Leer>
    inline bool escribirAsignacion(const int antes[kAcciones], const int elegido[kAcciones], int accion, int otra,
                                   Escribir &&escribir, Leer &&leer)
    {
        if (otra == -2 || accion < 0 || accion >= kAcciones || otra >= kAcciones)
            return false;
        if (otra >= 0 && !escribir(otra, elegido[otra]))
            return false;
        if (elegido[accion] == leer(accion) || escribir(accion, elegido[accion]))
            return true;
        if (otra >= 0)
            escribir(otra, antes[otra]);
        return false;
    }

    // The row waiting for a button (CONTROLES PC). pulsados: bit b (0-7) button b, bit 8 START (kStart). It first
    // waits for the pad to release everything (the X that opened it); then the first button pressed is chosen (estado
    // 2), and START cancels, as does kSegundosCaptura without pressing anything (estado 3). While waiting the menu sees
    // nothing (kOcultarTodo: buttons, START, d-pad and sticks); afterwards, whatever each pad held stays hidden until
    // released, so the chosen button neither accepts nor goes back in the menu.
    constexpr uint16_t kStart = 1u << 8;
    constexpr uint16_t kOcultarTodo = 0x3FFu;
    constexpr double kSegundosCaptura = 5.0;
    struct Captura
    {
        int estado = 0; // 0 nothing, 1 waiting, 2 chosen, 3 cancelled
        int accion = -1;
        int boton = -1;
        double desde = 0.0;
        bool soltado[2] = {false, false};
        uint16_t retener[2] = {0u, 0u};
    };

    inline void empezarCaptura(Captura &c, int accion, double ahora)
    {
        c.estado = 1;
        c.accion = accion;
        c.boton = -1;
        c.desde = ahora;
        c.soltado[0] = c.soltado[1] = false;
        c.retener[0] = c.retener[1] = 0u;
    }

    // One report of the pad on port 0 or 1: returns what the menu must not see (for ocultar()).
    inline uint16_t pasoCaptura(Captura &c, int puerto, uint16_t pulsados, double ahora)
    {
        if (puerto < 0 || puerto > 1)
            return 0u;
        if (c.estado == 1)
        {
            if (ahora - c.desde >= kSegundosCaptura)
                c.estado = 3;
            else if (!c.soltado[puerto])
                c.soltado[puerto] = (pulsados & 0x1FFu) == 0u;
            else if ((pulsados & kStart) != 0u)
                c.estado = 3;
            else
                for (int b = 0; b < kBotones && c.estado == 1; ++b)
                    if ((pulsados & (1u << b)) != 0u)
                    {
                        c.boton = b;
                        c.estado = 2;
                    }
            if (c.estado == 1)
                return kOcultarTodo;
            c.retener[0] = c.retener[1] = 0x1FFu;
        }
        c.retener[puerto] = static_cast<uint16_t>(c.retener[puerto] & pulsados);
        return c.retener[puerto];
    }

    // informe: the first 20 bytes of scePadRead's report (active low: START is bit 3 of byte 2).
    inline uint16_t pulsadosDe(const uint8_t *informe)
    {
        uint16_t pulsados = (informe[2] & 0x08u) == 0u ? kStart : 0u;
        for (int b = 0; b < kBotones; ++b)
            if ((informe[3] & (1u << kBoton[b].bit)) == 0u)
                pulsados = static_cast<uint16_t>(pulsados | (1u << b));
        return pulsados;
    }

    inline void ocultar(uint8_t *informe, uint16_t mascara)
    {
        for (int b = 0; b < kBotones; ++b)
            if ((mascara & (1u << b)) != 0u)
            {
                informe[3] = static_cast<uint8_t>(informe[3] | (1u << kBoton[b].bit));
                informe[kBoton[b].presion] = 0u;
            }
        if ((mascara & kStart) != 0u)
            informe[2] = static_cast<uint8_t>(informe[2] | 0x08u);
        if (mascara == kOcultarTodo)
        {
            informe[2] = static_cast<uint8_t>(informe[2] | 0xF0u); // d-pad
            for (int i = 8; i < 12; ++i)
                informe[i] = 0u;
            for (int i = 4; i < 8; ++i)
                informe[i] = 0x80u; // sticks centred
        }
    }

    // F1 05's driving gate (odd/notas/conduccion-f105.md, controles-pc.md L6), from values the caller already read:
    //   servidor     = *(u32*)0x415964 is a valid guest pointer (the pause server)
    //   estado       = *(u32*)(servidor + 0x2C): 6 session running (also its menus and notices), 5 pause, 7/8 leaving
    //   repeticion   = *(u32*)(servidor + 0x34): 1 replay (also replay pause)
    //   mascaraMaquina = *(u64*)(*(u32*)0x498C0C + 0x27F8): bit i (0-19) = driver i is the machine's
    // Driving = server, state 6, no replay and at least one human driver in the session (humanos() below).
    constexpr uint64_t kPilotos = 0xFFFFFull; // bits 0-19

    // The human drivers of the session (odd/tasks/version-1.2.1.md L4/L5): the bits 0-19 at 0 in the machine mask when
    // they are 1 or 2 (one or two players); 1 when bits 0-19 are all 0, a single-car session (Time Trial, career test
    // drive: the player's car 0 is the only car; measured with server, state 6 and mask 0 only while driving); 0
    // otherwise (0xFFFFF all machine in race menus; 0x1, 19 zeros, in the single-car sessions' garage and menus).
    inline int humanos(uint64_t mascaraMaquina)
    {
        const uint64_t pilotos = mascaraMaquina & kPilotos;
        if (pilotos == 0u)
            return 1;
        int z = 0;
        for (int i = 0; i < 20; ++i)
            z += (pilotos & (1ull << i)) == 0u ? 1 : 0;
        return z <= 2 ? z : 0;
    }

    inline bool conduciendo(uint32_t estado, uint32_t repeticion, uint64_t mascaraMaquina, bool servidor)
    {
        return servidor && estado == 6u && repeticion == 0u && humanos(mascaraMaquina) >= 1;
    }

    // The pad ports remapped while driving (controles-pc T4): port 0 (player 1) with a human in the session, port 1 too
    // with two humans (two players), as F1 06 does for both of its players. Never other ports. Uses the session count
    // of humanos() (version-1.2.1 L5): a single-car session (mask 0) remaps only port 0.
    inline bool puertoReasigna(int puerto, uint64_t mascaraMaquina)
    {
        const int n = humanos(mascaraMaquina);
        return (puerto == 0 && n >= 1) || (puerto == 1 && n >= 2);
    }

    // F1 05's controller configuration of the DualShock 2 (controles-pc T4, L8): what the game's Lua native
    // game.controllerconfig(game.dualshock) reads (0x146A90, a method of the game object *0x41586C, 0x3720 bytes, made
    // by func_14F000): the int at objeto + 0x1EC + *(objeto + 0x3708) * 0x48 + tipo * 16 + 8, where 0x3708 holds the
    // player block in use (game.controllercurrent / controllerpriority read the same block at +0x1F0 / +0x1EC) and tipo
    // = game.dualshock = *(objeto + 0x35EC) (the constant getter 0x3AA158 reads objeto + 0x35EC). Values: 0 A, 1 B (only
    // the d-pad changes), 2 C (X, square, circle and triangle become brake bias and traction control, accelerate on the
    // left stick), 3 SPEEDSTER 2, 4 SPEEDSTER 3 (Options/ControllerDualShock2.lua).
    constexpr uint32_t kObjetoJuego = 0x0041586Cu;
    constexpr uint32_t kTamanoObjetoJuego = 0x3720u;
    constexpr uint32_t kBloqueEnUso = 0x3708u;
    constexpr uint32_t kTipoDualshock = 0x35ECu;
    inline uint32_t direccionConfiguracion(uint32_t objeto, uint32_t bloque, uint32_t tipo)
    {
        return objeto + 0x1ECu + bloque * 0x48u + tipo * 16u + 8u;
    }
    // The block and type give a word inside the game object (indices read from guest memory are not trusted).
    inline bool configuracionLegible(uint32_t bloque, uint32_t tipo)
    {
        if (bloque >= 64u || tipo >= 64u)
            return false;
        return direccionConfiguracion(0u, bloque, tipo) + 4u <= kTamanoObjetoJuego;
    }
    // The remap only with configuration A or B (C and the SPEEDSTERs put the actions on other buttons). Unreadable (no
    // game object): no extra gate, as before this check.
    inline bool configuracionPermite(bool leida, uint32_t configuracion)
    {
        return !leida || configuracion <= 1u;
    }
}
