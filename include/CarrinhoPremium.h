#ifndef CARRINHOPREMIUM_H
#define CARRINHOPREMIUM_H

#include "Carrinho.h"
#include "IDesconto.h"

// Herda de Carrinho e implementa a interface IDesconto.
class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;   // ex.: 0.10 para 10%

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
    void aplicarDesconto() override;
};

#endif