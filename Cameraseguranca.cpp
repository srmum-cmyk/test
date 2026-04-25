// ============================================================
//  CameraSeguranca.cpp
// ============================================================

#include "CameraSeguranca.h"
#include "json.hpp"
#include <string>

using json = nlohmann::json;

// ── Construtor ────────────────────────────────────────────────
CameraSeguranca::CameraSeguranca(int id, const std::string& nome,
                                 const std::string& resolucao)
    : Dispositivo(id, nome), resolucao(resolucao), gravando(false)
{
    std::cout << "[Camera] '" << nome << "' criada. Resolucao: " << resolucao << ".\n";
}

// ── Destrutor ─────────────────────────────────────────────────
CameraSeguranca::~CameraSeguranca() {
    std::cout << "[Camera] '" << getNome() << "' removida da memoria.\n";
}

// ── ligar() ───────────────────────────────────────────────────
// Polimorfismo: mesma chamada d->ligar() do hub,
// mas aqui inicia a gravação — diferente do LED da Lampada
// e do compressor do AC.
void CameraSeguranca::ligar() {
    setLigado(true);
    gravando = true;
    std::cout << "[Camera] '" << getNome() << "' ligada. "
              << "Gravando em " << resolucao << ".\n";
}

// ── desligar() ────────────────────────────────────────────────
void CameraSeguranca::desligar() {
    setLigado(false);
    gravando = false;
    std::cout << "[Camera] '" << getNome() << "' desligada. Gravacao encerrada.\n";
}

// ── alternarStatus() ──────────────────────────────────────────
void CameraSeguranca::alternarStatus() {
    if (isLigado()) {
        desligar();
    } else {
        ligar();
    }
}

// ── exibirStatus() ────────────────────────────────────────────
void CameraSeguranca::exibirStatus() const {
    std::cout << *this;
}

// ── paraJSON() ────────────────────────────────────────────────
// Retorno: {"id":4,"nome":"Camera Frente","tipo":"camera","ligado":true,"resolucao":"1080p","gravando":true}
std::string CameraSeguranca::paraJSON() const {
    json j;
    j["id"]        = getId();
    j["nome"]      = getNome();
    j["tipo"]      = "camera";
    j["ligado"]    = isLigado();
    j["resolucao"] = resolucao;
    j["gravando"]  = gravando;
    return j.dump();
}

// ── getResolucao() ────────────────────────────────────────────
std::string CameraSeguranca::getResolucao() const {
    return resolucao;
}

// ── isGravando() ──────────────────────────────────────────────
bool CameraSeguranca::isGravando() const {
    return gravando;
}

// ── operator<< ────────────────────────────────────────────────
// Saída: [CAMERA] Camera Frente | ID: 4 | Status: LIGADA | 1080p | Gravando: SIM
std::ostream& operator<<(std::ostream& os, const CameraSeguranca& cam) {
    os << "[CAMERA] "
       << cam.getNome()
       << " | ID: "       << cam.getId()
       << " | Status: "   << (cam.isLigado() ? "LIGADA"  : "DESLIGADA")
       << " | "           << cam.resolucao
       << " | Gravando: " << (cam.gravando   ? "SIM" : "NAO")
       << "\n";
    return os;
}