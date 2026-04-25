// ============================================================
//  CasaInteligente.cpp
//  Sem uso de <algorithm> — buscas feitas com loop manual.
// ============================================================

#include "CasaInteligente.h"
#include "json.hpp"
#include <iostream>
#include <stdexcept>

using json = nlohmann::json;

// ── Função auxiliar privada (busca por ID) ─────────────────
// Substitui o std::find_if do <algorithm>.
// Percorre o vetor manualmente e retorna o ponteiro do dispositivo.
// Lança out_of_range se não encontrar.
static Dispositivo* buscarPorId(
    const std::vector<std::unique_ptr<Dispositivo>>& dispositivos,
    int id)
{
    for (int i = 0; i < (int)dispositivos.size(); i++) {
        if (dispositivos[i]->getId() == id) {
            return dispositivos[i].get();
        }
    }
    throw std::out_of_range(
        "Dispositivo com ID " + std::to_string(id) + " nao encontrado."
    );
}

// ── adicionarDispositivo() ─────────────────────────────────
// std::move transfere o unique_ptr sem copiar o objeto
void CasaInteligente::adicionarDispositivo(std::unique_ptr<Dispositivo> d) {
    std::cout << "[Hub] Adicionando: " << d->getNome() << "\n";
    dispositivos.push_back(std::move(d));
}

// ── removerDispositivo() ───────────────────────────────────
// Loop manual busca o índice pelo ID.
// unique_ptr: o delete é chamado automaticamente ao remover do vetor.
void CasaInteligente::removerDispositivo(int id) {
    for (int i = 0; i < (int)dispositivos.size(); i++) {
        if (dispositivos[i]->getId() == id) {
            std::cout << "[Hub] Removendo: " << dispositivos[i]->getNome() << "\n";
            dispositivos.erase(dispositivos.begin() + i);
            return;
        }
    }
    throw std::out_of_range(
        "Dispositivo com ID " + std::to_string(id) + " nao encontrado."
    );
}

// ── ligar() ───────────────────────────────────────────────
// Polimorfismo: buscarPorId retorna Dispositivo*
// mas chama o ligar() correto de cada classe filha via vtable
void CasaInteligente::ligar(int id) {
    buscarPorId(dispositivos, id)->ligar();
}

// ── desligar() ────────────────────────────────────────────
void CasaInteligente::desligar(int id) {
    buscarPorId(dispositivos, id)->desligar();
}

// ── alternarDispositivo() ─────────────────────────────────
void CasaInteligente::alternarDispositivo(int id) {
    buscarPorId(dispositivos, id)->alternarStatus();
}

// ── desligarTodos() ───────────────────────────────────────
// Equivalente ao loop do Modo Sair da documentação:
//   for (Dispositivo* d : dispositivos) d->desligar();
void CasaInteligente::desligarTodos() {
    for (int i = 0; i < (int)dispositivos.size(); i++) {
        dispositivos[i]->desligar();
    }
}

// ── exibirTodos() ─────────────────────────────────────────
// Chama exibirStatus() de cada dispositivo.
// operator<< sobrecarregado em cada classe cuida da formatação.
void CasaInteligente::exibirTodos() const {
    std::cout << "\n===== STATUS DOS DISPOSITIVOS =====\n";
    for (int i = 0; i < (int)dispositivos.size(); i++) {
        dispositivos[i]->exibirStatus();
    }
    std::cout << "===================================\n";
}

// ── modoSeguranca() ───────────────────────────────────────
// dynamic_cast identifica quais dispositivos são CameraSeguranca.
// Se não for câmera, dynamic_cast retorna nullptr — ignoramos.
// Se for câmera, retorna o ponteiro correto e ligamos.
void CasaInteligente::modoSeguranca() {
    bool encontrou = false;

    for (int i = 0; i < (int)dispositivos.size(); i++) {
        CameraSeguranca* cam =
            dynamic_cast<CameraSeguranca*>(dispositivos[i].get());

        if (cam != nullptr) {
            cam->ligar();
            encontrou = true;
        }
    }

    if (!encontrou) {
        std::cout << "[Hub] Nenhuma camera encontrada no sistema.\n";
    }
}

// ── totalDispositivos() ───────────────────────────────────
int CasaInteligente::totalDispositivos() const {
    return (int)dispositivos.size();
}

// ── paraJSON() ────────────────────────────────────────────
// Monta o JSON completo para o React consumir via GET /api/status.
// Formato: { "dispositivos": [ {...}, {...} ] }
std::string CasaInteligente::paraJSON() const {
    std::string json = "{\"dispositivos\":[";

    for (int i = 0; i < (int)dispositivos.size(); i++) {
        if (i > 0) json += ",";
        json += dispositivos[i]->paraJSON();
    }

    json += "]}";
    return json;
}