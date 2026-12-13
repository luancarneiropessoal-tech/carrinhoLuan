#include "Carrinho.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0) {}

void Carrinho::registrarHistorico(const std::string& operacao) const {
    historico.push_back(operacao);
}

int Carrinho::quantidadeTotalItens() const {
    int soma = 0;
    for (const auto& item : itens) {
        soma += item.qtd;
    }
    return soma;
}

void Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    auto it = std::find_if(itens.begin(), itens.end(),
        [&](const ItemCarrinho& i) { return i.nome == nome; });

    if (it != itens.end()) {
        it->qtd += qtd;
    } else {
        itens.push_back({nome, preco, qtd});
    }

    total += preco * qtd;
    registrarHistorico("ADICIONAR: " + nome + " x" + std::to_string(qtd));
}

bool Carrinho::removerItem(const std::string& nome) {
    auto it = std::find_if(itens.begin(), itens.end(),
        [&](const ItemCarrinho& i) { return i.nome == nome; });

    if (it == itens.end()) {
        return false;
    }

    total -= it->preco * it->qtd;
    registrarHistorico("REMOVER: " + nome + " x" + std::to_string(it->qtd));
    itens.erase(it);

    if (itens.empty()) {
        total = 0.0;   // evita resíduos de ponto flutuante
    }
    return true;
}

double Carrinho::consultarTotal() const {
    registrarHistorico("CONSULTA DO TOTAL");
    return total;
}

void Carrinho::exibirItens() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Carrinho " << codigo << " - Cliente: " << cliente << "\n";

    if (itens.empty()) {
        std::cout << "  (carrinho vazio)\n";
    } else {
        std::cout << std::left << std::setw(20) << "Produto"
                  << std::right << std::setw(6) << "Qtd"
                  << std::setw(12) << "Preco"
                  << std::setw(12) << "Subtotal" << "\n";

        for (const auto& item : itens) {
            std::cout << std::left << std::setw(20) << item.nome
                      << std::right << std::setw(6) << item.qtd
                      << std::setw(12) << item.preco
                      << std::setw(12) << item.preco * item.qtd << "\n";
        }
    }
    std::cout << "Total: R$ " << total << "\n";
}

std::string Carrinho::getCodigo() const { return codigo; }
std::string Carrinho::getCliente() const { return cliente; }

const std::vector<std::string>& Carrinho::getHistorico() const {
    return historico;
}