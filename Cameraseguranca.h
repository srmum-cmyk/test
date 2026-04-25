// ============================================================
//  CameraSeguranca.h
//  Herda de Dispositivo.
//  Papel especial: identificada via dynamic_cast no modoSeguranca().
//  Adiciona: resolucao e estado de gravacao.
// ============================================================

#pragma once

#include "Dispositivo.h"
#include <string>
#include <iostream>

class CameraSeguranca : public Dispositivo {

private:
    std::string resolucao;   // ex: "1080p", "4K"
    bool        gravando;    // true quando está registrando

public:
    // ── Construtor ─────────────────────────────────────────
    CameraSeguranca(int id, const std::string& nome, const std::string& resolucao);

    // ── Destrutor virtual ──────────────────────────────────
    ~CameraSeguranca() override;

    // ── Polimorfismo: métodos herdados sobrescritos ────────
    void ligar()              override;   // inicia gravação
    void desligar()           override;   // para gravação
    void alternarStatus()     override;
    void exibirStatus()       const override;
    std::string paraJSON()    const override;

    // ── Getters ────────────────────────────────────────────
    std::string getResolucao() const;
    bool        isGravando()   const;

    // ── Sobrecarga de operator<< ───────────────────────────
    friend std::ostream& operator<<(std::ostream& os, const CameraSeguranca& cam);
};