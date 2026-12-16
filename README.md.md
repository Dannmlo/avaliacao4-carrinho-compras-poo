# Sistema de Carrinho de Compras (POO em C++)

Projeto desenvolvido para a **Avaliação IV** da disciplina de **Linguagem de Programação 1 (2026.2)** do curso de **Ciência da Computação** no **IFCE — Campus Tianguá**.

- **Professor:** Evandro de Lima Rodrigues
- **Aluno:** Antonio Marcos Daniel Macedo de Melo (S2)

## Visão Geral

O sistema simula o carrinho de compras de uma loja virtual aplicando **Programação Orientada a Objetos (POO)** em C++:

- **Interfaces (classes abstratas puras):**
  - `IOperacoesCarrinho`: define o contrato de operações básicas (`adicionarItem`, `removerItem`, `consultarTotal` e `exibirCarrinho`).
  - `IDesconto`: define o contrato de desconto (`aplicarDesconto`).
- **Herança e Classe Abstrata:**
  - `Carrinho`: classe base abstrata que implementa `IOperacoesCarrinho` e concentra os atributos e comportamentos comuns (`codigo`, `cliente`, `total`, `itens`, `historico` e registro de transações).
  - `CarrinhoComum`: herda de `Carrinho`, respeita um limite máximo de unidades e não aplica desconto.
  - `CarrinhoPremium`: herda de `Carrinho` e realiza `IDesconto`, permitindo adicionar itens sem o limite do carrinho comum e aplicando desconto percentual sobre o total.
- **Polimorfismo e Histórico:**
  - O menu interativo manipula instâncias por meio de ponteiros polimórficos (`IOperacoesCarrinho*`, `IDesconto*` via `dynamic_cast` e `Carrinho*`) e registra cada ação no histórico de transações.

## Estrutura do Repositório

```text
├── main.cpp          # Implementação completa (interfaces, classes e menu interativo)
├── README.md         # Guia geral do projeto e instruções de execução
└── DOCUMENTACAO.md   # Documentação técnica detalhada (UML, regras e decisões de projeto)
```

## Como Compilar e Executar

### Via terminal (`g++`)

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o carrinho_poo
./carrinho_poo
```

Também é compatível com padrões anteriores a partir do C++11 (`-std=c++11`).

### Via compilador online (ex.: OnlineGDB)

1. Cole o conteúdo de `main.cpp` no editor.
2. Selecione o padrão **C++17** (ou superior) nas configurações da linguagem.
3. Clique em **Run** e interaja pelo menu no console.

## Resumo das Funcionalidades do Menu

- `1` — Cadastrar carrinho (`CarrinhoComum` ou `CarrinhoPremium`)
- `2` — Adicionar produto ao carrinho
- `3` — Remover produto do carrinho
- `4` — Consultar total do carrinho
- `5` — Aplicar desconto (`CarrinhoPremium`)
- `6` — Exibir carrinho
- `7` — Exibir histórico de transações
- `0` — Sair