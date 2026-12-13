#ifndef CARRINHO_H
#define CARRINHO_H

#include <string>
#include <vector>
#include "IOperacoesCarrinho.h"

struct ItemCarrinho {
    std::string nome;
    double preco;
    int qtd;
};

// Classe abstrata: realiza IOperacoesCarrinho e guarda o que é comum aos carrinhos.
class Carrinho : public IOperacoesCarrinho {
protected:
    std::string codigo;
    std::string cliente;
    double total;
    std::vector<ItemCarrinho> itens;
    mutable std::vector<std::string> historico;   // mutable: consultas também são registradas

    void registrarHistorico(const std::string& operacao) const;
    int quantidadeTotalItens() const;
    void inserirItem(const std::string& nome, double preco, int qtd);
    void exibirItens() const;

public:
    Carrinho(const std::string& codigo, const std::string& cliente);
    virtual ~Carrinho() = default;

    // Implementados aqui (comuns a todos os carrinhos)
    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;

    // Abstratos: cada tipo de carrinho define suas regras
    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;
    void exibirCarrinho() const override = 0;

    std::string getCodigo() const;
    std::string getCliente() const;
    const std::vector<std::string>& getHistorico() const;
};

#endif