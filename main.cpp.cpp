#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

// ==========================================
// 1. INTERFACE IOperacoesCarrinho
// ==========================================
class IOperacoesCarrinho {
public:
    virtual ~IOperacoesCarrinho() {}

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;
    virtual bool removerItem(const std::string& nome) = 0;
    virtual double consultarTotal() const = 0;
    virtual void exibirCarrinho() const = 0;
};

// ==========================================
// 2. INTERFACE IDesconto
// ==========================================
class IDesconto {
public:
    virtual ~IDesconto() {}

    virtual void aplicarDesconto() = 0;
};

// ==========================================
// 3. CLASSE ABSTRATA Carrinho
// ==========================================
struct ProdutoCarrinho {
    std::string nome;
    double preco;
    int quantidade;
};

class Carrinho : public IOperacoesCarrinho {
protected:
    std::string codigo;
    std::string cliente;
    double total;
    std::vector<std::string> itens;
    std::vector<std::string> historico;
    std::vector<ProdutoCarrinho> catalogoItens;

    void registrarHistorico(const std::string& evento) {
        historico.push_back(evento);
    }

    void sincronizarDescricaoItens() {
        itens.clear();
        for (size_t i = 0; i < catalogoItens.size(); ++i) {
            const ProdutoCarrinho& prod = catalogoItens[i];
            std::ostringstream oss;
            oss << prod.nome << " | Qtd: " << prod.quantidade
                << " | Unit: R$ " << std::fixed << std::setprecision(2) << prod.preco
                << " | Subtotal: R$ " << (prod.preco * prod.quantidade);
            itens.push_back(oss.str());
        }
    }

    void recalcularTotal() {
        double soma = 0.0;
        for (size_t i = 0; i < catalogoItens.size(); ++i) {
            soma += catalogoItens[i].preco * catalogoItens[i].quantidade;
        }
        total = soma;
        sincronizarDescricaoItens();
    }

    int totalUnidades() const {
        int somaQtd = 0;
        for (size_t i = 0; i < catalogoItens.size(); ++i) {
            somaQtd += catalogoItens[i].quantidade;
        }
        return somaQtd;
    }

public:
    Carrinho(const std::string& codigo, const std::string& cliente)
        : codigo(codigo), cliente(cliente), total(0.0) {
        registrarHistorico("Carrinho criado para o cliente '" + cliente + "' (Codigo: " + codigo + ").");
    }

    virtual ~Carrinho() {}

    std::string getCodigo() const { return codigo; }
    std::string getCliente() const { return cliente; }

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;

    virtual bool removerItem(const std::string& nome) {
        for (size_t i = 0; i < catalogoItens.size(); ++i) {
            if (catalogoItens[i].nome == nome) {
                double valorRemovido = catalogoItens[i].preco * catalogoItens[i].quantidade;
                catalogoItens.erase(catalogoItens.begin() + static_cast<long>(i));
                recalcularTotal();

                std::ostringstream oss;
                oss << std::fixed << std::setprecision(2);
                oss << "Item '" << nome << "' removido (Subtotal abatido: R$ " << valorRemovido
                    << " | Novo total: R$ " << total << ").";
                registrarHistorico(oss.str());
                return true;
            }
        }

        std::ostringstream oss;
        oss << "Falha ao remover '" << nome << "': item nao encontrado.";
        registrarHistorico(oss.str());
        return false;
    }

    virtual double consultarTotal() const {
        return total;
    }

    virtual void exibirCarrinho() const {
        std::cout << "\n========================================\n";
        std::cout << "Codigo:  " << codigo << "\n";
        std::cout << "Cliente: " << cliente << "\n";
        std::cout << "----------------------------------------\n";
        if (itens.empty()) {
            std::cout << "Carrinho vazio.\n";
        } else {
            for (size_t i = 0; i < itens.size(); ++i) {
                std::cout << (i + 1) << ". " << itens[i] << "\n";
            }
        }
        std::cout << "----------------------------------------\n";
        std::cout << "Total atual: R$ " << std::fixed << std::setprecision(2) << total << "\n";
        std::cout << "========================================\n";
    }

    void exibirHistorico() const {
        std::cout << "\n--- Historico de Transacoes (" << codigo << " - " << cliente << ") ---\n";
        if (historico.empty()) {
            std::cout << "Nenhuma operacao registrada.\n";
        } else {
            for (size_t i = 0; i < historico.size(); ++i) {
                std::cout << "[" << (i + 1) << "] " << historico[i] << "\n";
            }
        }
        std::cout << "-----------------------------------------------------\n";
    }
};

