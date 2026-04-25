// ============================================================
//  Smart Home — main.cpp
//  Ponto de entrada do programa. Integra todas as camadas:
//  Dados (POO) → Gerenciamento (SmartHub) → Comunicação (HTTP)
// ============================================================

#include <iostream>
#include <memory>       // unique_ptr, make_unique
#include <stdexcept>    // invalid_argument, out_of_range
#include <limits>       // numeric_limits (limpar buffer do cin)
#include <string>

// --- Camada de Dados (suas classes POO) ---
#include "Lampada.h"
#include "ArCondicionado.h"
#include "CameraSeguranca.h"

// --- Camada de Gerenciamento ---
#include "CasaInteligente.h"   // SmartHub / CasaInteligente

// ============================================================
//  Funções auxiliares de menu
// ============================================================

// Limpa o buffer do cin após uma leitura inválida
void limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Exibe o menu principal no console
void exibirMenu() {
    std::cout << "\n========================================\n";
    std::cout << "       SMART HOME — PAINEL DE CONTROLE  \n";
    std::cout << "========================================\n";
    std::cout << "  1. Ligar dispositivo\n";
    std::cout << "  2. Desligar dispositivo\n";
    std::cout << "  3. Exibir status de todos\n";
    std::cout << "  4. Adicionar lampada\n";
    std::cout << "  5. Adicionar ar-condicionado\n";
    std::cout << "  6. Adicionar camera de seguranca\n";
    std::cout << "  7. Remover dispositivo\n";
    std::cout << "  8. Modo Seguranca (ativa so cameras)\n";
    std::cout << "  9. Modo Sair    (desliga tudo)\n";
    std::cout << "  0. Sair do programa\n";
    std::cout << "----------------------------------------\n";
    std::cout << "  Opcao: ";
}

