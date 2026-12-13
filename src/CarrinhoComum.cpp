#include "CarrinhoComum.h"

#include <iostream>

CarrinhoComum::CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens) {}

bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (nome.empty() || preco < 0 || qtd <= 0) {
        return false;
    }

    // Regra: respeita o limite de itens do carrinho comum
    if (quantidadeTotalItens() + qtd > limiteItens) {
        std::cout << "Limite de " << limiteItens << " itens atingido.\n";
        return false;
    }

    inserirItem(nome, preco, qtd);
    return true;
}

void CarrinhoComum::exibirCarrinho() const {
    std::cout << "[Carrinho Comum | limite: " << limiteItens << " itens]\n";
    exibirItens();
}