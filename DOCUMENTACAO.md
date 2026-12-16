# Documentação Técnica — Carrinho de Compras (Avaliação IV)

## 1. Arquitetura e Mapeamento do Modelo UML

O projeto segue a estrutura orientada a objetos especificada na atividade:

- **`IOperacoesCarrinho` (Interface):**
  - `bool adicionarItem(const std::string& nome, double preco, int qtd) = 0`
  - `bool removerItem(const std::string& nome) = 0`
  - `double consultarTotal() const = 0`
  - `void exibirCarrinho() const = 0`
  - Possui destrutor virtual (`virtual ~IOperacoesCarrinho() {}`) para destruição segura via ponteiro base.

- **`IDesconto` (Interface):**
  - `void aplicarDesconto() = 0`
  - Implementada por `CarrinhoPremium`.

- **`Carrinho` (Classe Abstrata):**
  - Realiza `IOperacoesCarrinho`.
  - Atributos protegidos (`protected`): `codigo`, `cliente`, `total`, `itens` (`std::vector<std::string>`) e `historico` (`std::vector<std::string>`), além de `catalogoItens` (`std::vector<ProdutoCarrinho>`) para controle estruturado de nome, preço unitário e quantidade.
  - Mantém `adicionarItem` puramente virtual (`= 0`) para que cada subclasse aplique sua própria regra de capacidade/comportamento, e implementa `removerItem`, `consultarTotal`, `exibirCarrinho` e `exibirHistorico`.

- **`CarrinhoComum` (Subclasse Concreta):**
  - Herda publicamente de `Carrinho`.
  - Possui o atributo privado `limiteItens` (`int`).
  - Sobrescreve `adicionarItem` impedindo ultrapassar `limiteItens` (considerando o total de unidades no carrinho) e sobrescreve `exibirCarrinho` exibindo a ocupação em relação ao limite.

- **`CarrinhoPremium` (Subclasse Concreta):**
  - Herda publicamente de `Carrinho` e realiza `IDesconto`.
  - Possui o atributo privado `taxaDesconto` (`double`, armazenado em fração decimal, ex.: `0.10` para `10%`).
  - Sobrescreve `adicionarItem` sem impor o limite do carrinho comum e implementa `aplicarDesconto()`, reduzindo `total` proporcionalmente à taxa e registrando a operação no histórico.

## 2. Regras de Negócio Implementadas

- **Limite no `CarrinhoComum`:** bloqueia adições que excedam `limiteItens` e registra a tentativa no histórico.
- **Sem limite no `CarrinhoPremium`:** permite adicionar produtos sem restrição de quantidade máxima do carrinho comum.
- **Atualização do total:** `adicionarItem` e `removerItem` recalculam o `total` e atualizam a listagem formatada em `itens`.
- **Desconto restrito ao `CarrinhoPremium`:** no menu, a opção de desconto utiliza `dynamic_cast<IDesconto*>` para verificar se o carrinho selecionado implementa `IDesconto`. Caso seja um `CarrinhoComum`, o sistema informa que a operação não se aplica.
- **Histórico de transações:** criação do carrinho, definição do tipo, adições (sucesso, falha por dados inválidos ou limite excedido), remoções (sucesso ou item inexistente) e aplicação de desconto são armazenados em `historico`.

## 3. Decisões de Implementação

- **Arquivo único (`main.cpp`):** facilita a compilação rápida pelo professor tanto localmente quanto em ambientes online (como o OnlineGDB), mantendo os blocos claramente separados por comentários.
- **Compatibilidade C++:** evita recursos exclusivos de versões mais novas no código principal, garantindo compilação limpa em C++11, C++14 e C++17.
- **Rastreamento de itens:** o `ProdutoCarrinho` permite calcular subtotais exatos (`preco * quantidade`) e remover itens por nome atualizando o `total` sem inconsistências, mantendo o `std::vector<std::string> itens` sincronizado para exibição.