// ============================================================
//  main
// ============================================================
int main() {

    // ----------------------------------------------------------
    // 1. INSTANCIA O HUB (Banco de Dados em Memória)
    //    CasaInteligente gerencia um vector<unique_ptr<Dispositivo>>
    // ----------------------------------------------------------
    CasaInteligente hub;

    // ----------------------------------------------------------
    // 2. POPULA COM DISPOSITIVOS INICIAIS
    //    std::move transfere o unique_ptr sem copiar o objeto
    // ----------------------------------------------------------
    hub.adicionarDispositivo(std::make_unique<Lampada>(1, "Luz da Sala",    100));
    hub.adicionarDispositivo(std::make_unique<Lampada>(2, "Luz do Quarto",   60));
    hub.adicionarDispositivo(std::make_unique<ArCondicionado>(3, "AC Sala",  22));
    hub.adicionarDispositivo(std::make_unique<CameraSeguranca>(4, "Camera Frente", "1080p"));

    std::cout << "Sistema Smart Home iniciado com "
              << hub.totalDispositivos() << " dispositivos.\n";

    // ----------------------------------------------------------
    // 3. LOOP PRINCIPAL DO MENU INTERATIVO
    // ----------------------------------------------------------
    int opcao = -1;

    while (opcao != 0) {

        exibirMenu();

        if (!(std::cin >> opcao)) {
            limparBuffer();
            std::cout << "[ERRO] Entrada invalida. Digite um numero.\n";
            continue;
        }

        // Cada case é um try/catch independente:
        // erros de validação da POO não derrubam o programa.
        try {

            switch (opcao) {

                // ── LIGAR ──────────────────────────────────────
                case 1: {
                    int id;
                    std::cout << "  ID do dispositivo: ";
                    std::cin >> id;

                    // Polimorfismo: hub chama d->ligar()
                    // sem saber se é Lampada, AC ou Camera
                    hub.ligar(id);
                    break;
                }

                // ── DESLIGAR ───────────────────────────────────
                case 2: {
                    int id;
                    std::cout << "  ID do dispositivo: ";
                    std::cin >> id;
                    hub.desligar(id);
                    break;
                }

                // ── STATUS DE TODOS ────────────────────────────
                case 3: {
                    // operator<< sobrecarregado em cada classe
                    // imprime o status formatado de cada dispositivo
                    hub.exibirTodos();
                    break;
                }

                // ── ADICIONAR LAMPADA ──────────────────────────
                case 4: {
                    int id, brilho;
                    std::string nome;
                    std::cout << "  ID: ";       std::cin >> id;
                    std::cout << "  Nome: ";     std::cin.ignore(); std::getline(std::cin, nome);
                    std::cout << "  Brilho (0-100): "; std::cin >> brilho;

                    // Encapsulamento: construtor valida o brilho
                    hub.adicionarDispositivo(std::make_unique<Lampada>(id, nome, brilho));
                    std::cout << "  [OK] Lampada adicionada.\n";
                    break;
                }

                // ── ADICIONAR AR-CONDICIONADO ──────────────────
                case 5: {
                    int id, temp;
                    std::string nome;
                    std::cout << "  ID: ";         std::cin >> id;
                    std::cout << "  Nome: ";        std::cin.ignore(); std::getline(std::cin, nome);
                    std::cout << "  Temperatura (16-30): "; std::cin >> temp;

                    // Encapsulamento: temperatura fora do range lança exceção
                    hub.adicionarDispositivo(std::make_unique<ArCondicionado>(id, nome, temp));
                    std::cout << "  [OK] Ar-condicionado adicionado.\n";
                    break;
                }

                // ── ADICIONAR CAMERA ───────────────────────────
                case 6: {
                    int id;
                    std::string nome, resolucao;
                    std::cout << "  ID: ";          std::cin >> id;
                    std::cout << "  Nome: ";         std::cin.ignore(); std::getline(std::cin, nome);
                    std::cout << "  Resolucao (ex: 1080p): "; std::getline(std::cin, resolucao);

                    hub.adicionarDispositivo(std::make_unique<CameraSeguranca>(id, nome, resolucao));
                    std::cout << "  [OK] Camera adicionada.\n";
                    break;
                }

                // ── REMOVER DISPOSITIVO ────────────────────────
                case 7: {
                    int id;
                    std::cout << "  ID para remover: ";
                    std::cin >> id;

                    // unique_ptr: delete é chamado automaticamente
                    // ao remover do vetor — sem memory leak
                    hub.removerDispositivo(id);
                    std::cout << "  [OK] Dispositivo removido.\n";
                    break;
                }

                // ── MODO SEGURANÇA ─────────────────────────────
                case 8: {
                    // dynamic_cast identifica CameraSeguranca em runtime
                    // Dispositivos que NÃO são câmeras são ignorados
                    std::cout << "\n  [MODO SEGURANCA] Ativando cameras...\n";
                    hub.modoSeguranca();
                    break;
                }

                // ── MODO SAIR (desliga tudo) ───────────────────
                case 9: {
                    // Equivalente ao loop:
                    //   for (auto& d : dispositivos) d->desligar();
                    std::cout << "\n  [MODO SAIR] Desligando todos os dispositivos...\n";
                    hub.desligarTodos();
                    hub.exibirTodos();
                    break;
                }

                // ── SAIR DO PROGRAMA ───────────────────────────
                case 0: {
                    std::cout << "\nEncerrando Smart Home...\n";
                    // unique_ptr: todos os objetos são destruídos
                    // automaticamente ao final do escopo do hub
                    break;
                }

                default: {
                    std::cout << "  [AVISO] Opcao invalida.\n";
                    break;
                }
            }

        // Captura erros de validação das classes (ex: temperatura inválida)
        } catch (const std::invalid_argument& e) {
            std::cout << "  [ERRO DE VALIDACAO] " << e.what() << "\n";

        // Captura erros de ID não encontrado no hub
        } catch (const std::out_of_range& e) {
            std::cout << "  [ERRO] " << e.what() << "\n";

        // Captura qualquer outro erro inesperado
        } catch (const std::exception& e) {
            std::cout << "  [ERRO INESPERADO] " << e.what() << "\n";
        }
    }

    return 0;
    // Ao sair do escopo: hub é destruído →
    // vector é destruído → cada unique_ptr chama delete automaticamente
}