// ==========================================
// 4A. CLASSE CarrinhoComum
// ==========================================
class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens)
        : Carrinho(codigo, cliente), limiteItens(limiteItens > 0 ? limiteItens : 1) {
        std::ostringstream oss;
        oss << "Tipo definido: Carrinho Comum (Limite de unidades: " << this->limiteItens << ").";
        registrarHistorico(oss.str());
    }

    virtual ~CarrinhoComum() {}

    int getLimiteItens() const { return limiteItens; }

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) {
        if (qtd <= 0 || preco < 0.0) {
            registrarHistorico("Falha ao adicionar '" + nome + "': quantidade ou preco invalido.");
            return false;
        }

        int atualUnidades = totalUnidades();
        if (atualUnidades + qtd > limiteItens) {
            std::ostringstream oss;
            oss << "Limite excedido ao tentar adicionar " << qtd << "x '" << nome
                << "' (Atual: " << atualUnidades << "/" << limiteItens << " unidades).";
            registrarHistorico(oss.str());
            return false;
        }

        bool encontrou = false;
        for (size_t i = 0; i < catalogoItens.size(); ++i) {
            if (catalogoItens[i].nome == nome && catalogoItens[i].preco == preco) {
                catalogoItens[i].quantidade += qtd;
                encontrou = true;
                break;
            }
        }

        if (!encontrou) {
            ProdutoCarrinho novo;
            novo.nome = nome;
            novo.preco = preco;
            novo.quantidade = qtd;
            catalogoItens.push_back(novo);
        }

        recalcularTotal();

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "Adicionado " << qtd << "x '" << nome << "' (R$ " << preco
            << " cada) | Total: R$ " << total
            << " | Ocupacao: " << totalUnidades() << "/" << limiteItens << ".";
        registrarHistorico(oss.str());
        return true;
    }

    virtual void exibirCarrinho() const {
        std::cout << "\n[CARRINHO COMUM]";
        Carrinho::exibirCarrinho();
        std::cout << "Limite de itens: " << totalUnidades() << " / " << limiteItens << "\n";
    }
};

// ==========================================
// 4B. CLASSE CarrinhoPremium
// ==========================================
class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto; // Ex.: 0.10 = 10%

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto)
        : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto) {
        if (this->taxaDesconto < 0.0) {
            this->taxaDesconto = 0.0;
        } else if (this->taxaDesconto > 1.0) {
            this->taxaDesconto = 1.0;
        }

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1);
        oss << "Tipo definido: Carrinho Premium (Sem limite de itens | Desconto: "
            << (this->taxaDesconto * 100.0) << "%).";
        registrarHistorico(oss.str());
    }

    virtual ~CarrinhoPremium() {}

    double getTaxaDesconto() const { return taxaDesconto; }

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) {
        if (qtd <= 0 || preco < 0.0) {
            registrarHistorico("Falha ao adicionar '" + nome + "': quantidade ou preco invalido.");
            return false;
        }

        bool encontrou = false;
        for (size_t i = 0; i < catalogoItens.size(); ++i) {
            if (catalogoItens[i].nome == nome && catalogoItens[i].preco == preco) {
                catalogoItens[i].quantidade += qtd;
                encontrou = true;
                break;
            }
        }

        if (!encontrou) {
            ProdutoCarrinho novo;
            novo.nome = nome;
            novo.preco = preco;
            novo.quantidade = qtd;
            catalogoItens.push_back(novo);
        }

        recalcularTotal();

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "Adicionado " << qtd << "x '" << nome << "' (R$ " << preco
            << " cada) | Total: R$ " << total << " (Sem limite de itens).";
        registrarHistorico(oss.str());
        return true;
    }

    virtual void aplicarDesconto() {
        if (total <= 0.0) {
            registrarHistorico("Aplicacao de desconto ignorada: total zerado.");
            return;
        }

        double valorDesconto = total * taxaDesconto;
        total -= valorDesconto;
        if (total < 0.0) {
            total = 0.0;
        }

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "Desconto de " << (taxaDesconto * 100.0) << "% aplicado (-R$ "
            << valorDesconto << ") | Novo total: R$ " << total << ".";
        registrarHistorico(oss.str());
    }

    virtual void exibirCarrinho() const {
        std::cout << "\n[CARRINHO PREMIUM]";
        Carrinho::exibirCarrinho();
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "Taxa de desconto: " << (taxaDesconto * 100.0) << "% (Sem limite de itens)\n";
    }
};

// ==========================================
// 5. FUNCOES AUXILIARES E MENU INTERATIVO
// ==========================================
void limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int lerInteiro(const std::string& prompt) {
    int valor;
    while (true) {
        std::cout << prompt;
        if (std::cin >> valor) {
            limparBuffer();
            return valor;
        }
        std::cout << "Entrada invalida. Digite um numero inteiro.\n";
        limparBuffer();
    }
}

double lerDouble(const std::string& prompt) {
    double valor;
    while (true) {
        std::cout << prompt;
        if (std::cin >> valor) {
            limparBuffer();
            return valor;
        }
        std::cout << "Entrada invalida. Digite um numero valido.\n";
        limparBuffer();
    }
}

std::string lerLinha(const std::string& prompt) {
    std::string texto;
    std::cout << prompt;
    std::getline(std::cin, texto);
    return texto;
}

