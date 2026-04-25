// ============================================================
//  Lampada.cpp
//  Implementação de todos os métodos declarados em Lampada.h
// ============================================================

#include "Lampada.h"
#include "json.hpp"         // nlohmann/json — baixe em github.com/nlohmann/json
#include <stdexcept>
#include <string>

using json = nlohmann::json; // atalho: json em vez de nlohmann::json

// ── Construtor ────────────────────────────────────────────────
// Chama o construtor da classe base (Dispositivo) com id e nome.
// Depois valida o brilho antes de atribuir.
Lampada::Lampada(int id, const std::string& nome, int brilho)
    : Dispositivo(id, nome)   // inicializa id e nome na classe base
{
    // Reutiliza o setter para garantir a validação já na construção
    setBrilho(brilho);

    std::cout << "[Lampada] '" << nome << "' criada com brilho " << brilho << "%.\n";
}

// ── Destrutor ─────────────────────────────────────────────────
// Mensagem de debug — mostra que o unique_ptr está funcionando:
// o delete é chamado automaticamente quando o objeto sai do escopo.
Lampada::~Lampada() {
    std::cout << "[Lampada] '" << getNome() << "' removida da memoria.\n";
}

// ── ligar() ───────────────────────────────────────────────────
// Polimorfismo: o SmartHub chama d->ligar() sem saber que é Lampada.
// O C++ consulta a vtable em runtime e cai aqui.
void Lampada::ligar() {
    setLigado(true);   // setter protegido na classe base
    std::cout << "[Lampada] '" << getNome() << "' ligada. "
              << "Brilho atual: " << brilho << "%.\n";
}

// ── desligar() ────────────────────────────────────────────────
void Lampada::desligar() {
    setLigado(false);
    std::cout << "[Lampada] '" << getNome() << "' desligada.\n";
}

// ── alternarStatus() ──────────────────────────────────────────
// Implementação específica da Lampada:
// acende o LED se apagado, apaga se aceso.
// O ArCondicionado faz o mesmo método, mas aciona o compressor.
// O SmartHub não sabe a diferença — chama d->alternarStatus() pra todos.
void Lampada::alternarStatus() {
    if (isLigado()) {
        desligar();
    } else {
        ligar();
    }
}

// ── exibirStatus() ────────────────────────────────────────────
// const: promessa de que esse método NÃO modifica nenhum atributo.
// Permite ser chamado em objetos const Lampada.
void Lampada::exibirStatus() const {
    std::cout << *this;   // usa o operator<< sobrecarregado abaixo
}

// ── paraJSON() ────────────────────────────────────────────────
// Antes: concatenação manual de strings — frágil e difícil de ler.
// Agora: json.hpp cuida da formatação, aspas e tipos automaticamente.
// Retorno: {"id":1,"nome":"Luz da Sala","tipo":"lampada","ligado":true,"brilho":80}
std::string Lampada::paraJSON() const {
    json j;
    j["id"]     = getId();      // int  → json number
    j["nome"]   = getNome();    // string → json string (aspas automáticas)
    j["tipo"]   = "lampada";
    j["ligado"] = isLigado();   // bool → json true/false (não "true"/"false")
    j["brilho"] = brilho;       // int  → json number
    return j.dump();            // converte o objeto json para string
}

// ── getBrilho() ───────────────────────────────────────────────
int Lampada::getBrilho() const {
    return brilho;
}

// ── setBrilho() ───────────────────────────────────────────────
// INVARIANTE DE CLASSE: brilho só pode estar entre 0 e 100.
// Se o valor for inválido, lança exceção — o objeto nunca
// entra em estado inconsistente.
void Lampada::setBrilho(int novoBrilho) {
    if (novoBrilho < 0 || novoBrilho > 100) {
        throw std::invalid_argument(
            "Brilho invalido: " + std::to_string(novoBrilho) +
            ". Use um valor entre 0 e 100."
        );
    }
    brilho = novoBrilho;
}

// ── operator<< ────────────────────────────────────────────────
// Sobrecarga que permite: cout << lampada
// Usado por exibirStatus() e pode ser usado diretamente no main.
// Saída formatada:
//   [LAMPADA] Luz da Sala | Status: LIGADA | Brilho: 80%
std::ostream& operator<<(std::ostream& os, const Lampada& l) {
    os << "[LAMPADA] "
       << l.getNome()
       << " | ID: " << l.getId()
       << " | Status: " << (l.isLigado() ? "LIGADA" : "DESLIGADA")
       << " | Brilho: " << l.brilho << "%\n";
    return os;
}