#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "CarrinhoComum.h"
#include "CarrinhoPremium.h"
#include "IDesconto.h"

using Lista = std::vector<std::unique_ptr<Carrinho>>;

// ---------- Entrada ----------
std::string lerLinha(const std::string& msg) {
    std::cout << msg;
    std::string s;
    if (!std::getline(std::cin, s)) {
        std::exit(0);   // fim da entrada
    }
    return s;
}

int lerInt(const std::string& msg) {
    while (true) {
        try {
            return std::stoi(lerLinha(msg));
        } catch (...) {
            std::cout << "Valor invalido. Tente novamente.\n";
        }
    }
}

double lerDouble(const std::string& msg) {
    while (true) {
        try {
            return std::stod(lerLinha(msg));
        } catch (...) {
            std::cout << "Valor invalido. Tente novamente.\n";
        }
    }
}

// ---------- Funcionalidades ----------
void cadastrarCarrinho(Lista& lista) {
    std::cout << "\n1 - Carrinho Comum\n2 - Carrinho Premium\n";
    int tipo = lerInt("Escolha o tipo: ");
    std::string codigo = lerLinha("Codigo: ");
    std::string cliente = lerLinha("Cliente: ");

    if (tipo == 1) {
        int limite = lerInt("Limite de itens: ");
        lista.push_back(std::make_unique<CarrinhoComum>(codigo, cliente, limite));
    } else if (tipo == 2) {
        double taxa = lerDouble("Taxa de desconto (ex.: 0.10 para 10%): ");
        lista.push_back(std::make_unique<CarrinhoPremium>(codigo, cliente, taxa));
    } else {
        std::cout << "Tipo invalido.\n";
        return;
    }
    std::cout << "Carrinho cadastrado com sucesso!\n";
}

void listarCarrinhos(const Lista& lista) {
    if (lista.empty()) {
        std::cout << "Nenhum carrinho cadastrado.\n";
        return;
    }
    for (std::size_t i = 0; i < lista.size(); ++i) {
        std::cout << i + 1 << " - " << lista[i]->getCodigo()
                  << " (" << lista[i]->getCliente() << ")\n";
    }
}

void operarCarrinho(Lista& lista) {
    if (lista.empty()) {
        std::cout << "Nenhum carrinho cadastrado.\n";
        return;
    }

    listarCarrinhos(lista);
    int idx = lerInt("Escolha o numero do carrinho: ") - 1;
    if (idx < 0 || idx >= static_cast<int>(lista.size())) {
        std::cout << "Carrinho invalido.\n";
        return;
    }

    // Polimorfismo: a referência é do tipo base Carrinho (interface IOperacoesCarrinho)
    Carrinho& c = *lista[idx];
    int op;
    do {
        std::cout << "\n--- Carrinho " << c.getCodigo() << " ---\n"
                  << "1 - Adicionar produto\n"
                  << "2 - Remover produto\n"
                  << "3 - Consultar total\n"
                  << "4 - Exibir carrinho\n"
                  << "5 - Aplicar desconto (Premium)\n"
                  << "6 - Ver historico\n"
                  << "0 - Voltar\n";
        op = lerInt("Opcao: ");

        switch (op) {
        case 1: {
            std::string nome = lerLinha("Nome do produto: ");
            double preco = lerDouble("Preco unitario: ");
            int qtd = lerInt("Quantidade: ");
            if (c.adicionarItem(nome, preco, qtd)) {
                std::cout << "Produto adicionado.\n";
            } else {
                std::cout << "Nao foi possivel adicionar o produto.\n";
            }
            break;
        }
        case 2: {
            std::string nome = lerLinha("Nome do produto a remover: ");
            std::cout << (c.removerItem(nome) ? "Produto removido.\n"
                                              : "Produto nao encontrado.\n");
            break;
        }
        case 3:
            std::cout << "Total: R$ " << c.consultarTotal() << "\n";
            break;
        case 4:
            c.exibirCarrinho();
            break;
        case 5: {
            // Interface IDesconto: só o Premium a implementa
            IDesconto* desconto = dynamic_cast<IDesconto*>(&c);
            if (desconto) {
                desconto->aplicarDesconto();
                std::cout << "Desconto aplicado.\n";
            } else {
                std::cout << "Desconto disponivel apenas no Carrinho Premium.\n";
            }
            break;
        }
        case 6:
            for (const auto& h : c.getHistorico()) {
                std::cout << " - " << h << "\n";
            }
            break;
        case 0:
            break;
        default:
            std::cout << "Opcao invalida.\n";
        }
    } while (op != 0);
}

// ---------- Programa principal ----------
int main() {
    Lista carrinhos;
    int op;

    do {
        std::cout << "\n=== Carrinho de Compras ===\n"
                  << "1 - Cadastrar carrinho\n"
                  << "2 - Listar carrinhos\n"
                  << "3 - Operar carrinho\n"
                  << "0 - Sair\n";
        op = lerInt("Opcao: ");

        switch (op) {
        case 1: cadastrarCarrinho(carrinhos); break;
        case 2: listarCarrinhos(carrinhos); break;
        case 3: operarCarrinho(carrinhos); break;
        case 0: std::cout << "Encerrando...\n"; break;
        default: std::cout << "Opcao invalida.\n";
        }
    } while (op != 0);

    return 0;
}