int selecionarCarrinho(const std::vector<Carrinho*>& carrinhos) {
    if (carrinhos.empty()) {
        std::cout << "\nNenhum carrinho cadastrado ainda.\n";
        return -1;
    }

    std::cout << "\n--- Carrinhos Cadastrados ---\n";
    for (size_t i = 0; i < carrinhos.size(); ++i) {
        const Carrinho* c = carrinhos[i];
        const CarrinhoPremium* premium = dynamic_cast<const CarrinhoPremium*>(c);
        std::string tipoStr = (premium != NULL) ? "Premium" : "Comum";
        std::cout << (i + 1) << ") [" << c->getCodigo() << "] "
                  << c->getCliente() << " (" << tipoStr << ")\n";
    }

    int escolha = lerInteiro("Escolha o numero do carrinho: ");
    if (escolha < 1 || static_cast<size_t>(escolha) > carrinhos.size()) {
        std::cout << "Indice de carrinho invalido.\n";
        return -1;
    }
    return escolha - 1;
}

int main() {
    std::vector<Carrinho*> carrinhos;
    bool executando = true;

    while (executando) {
        std::cout << "\n================ LOJA VIRTUAL - CARRINHO (POO) ================\n";
        std::cout << "1. Cadastrar carrinho (Comum ou Premium)\n";
        std::cout << "2. Adicionar produto ao carrinho\n";
        std::cout << "3. Remover produto do carrinho\n";
        std::cout << "4. Consultar total do carrinho\n";
        std::cout << "5. Aplicar desconto (Carrinho Premium)\n";
        std::cout << "6. Exibir carrinho\n";
        std::cout << "7. Exibir historico de transacoes\n";
        std::cout << "0. Sair\n";
        std::cout << "===============================================================\n";

        int opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: {
                std::cout << "\nTipo de carrinho:\n1) Carrinho Comum\n2) Carrinho Premium\n";
                int tipo = lerInteiro("Tipo: ");
                std::string codigo = lerLinha("Codigo do carrinho: ");
                std::string cliente = lerLinha("Nome do cliente: ");

                if (tipo == 1) {
                    int limite = lerInteiro("Limite maximo de unidades: ");
                    carrinhos.push_back(new CarrinhoComum(codigo, cliente, limite));
                    std::cout << "Carrinho Comum cadastrado com sucesso!\n";
                } else if (tipo == 2) {
                    double perc = lerDouble("Taxa de desconto em % (ex.: 10 para 10%): ");
                    carrinhos.push_back(new CarrinhoPremium(codigo, cliente, perc / 100.0));
                    std::cout << "Carrinho Premium cadastrado com sucesso!\n";
                } else {
                    std::cout << "Tipo invalido.\n";
                }
                break;
            }
            case 2: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    IOperacoesCarrinho* op = carrinhos[idx];
                    std::string nome = lerLinha("Nome do produto: ");
                    double preco = lerDouble("Preco unitario (R$): ");
                    int qtd = lerInteiro("Quantidade: ");

                    if (op->adicionarItem(nome, preco, qtd)) {
                        std::cout << "Produto adicionado com sucesso!\n";
                    } else {
                        std::cout << "Nao foi possivel adicionar o produto (verifique limite ou dados).\n";
                    }
                }
                break;
            }
            case 3: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    IOperacoesCarrinho* op = carrinhos[idx];
                    std::string nome = lerLinha("Nome do produto a remover: ");
                    if (op->removerItem(nome)) {
                        std::cout << "Produto removido com sucesso!\n";
                    } else {
                        std::cout << "Produto nao encontrado no carrinho.\n";
                    }
                }
                break;
            }
            case 4: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    const IOperacoesCarrinho* op = carrinhos[idx];
                    std::cout << "Total atual do carrinho: R$ "
                              << std::fixed << std::setprecision(2)
                              << op->consultarTotal() << "\n";
                }
                break;
            }
            case 5: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    IDesconto* desc = dynamic_cast<IDesconto*>(carrinhos[idx]);
                    if (desc != NULL) {
                        desc->aplicarDesconto();
                        std::cout << "Desconto aplicado! Novo total: R$ "
                                  << std::fixed << std::setprecision(2)
                                  << carrinhos[idx]->consultarTotal() << "\n";
                    } else {
                        std::cout << "Este carrinho nao possui interface IDesconto (apenas Carrinho Premium).\n";
                    }
                }
                break;
            }
            case 6: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    const IOperacoesCarrinho* op = carrinhos[idx];
                    op->exibirCarrinho();
                }
                break;
            }
            case 7: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    carrinhos[idx]->exibirHistorico();
                }
                break;
            }
            case 0:
                executando = false;
                std::cout << "Encerrando o sistema...\n";
                break;
            default:
                std::cout << "Opcao invalida.\n";
                break;
        }
    }

    for (size_t i = 0; i < carrinhos.size(); ++i) {
        delete carrinhos[i];
    }
    carrinhos.clear();

    return 0;
}