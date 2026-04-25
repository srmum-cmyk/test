// ============================================================
//  ArCondicionado.h
//  Herda de Dispositivo.
//  Adiciona: temperatura (16–30°C) com validação no setter.
// ============================================================

#pragma once

#include "Dispositivo.h"
#include <string>
#include <iostream>

class ArCondicionado : public Dispositivo {

private:
    // Encapsulado: só alterável via setTemperatura()
    // que valida o range 16–30°C
    int temperatura;

public:
    // ── Construtor ─────────────────────────────────────────
    ArCondicionado(int id, const std::string& nome, int temperatura);

    // ── Destrutor virtual ──────────────────────────────────
    ~ArCondicionado() override;

    // ── Polimorfismo: métodos herdados sobrescritos ────────
    void ligar()              override;
    void desligar()           override;
    void alternarStatus()     override;
    void exibirStatus()       const override;
    std::string paraJSON()    const override;

    // ── Getter e Setter com validação ──────────────────────
    int  getTemperatura()     const;
    void setTemperatura(int novaTemp);   // lança invalid_argument se fora de 16–30

    // ── Sobrecarga de operator<< ───────────────────────────
    friend std::ostream& operator<<(std::ostream& os, const ArCondicionado& ac);
};