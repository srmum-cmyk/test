// ============================================================
//  ArCondicionado.cpp
// ============================================================

#include "ArCondicionado.h"
#include "json.hpp"
#include <stdexcept>
#include <string>

using json = nlohmann::json;

// ── Construtor ────────────────────────────────────────────────
ArCondicionado::ArCondicionado(int id, const std::string& nome, int temperatura)
    : Dispositivo(id, nome)
{
    setTemperatura(temperatura);
    std::cout << "[AC] '" << nome << "' criado a " << temperatura << "°C.\n";
}

// ── Destrutor ─────────────────────────────────────────────────
ArCondicionado::~ArCondicionado() {
    std::cout << "[AC] '" << getNome() << "' removido da memoria.\n";
}

// ── ligar() ───────────────────────────────────────────────────
// Polimorfismo: o SmartHub chama d->ligar() sem saber o tipo.
// O AC aciona o compressor — diferente da Lampada que acende LED.
void ArCondicionado::ligar() {
    setLigado(true);
    std::cout << "[AC] '" << getNome() << "' ligado. "
              << "Temperatura: " << temperatura << "°C.\n";
}

// ── desligar() ────────────────────────────────────────────────
void ArCondicionado::desligar() {
    setLigado(false);
    std::cout << "[AC] '" << getNome() << "' desligado.\n";
}

// ── alternarStatus() ──────────────────────────────────────────
// Mesma assinatura da Lampada — mas aciona o compressor por dentro.
// O SmartHub chama d->alternarStatus() igual para todos.
void ArCondicionado::alternarStatus() {
    if (isLigado()) {
        desligar();
    } else {
        ligar();
    }
}

// ── exibirStatus() ────────────────────────────────────────────
void ArCondicionado::exibirStatus() const {
    std::cout << *this;
}

// ── paraJSON() ────────────────────────────────────────────────
// Retorno: {"id":3,"nome":"AC Sala","tipo":"ar_condicionado","ligado":false,"temperatura":22}
std::string ArCondicionado::paraJSON() const {
    json j;
    j["id"]          = getId();
    j["nome"]        = getNome();
    j["tipo"]        = "ar_condicionado";
    j["ligado"]      = isLigado();
    j["temperatura"] = temperatura;
    return j.dump();
}

// ── getTemperatura() ──────────────────────────────────────────
int ArCondicionado::getTemperatura() const {
    return temperatura;
}

// ── setTemperatura() ──────────────────────────────────────────
// INVARIANTE DE CLASSE: temperatura só pode estar entre 16 e 30°C.
// Fora disso lança invalid_argument — capturado pelo main.cpp.
void ArCondicionado::setTemperatura(int novaTemp) {
    if (novaTemp < 16 || novaTemp > 30) {
        throw std::invalid_argument(
            "Temperatura invalida: " + std::to_string(novaTemp) +
            "°C. Use um valor entre 16 e 30°C."
        );
    }
    temperatura = novaTemp;
}

// ── operator<< ────────────────────────────────────────────────
// Saída: [AC] AC Sala | ID: 3 | Status: LIGADO | Temp: 22°C
std::ostream& operator<<(std::ostream& os, const ArCondicionado& ac) {
    os << "[AC] "
       << ac.getNome()
       << " | ID: "     << ac.getId()
       << " | Status: " << (ac.isLigado() ? "LIGADO" : "DESLIGADO")
       << " | Temp: "   << ac.temperatura << "°C\n";
    return os;
}