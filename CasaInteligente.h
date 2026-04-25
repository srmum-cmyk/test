// ============================================================
//  CasaInteligente.h
//  Gerencia todos os dispositivos do Smart Home.
//  Funciona como um Banco de Dados em Memória.
// ============================================================

#pragma once

#include <vector>
#include <memory>
#include <string>
#include "Dispositivo.h"
#include "CameraSeguranca.h"

class CasaInteligente {

private:
    // Vetor de ponteiros inteligentes — unique_ptr garante
    // que o delete é chamado automaticamente ao remover ou destruir
    std::vector<std::unique_ptr<Dispositivo>> dispositivos;

public:
    // ── Adicionar / Remover ────────────────────────────────
    void adicionarDispositivo(std::unique_ptr<Dispositivo> d);
    void removerDispositivo(int id);

    // ── Controle individual ────────────────────────────────
    void ligar(int id);
    void desligar(int id);
    void alternarDispositivo(int id);

    // ── Controle geral ─────────────────────────────────────
    void desligarTodos();
    void exibirTodos() const;

    // ── Modos especiais ────────────────────────────────────
    void modoSeguranca();   // ativa só câmeras via dynamic_cast

    // ── Informações ────────────────────────────────────────
    int totalDispositivos() const;

    // ── API: serializa tudo em JSON ────────────────────────
    std::string paraJSON() const;
};