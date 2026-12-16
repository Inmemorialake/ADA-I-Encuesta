// Temporizador. Único archivo que puede usar <chrono>.
#ifndef TIEMPO_H
#define TIEMPO_H

#include <chrono>

// Milisegundos de un reloj monótono: solo tiene sentido restar dos lecturas.
inline double ahora_ms() {
    std::chrono::duration<double, std::milli> t = std::chrono::steady_clock::now().time_since_epoch();
    return t.count();
}

#endif
