// ============================================================
//  Dispositivo.h
//  Classe base ABSTRATA de todos os dispositivos do Smart Home.
//  Ninguém instancia Dispositivo diretamente — ele é um "molde".
//  Lampada, ArCondicionado e CameraSeguranca herdam daqui.
// ============================================================

#pragma once

#include <string>
#include <iostream>

class Dispositivo {

// ── Atributos privados ────────────────────────────────────────
// Encapsulamento: id e ligado NÃO são acessíveis diretamente
// pelas classes filhas nem por ninguém de fora.
// Só mudam via getters/setters definidos abaixo.
private:
    int         id;
    bool        ligado;

// ── Atributo protegido ────────────────────────────────────────
// 'nome' é protected: as classes filhas podem ler,
// mas ninguém de fora consegue alterar diretamente.
protected:
    std::string nome;

    // Setter protegido: só as filhas podem mudar o estado ligado/desligado
    void setLigado(bool estado) { ligado = estado; }

// ── Interface pública ─────────────────────────────────────────
public:

    // ── Construtor ─────────────────────────────────────────
    Dispositivo(int id, const std::string& nome)
        : id(id), nome(nome), ligado(false)
    {}

    // ── Destrutor virtual ──────────────────────────────────
    // OBRIGATÓRIO em classe base com herança.
    // Sem isso, ao fazer delete em um ponteiro Dispositivo*,
    // o destrutor da classe filha NUNCA seria chamado → memory leak.
    virtual ~Dispositivo() = default;

    // ── Métodos puramente virtuais (= 0) ───────────────────
    // São a ABSTRAÇÃO: obrigam cada classe filha a implementar
    // sua própria versão. Quem não implementar não compila.
    virtual void        ligar()          = 0;
    virtual void        desligar()       = 0;
    virtual void        exibirStatus()   const = 0;
    virtual std::string paraJSON()       const = 0;

    // ── alternarStatus() ───────────────────────────────────
    // Cada filha implementa do seu jeito:
    //   Lampada       → acende/apaga o LED
    //   ArCondicionado → aciona/desliga o compressor
    //   CameraSeguranca → inicia/para a gravação
    // O SmartHub chama d->alternarStatus() sem saber o tipo real.
    // Isso é polimorfismo puro em ação.
    virtual void alternarStatus() = 0;

    // ── Getters públicos (const correctness) ──────────────
    // Marcados const: prometem não modificar nenhum atributo.
    int         getId()     const { return id;     }
    std::string getNome()   const { return nome;   }
    bool        isLigado()  const { return ligado; }
};