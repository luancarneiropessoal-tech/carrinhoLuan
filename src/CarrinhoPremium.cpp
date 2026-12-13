#include "CarrinhoPremium.h"

#include <iostream>

CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto)
    : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto) {}

bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (nome.empty() || preco < 0 || qtd <= 0) {
        return false;
    }

    // Regra: sem limite de itens no carrinho premium
    inserirItem(nome, preco, qtd);
    return true;
}

void CarrinhoPremium::exibirCarrinho() const {
    std::cout << "[Carrinho Premium | desconto: "
              << static_cast<int>(taxaDesconto * 100) << "%]\n";
    exibirItens();
}

void CarrinhoPremium::aplicarDesconto() {
    if (total <= 0) {
        std::cout << "Carrinho vazio: nada para descontar.\n";
        return;
    }

    total -= total * taxaDesconto;
    registrarHistorico("DESCONTO de " +
                       std::to_string(static_cast<int>(taxaDesconto * 100)) + "% aplicado");
}