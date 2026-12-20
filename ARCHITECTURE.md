# BikeRent | Arquitetura e trabalho em equipa

Referência verificada em 20/12/2026 · [main em 6f70fe0f](https://gitlab.com/SrPadoUwU/bikerent/-/tree/6f70fe0f880aa8fc700a34f5ce4a53dc06bd7bc1) · C11

**Antes de escrever código**, consulta a tarefa, os cabeçalhos da tua branch e as alterações em curso. Se duas pessoas precisarem de mudar a mesma estrutura, combinem primeiro uma única definição. Uma integração sem conflitos de texto pode deixar duas versões incompatíveis da mesma regra.

As secções 1 a 3 descrevem a versão publicada. As restantes propõem um acordo de trabalho para a equipa. Os nomes de módulos futuros são sugestões. O enunciado orienta os requisitos e os ficheiros da revisão em uso mostram o que já existe.

## 1. O que funciona hoje

O BikeRent é uma aplicação de terminal. `main.c` chama `run_main_menu()`, que apresenta o cabeçalho, lê um inteiro e encaminha a escolha. Depois de cada operação, o controlo volta ao menu principal.

| Opção | Função em `menus.c` | Comportamento observado no código |
|---|---|---|
| 1 · Registar aluguer | `show_menu1()` | Mostra quatro tipos e lê um inteiro. Falta validar o intervalo, selecionar uma bicicleta e registar o aluguer. |
| 2 · Registar devolução | `show_menu2()` | O contador local `bikeRented` começa sempre a zero. A mensagem de ausência de alugueres aparece mesmo com registos A no ficheiro. |
| 3 · Consultar bicicletas | `show_menu3()` | Aloca o vetor, carrega os dados, mostra páginas e liberta o vetor. A e D navegam, Q volta. Aceita minúsculas. |
| 0 · Sair | `run_main_menu()` | Termina o ciclo. O fim da entrada também permite sair. |

**Consequência para o grupo** — alterar uma bicicleta num vetor temporário do menu 1 não muda o que aparece no menu 3. Cada consulta volta a ler o ficheiro. Resolvam a partilha do estado antes de ligar alugueres e devoluções à interface.

## 2. Onde fica cada responsabilidade

| Ficheiros | Responsabilidade atual | Ao acrescentar código |
|---|---|---|
| `main.c` | Arranque e retorno ao sistema | Manter curto. É o ponto natural para gerir recursos que duram toda a sessão. |
| `menus.h`, `menus.c` | Cabeçalho, navegação, mensagens, interação e paginação | Recolher opções, chamar operações e apresentar resultados. Evitar cálculos de preços ou parsing de ficheiros aqui. |
| `bike.h`, `bike.c` | Tipo `Bike` e carregamento de bicicletas | Concentrar aqui a representação e o acesso à frota. Reutilizar o carregador. |
| `input.h`, `input.c` | Leitura validada de linhas de `stdin` e pausa | Reutilizar as funções existentes. Validar o significado da escolha no módulo que conhece a operação. |
| `terminal.h`, `terminal.c` | Limpeza ANSI e altura do terminal via `ioctl` | Isolar dependências do sistema. A altura de recurso é 24 linhas. |
| `config.h` | `CAPACIDADE_MAX` = 100, `BIKES_FILE` e `RESERVED_LINES` = 12 | Evitar cópias destes valores nos menus. |
| `Makefile` | Compila os cinco ficheiros C, liga o executável e acompanha dependências dos cabeçalhos | Adicionar cada novo ficheiro C a `SRCS` uma vez. Não incluir ficheiros C com `#include`. |
| `.gitignore` | Exclui `/compiled/` | Manter executáveis e objetos fora dos commits. |
| `README.md` | Modelo inicial do GitLab | Reservar para instruções rápidas de utilização. Manter as decisões de arquitetura neste guia. |

### Contratos a preservar

- `int load_bikes(const char *path, Bike *bikes, int max_bikes)` recebe memória do chamador. Devolve −1 para argumentos inválidos ou falha ao abrir, 0 se não leu registos, ou a quantidade carregada. Usar apenas os índices de 0 até `total - 1`. O chamador liberta a memória que alocou.
- `bool read_int(int *value)` e `bool read_char(char *value)` escrevem o resultado em caso de sucesso. Só usar o valor quando a função devolver verdadeiro. Um inteiro válido como 99 ainda pode ser uma opção inválida. Em ciclos, distinguir entrada inválida de `feof(stdin)` para evitar repetir indefinidamente.
- `wait_for_enter()` consome até à próxima mudança de linha ou EOF. As leituras normais já consomem a linha. Evitar um segundo `getchar()` para a mesma pausa.
- `show_bikes_paginated(const Bike *bikes, int totalbikes)` é privada de `menus.c`. Recebe uma vista de leitura com total positivo. Recalcula a capacidade da página pela altura disponível e avisa quando não cabe nenhuma linha. Não liberta os dados.
- `clear_screen()` e `get_terminal_height()` são a interface para o terminal. A implementação usa cabeçalhos POSIX. Confirmar a compatibilidade antes de assumir suporte a Windows nativo.

## 3. Ficheiros de dados

Executar a partir da raiz do projeto. O caminho de `BIKES_FILE` é relativo à pasta de execução.

### Bicicletas_instalacao

Sem cabeçalho. Exemplo real de uma linha — `3 INFANTIL M`.

| Campo | Em `Bike` | Cuidados |
|---|---|---|
| Identificador | `int id` | Procurar pelo campo. A ordem no vetor não garante o ID. |
| Tipo | `char type[16]` | Até 15 caracteres mais o terminador. Comparar o conteúdo com `strcmp`. |
| Estado | `char status` | Um carácter. Os dados contêm D, A e M. Centralizar a interpretação e as transições. |

A amostra tem 100 registos, com 58 D, 26 A e 16 M. Estes números servem para testar a amostra original. Nunca os usar como contadores fixos.

O carregador usa `fscanf` com `%d %15s %c`. Para ao atingir o limite ou quando não consegue converter os três campos. Pode devolver uma leitura parcial. Não verifica IDs repetidos nem valida estados e tipos. Uma contagem positiva por si só não garante um ficheiro íntegro.

### Tarifario_instalacao

Tem cabeçalho e três colunas. Ainda não existe leitor ligado ao programa.

| Tipo exato | Preço por hora | Preço por dia |
|---|---:|---:|
| BTT | 1.00 | 6.00 |
| ESTRADA | 1.50 | 8.00 |
| ELETRICA | 3.00 | 15.00 |
| INFANTIL | 0.75 | 4.00 |

Ao desenvolver o leitor, tratar o cabeçalho e usar as chaves do ficheiro. O rótulo “Electrica” do menu corresponde a `ELETRICA`. Fazer esta conversão num único sítio. Ler preços do ficheiro e confirmar no enunciado como tratar horas incompletas e dias. Não deduzir a fórmula apenas pelas colunas.

## 4. Como dividir o próximo trabalho

**Proposta para duas pessoas.** Registem os nomes na tarefa antes de começar. A pessoa que integra coordena os pontos partilhados. Quem implementa uma funcionalidade pode desenvolver e testar o seu módulo em paralelo.

| Frente | Responsável sugerido | Âmbito | Resultado verificável |
|---|---|---|---|
| Frota durante a sessão | Pessoa A | `bike.c`, `bike.h`, `main.c` e passagem da frota em `menus.c/.h` | A consulta usa a mesma frota durante toda a execução. |
| Tarifário | Pessoa B | Novo par `tarifario.c/.h` após acordo sobre a interface | Ler os quatro tipos, pesquisar um tipo e comunicar erros sem depender dos menus. |
| Integração | Pessoa A ou responsável combinado | `Makefile`, `config.h`, ligação aos menus | Compilação completa com os módulos das duas pessoas. |
| Aluguer e devolução | Dividir após definir o registo comum | Uma pessoa por operação, com um único contrato para o aluguer ativo | Alugar, consultar, devolver e voltar a consultar na mesma sessão. |

### A transição para uma frota partilhada

Há um rascunho local com `Fleet`, `fleet_init`, `fleet_load` e `fleet_free`. Estes símbolos ainda não fazem parte da revisão de referência. Antes de criar outro gestor de bicicletas, verificar se a alteração já entrou na branch de trabalho.

1. Acordar quem cria a frota, o que acontece quando o carregamento falha e quem liberta os recursos. Uma opção é criar em `main`, carregar uma vez e libertar ao sair, incluindo nos caminhos de erro após a alocação.
2. Passar a mesma frota aos menus. Consulta recebe acesso de leitura. As operações que alteram o estado precisam de acesso de escrita controlado. Evitar remover `const` com conversões forçadas.
3. Ao migrar a consulta, retirar em conjunto a alocação, a leitura e o `free` locais de `show_menu3`. Reutilizar a paginação. Libertar ali uma frota partilhada deixaria os outros menus com memória inválida.
4. Definir o que identifica um aluguer ativo e como tratar os estados A existentes no arranque. O ficheiro de bicicletas não contém hora de início nem cliente. Não inventar esses dados para calcular uma devolução.
5. Combinar separadamente o que sobrevive ao encerramento. Partilhar memória durante uma sessão não grava alterações em disco. Preservar os ficheiros de instalação durante os testes.

### Exemplo de conflito que o Git pode aceitar

A pessoa A cria uma pesquisa de bicicleta por ID em `bike.c`. A pessoa B escreve outra em devoluções e assume que a posição é `id - 1`. Os ficheiros integram sem conflito, mas basta reordenar os dados para devolver a bicicleta errada. A solução é acordar uma única pesquisa, definir o resultado para ID inexistente e testá-la com IDs fora de ordem.

## 5. Acordo antes de editar

Copiar este bloco para a issue ou para o chat do grupo.

```text
Tarefa e responsável:
Branch e commit de partida:
Resultado esperado e exemplo de utilização:
Ficheiros ou funções que vou alterar:
Funções existentes que vou reutilizar:
Interface partilhada, parâmetros, erros e responsabilidade pela memória:
Dependências de outras tarefas e quem integra:
O que fica fora desta alteração:
Como vou testar:
```

- Pesquisar primeiro definições e chamadas com `git grep -n -E 'Bike|Fleet|load_bikes|show_menu[123]'`. Consultar também as tarefas abertas e as branches dos colegas. Uma pesquisa local só mostra o código disponível nessa cópia.
- Se o mesmo ficheiro for necessário para duas tarefas, dividir por função e nomear uma pessoa para ligar tudo. Se ambos precisarem de reescrever a mesma função, integrar a primeira alteração antes da segunda.
- Antes de mover, dividir, juntar ou renomear ficheiros, publicar a proposta com motivo, chamadas afetadas e responsável pela migração. Enquanto se decide, continuar nas partes independentes.
- Para uma API partilhada, combinar primeiro o `.h`, incluindo erros e duração dos dados. Atualizar declaração, definição e chamadas de forma coerente. Manter auxiliares internos como `static`. Seguir o estilo atual de funções em `snake_case` e tipos como `Bike`.
- Se duas propostas forem incompatíveis, registar a decisão e atualizar este guia na mesma alteração. Evitar manter duas implementações “temporárias” na versão integrada.

## 6. Branches e integração

O workflow `.github/workflows/gitlab-sync.yml` envia a `main` do GitHub para a `main` do GitLab em pushes nessa branch. Também permite execução manual. Não há sincronização inversa nesse workflow. Um commit exclusivo na `main` do GitLab pode fazer o próximo push automático falhar por divergência.

**Fluxo recomendado enquanto este workflow estiver ativo** — integrar no GitHub por Pull Request e confirmar depois a cópia no GitLab. Se o grupo escolher integrar no GitLab, combinar primeiro como reconciliar os dois remotos. Não fazer merge da mesma funcionalidade separadamente nos dois serviços.

Na revisão consultada, a `modularização` do GitLab está em `2e8f7212`. A `main` já contém a modularização mais recente. Verificar sempre a origem e a base antes de criar a branch.

```sh
git remote -v
git status -sb
git fetch origin
git log -1 --oneline origin/main
```

Exemplo para uma cópia limpa em que `origin` aponta para o repositório de integração escolhido e a base acordada é `main`.

```sh
git switch -c feature/tarifario origin/main
# Após implementar e testar
git diff --check
git add tarifario.c tarifario.h
git diff --cached
git commit -m "Implementa leitura e pesquisa do tarifário"
git push -u origin feature/tarifario
```

Se houver alterações locais, preservá-las antes de mudar de base. Incluir no commit os restantes ficheiros acordados que sejam necessários para compilar. Na revisão, indicar o que mudou, como testar e se há dependências por integrar. Rever também regras repetidas e mudanças de comportamento, mesmo quando o Git aceita o merge automaticamente.

## 7. Compilação e verificação

Na raiz, com `make` e um compilador C11 disponível como `cc`:

```sh
make clean
make
make run
```

O executável é `./compiled/main`. O Makefile usa `-Wall -Wextra -std=c11` e gera dependências com `-MMD -MP`. Não existe um alvo de testes nesta revisão.

Teste rápido da interface, sem alterar os dados:

```sh
printf 'abc\n3\nd\na\nq\n0\n' | ./compiled/main
```

Esperar rejeição de `abc`, abertura da consulta, avanço se houver mais páginas, regresso, saída da consulta e fim do programa. Com altura de recurso de 24 linhas, cabem 12 bicicletas por página e os 100 registos ocupam 9 páginas.

| Área | Verificações antes de integrar |
|---|---|
| Entrada | Linha vazia, inteiro excessivo, texto após número, opção fora do menu e EOF. |
| Consulta | A na primeira página, D na última, Q, terminal baixo e última página incompleta. |
| Dados | Em cópias de teste, experimentar ficheiro ausente, vazio, registo inválido a meio e capacidade inferior ao total. |
| Tarifário futuro | Cabeçalho, quatro tipos, chave desconhecida, valores inválidos e preço decimal. |
| Operações futuras | Recusar aluguer duplicado, manutenção e devolução repetida. Confirmar que uma falha deixa os dados coerentes. |

## 8. Instruções para assistentes de IA

Cola o texto abaixo no início da tarefa e preenche os campos. Se a IA não tiver acesso ao repositório, fornece este documento, os cabeçalhos e os ficheiros relevantes da mesma revisão.

> Lê ARCHITECTURE.md e verifica a branch, o estado local, os cabeçalhos, as implementações e os locais de chamada antes de editar. A minha tarefa é [objetivo]. Posso alterar [ficheiros e funções]. O colega está a trabalhar em [âmbito reservado]. Começa por indicar o que já existe e o que vais reutilizar. Distingue propostas deste guia de código já implementado. Se precisares de mudar uma interface partilhada, mover ficheiros ou duplicar uma função, explica a incompatibilidade e pede uma decisão antes dessa parte. Preserva as alterações locais dos colegas. Limita o diff à tarefa. Compila, testa os casos relevantes e resume os ficheiros alterados, os resultados e o que ficou por verificar.

**Critério de conclusão** — o colega consegue explicar a alteração, compilar a partir da base combinada e reproduzir o teste sem depender de ficheiros privados ou alterações locais de outra pessoa.
