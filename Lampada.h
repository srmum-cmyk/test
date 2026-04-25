// ============================================================
//  Lampada.h
//  Herda de Dispositivo (DispositivoIoT).
//  Adiciona: brilho (0–100) com validação no setter.
// ============================================================

#pragma once

#include "Dispositivo.h"
#include <string>
#include <iostream>

class Lampada : public Dispositivo {

private:
    // ── Atributo exclusivo da Lâmpada ──────────────────────
    // Encapsulado: só alterável via setBrilho(), que valida o range
    int brilho;   // 0 = apagada, 100 = brilho máximo

public:
    // ── Construtor ─────────────────────────────────────────
    // Valida brilho já na criação do objeto
    Lampada(int id, const std::string& nome, int brilho);

    // ── Destrutor virtual ──────────────────────────────────
    // Obrigatório porque delete será chamado via ponteiro da base
    ~Lampada() override;

    // ── Polimorfismo: métodos herdados que são sobrescritos ─
    void ligar()              override;
    void desligar()           override;
    void alternarStatus()     override;   // acende se apagada, apaga se acesa
    void exibirStatus()       const override;
    std::string paraJSON()    const override;

    // ── Getter e Setter com validação ──────────────────────
    int  getBrilho()       const;
    void setBrilho(int novoBrilho);          // lança invalid_argument se fora de 0–100

    // ── Sobrecarga de operator<< ───────────────────────────
    // Permite: cout << lampada  →  imprime status formatado
    friend std::ostream& operator<<(std::ostream& os, const Lampada& l);
};