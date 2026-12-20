# BikeRent | Arquitetura e trabalho em equipa

Referência de 20/12/2026 · `docs/arquitetura-bikerent` com frota em memória · C11

**Antes de escrever código**, consulta a tarefa, os cabeçalhos da tua branch e as alterações em curso. Se duas pessoas precisarem de mudar a mesma estrutura, combinem primeiro uma única definição. Uma integração sem conflitos de texto pode deixar duas versões incompatíveis da mesma regra.

As secções 1 a 3 descrevem a versão publicada. As restantes propõem um acordo de trabalho para a equipa. Os nomes de módulos futuros são sugestões. O enunciado orienta os requisitos e os ficheiros da revisão em uso mostram o que já existe.

## Estado dos 17 requisitos

Enunciado de Algoritmos e Programação 2026/27, páginas 1–4. Avaliação da versão indicada acima. A branch `modularização` está numa revisão anterior. Alterações locais dos colegas ficam fora desta contagem.

**🟢 1 completo · 🟡 3 parciais · 🔴 13 por implementar.** As cores indicam cobertura funcional. Não representam a classificação da docente. Amarelo inclui menus ainda sem lógica de negócio.

| Nº | Estado | Requisito | Evidência e condição para concluir |
|---|---|---|---|
| 1 | 🟡 | Instalar a frota | `main` carrega a frota uma vez por execução. Falta distinguir instalação de reinício, validar os registos e detetar excesso de capacidade. |
| 2 | 🔴 | Instalar o tarifário | Existe o ficheiro. Falta ignorar o cabeçalho, validar e guardar os dois preços de cada um dos quatro tipos. |
| 3 | 🔴 | Retomar sessão | Distinguir instalação de arranque normal. Reabrir os binários e verificar que o histórico e os estados sobrevivem ao reinício. |
| 4 | 🔴 | Contadores no menu | Mostrar D, A e M em cada retorno ao menu. A soma deve corresponder à frota carregada. |
| 5 | 🟡 | Levantamento | A opção 1 lê o tipo. Validar, atribuir automaticamente uma bicicleta disponível desse tipo, passar D → A e emitir talão com número do aluguer, bicicleta e data/hora inicial. Sem disponibilidade, manter os dados. |
| 6 | 🟡 | Devolução | A opção 2 usa um contador fixo a zero. Localizar o aluguer ativo, calcular o preço, fechar o registo, passar A → D e emitir talão final. Impedir dupla cobrança. |
| 7 | 🔴 | Consulta por número | Procurar pelo número do aluguer, incluindo ativos e terminados. Testar número inexistente. |
| 8 | 🔴 | Cancelamento | Anular um levantamento feito por engano e repor A → D. Não contar o cancelamento como devolução paga. |
| 9 | 🔴 | Manutenção | Registar avaria (a), revisão periódica (r) ou outro (o). Permitir D → M → D e proteger bicicletas alugadas. |
| 10 | 🟢 | Frota paginada | Opção 3 verificada com os 100 registos, tipo e estado, em 9 páginas. A e D navegam e Q regressa. Voltar à opção 3 reutiliza a frota em memória. |
| 11 | 🔴 | Alugueres por dia | Pedir uma data válida e listar os alugueres desse dia. Testar também um dia vazio. |
| 12 | 🔴 | Alugueres em curso | Listar os levantamentos ainda por devolver. Após devolução ou cancelamento, retirar da lista. |
| 13 | 🔴 | Faturação entre datas | Somar os valores faturados no intervalo. Testar limites, datas invertidas e intervalos sem pagamentos. |
| 14 | 🔴 | Tipo mais alugado | Contar por tipo no intervalo pedido. Definir o comportamento em caso de empate ou ausência de dados. |
| 15 | 🔴 | Duração média | Usar minutos reais dos alugueres terminados, no total e por tipo. Tratar grupos vazios sem dividir por zero. |
| 16 | 🔴 | Exportar listagens | Permitir escolher o nome do TXT em todas as listagens, incluindo a frota. Exportar o resultado completo, mesmo com várias páginas. |
| 17 | 🔴 | Gravar em binário | Guardar todos os dados a pedido e ao sair. Testar falhas de escrita e reabertura pelo requisito 3. |

### Decisões antes de integrar

**Capacidade.** O ficheiro contém 100 bicicletas e `config.h` fixa 100. O enunciado só permite 30 a 70. Confirmar com a docente qual a amostra a usar e como tratar o excesso. Preservar o original. Para testar, usar uma cópia dentro do limite e outra com uma bicicleta a mais.

**Histórico inicial.** Há 26 bicicletas A sem número de aluguer nem hora de levantamento no texto. Confirmar como tratar estas devoluções. Inventar horas alteraria a faturação e as médias. Os 16 registos M também não indicam o motivo.

**Personalização 🔴** — calcular NN pela média dos números de aluno arredondada à unidade, seguida de resto por 100. Registar NN e resultados no TXT do grupo e no relatório. Centralizar as constantes em `config.h`.

| Constante | Cálculo |
|---|---|
| `CAPACIDADE_MAX` | `30 + (NN % 5) * 10` |
| `LIMIAR_DIARIO` | `6 + (NN % 3)` horas |
| `DESCONTO_LONGA_DURACAO` | `5 + (NN % 4) * 5` por cento |

### Preço e testes de fronteira

Arredondar a duração por excesso para obter H em horas. Abaixo do limiar, multiplicar H pelo preço horário e aplicar o desconto apenas se H ≥ 4. A partir do limiar, multiplicar o preço diário pelo número de dias, arredondando H/24 por excesso. Não aplicar o desconto horário à diária.

| Duração BTT | Resultado esperado com o tarifário do repositório |
|---|---|
| 1 h 05 | 2,00 € |
| 3 h e 3 h 01 | 3,00 € e 4,00 € com o desconto do grupo, respetivamente |
| Exatamente o limiar e 24 h | 6,00 € em ambos os casos |
| 24 h 01 | 12,00 € |

### Como ligar os módulos futuros

1. **Sessão e dados** — carregar frota e tarifas na instalação ou restaurar o estado guardado. Partilhar a mesma sessão com os menus. Definir em conjunto o formato dos binários antes de implementar leitura e escrita.
2. **Operações** — manter um registo por aluguer com número, ID da bicicleta, tipo, início, fim, situação e valor cobrado. Uma única operação deve atualizar o registo e a bicicleta. Manter o motivo de manutenção associado à bicicleta.
3. **Consultas** — ler o histórico sem o modificar. Combinar a data de referência de cada filtro e os limites dos intervalos. Reutilizar os mesmos resultados no ecrã e no TXT.
4. **Verificação** — levantar, consultar, guardar, reiniciar, devolver e confirmar o talão, os contadores, a faturação e a média. Repetir com cancelamento e manutenção. Ao mudar uma cor, anotar a revisão e o teste efetuado.

### Normas e entrega

- 🟢 Divisão em módulos C11, compilação com avisos ativos e memória dinâmica durante a sessão.
- 🟡 Rever inicialização na declaração, validação de parâmetros e entradas, constantes, repetição, estado global e comentários antes de seleções, ciclos e operações não óbvias. Documentar os valores válidos dos campos.
- **A confirmar com o grupo** — relatório PDF até 10 páginas da introdução à conclusão, com funcionalidades realizadas e em falta. Vídeo até 3 minutos. Juntar identificação TXT, fontes, listagens TXT e binários de utilização num único `GRNN.zip` conforme o nome do grupo. Um elemento submete no Moodle. Todos participam na defesa individual.
- O enunciado admite IA para apoio à aprendizagem e exclui a geração direta da solução. Usar o guia para rever decisões e preparar a explicação de cada função.

## 1. O que funciona hoje

Ao arrancar, `main` cria uma `Fleet`, reserva o vetor com `fleet_init` e chama `fleet_load` uma única vez. Se a reserva falhar ou nenhum registo for carregado, o programa comunica o erro e termina antes do menu. Quando a reserva já ocorreu, `main` liberta a memória antes de sair.

```text
main
  ├─ fleet_init → fleet_load → load_bikes
  ├─ run_main_menu(&fleet)
  │    └─ opção 3 → show_menu3(fleet) → show_bikes_paginated(fleet)
  └─ fleet_free
```

| Opção | Função em `menus.c` | Comportamento observado no código |
|---|---|---|
| 1 · Registar aluguer | `show_menu1()` | Mostra quatro tipos e lê um inteiro. Falta validar o intervalo, selecionar uma bicicleta e registar o aluguer. |
| 2 · Registar devolução | `show_menu2()` | O contador local `bikeRented` começa sempre a zero. A mensagem de ausência de alugueres aparece mesmo com registos A no ficheiro. |
| 3 · Consultar bicicletas | `show_menu3()` | Apresenta a frota recebida do menu principal. A e D navegam, Q volta. Aceita minúsculas. |
| 0 · Sair | `run_main_menu()` | A opção 0 ou o fim da entrada devolve o controlo a `main`, que chama `fleet_free`. |

As opções 1 e 2 ainda não recebem a frota. Quando forem integradas, devem atualizar os mesmos registos que a opção 3 apresenta. Ao reiniciar, o programa volta a ler o ficheiro de instalação. Ainda não guarda alterações em disco.

## 2. Onde fica cada responsabilidade

| Ficheiros | Responsabilidade atual | Ao acrescentar código |
|---|---|---|
| `main.c` | Criação, carregamento e libertação da frota | Manter a gestão da memória no arranque e na saída. |
| `menus.h`, `menus.c` | Cabeçalho, navegação, mensagens, interação e paginação | Recolher opções, chamar operações e apresentar resultados. Evitar cálculos de preços ou parsing de ficheiros aqui. |
| `bike.h`, `bike.c` | Tipos `Bike` e `Fleet`, alocação e leitura | Concentrar aqui a representação e o acesso à frota. Reutilizar o carregador. |
| `input.h`, `input.c` | Leitura validada de linhas de `stdin` e pausa | Reutilizar as funções existentes. Validar o significado da escolha no módulo que conhece a operação. |
| `terminal.h`, `terminal.c` | Limpeza ANSI e altura do terminal via `ioctl` | Isolar dependências do sistema. A altura de recurso é 24 linhas. |
| `config.h` | `CAPACIDADE_MAX` = 100, `BIKES_FILE` e `RESERVED_LINES` = 12 | Evitar cópias destes valores nos menus. |
| `Makefile` | Compila os cinco ficheiros C, liga o executável e acompanha dependências dos cabeçalhos | Adicionar cada novo ficheiro C a `SRCS` uma vez. Não incluir ficheiros C com `#include`. |
| `.gitignore` | Exclui `/compiled/` | Manter executáveis e objetos fora dos commits. |
| `README.md` | Modelo inicial do GitLab | Reservar para instruções rápidas de utilização. Manter as decisões de arquitetura neste guia. |

### Contratos a preservar

- `Fleet.bikes` aponta para o vetor. `capacity` indica o espaço reservado e `total` indica quantos elementos podem ser consultados. `fleet_init` reserva o vetor com `calloc` e começa com zero registos.
- `fleet_load` chama `load_bikes`, atualiza `total` e devolve a contagem ou −1 em caso de erro. `fleet_free` liberta o vetor, coloca o ponteiro a `NULL` e repõe os contadores a zero.
- `run_main_menu` e `show_menu3` recebem `const Fleet *`. O ponteiro é emprestado. Estes menus não libertam a frota. O qualificador protege os campos de `Fleet`, mas ainda permite escrever nos elementos apontados por `bikes`.
- `int load_bikes(const char *path, Bike *bikes, int max_bikes)` recebe memória do chamador. Devolve −1 para argumentos inválidos ou falha ao abrir, 0 se não leu registos, ou a quantidade carregada. Usar apenas os índices de 0 até `total - 1`. O chamador liberta a memória que alocou.
- `bool read_int(int *value)` e `bool read_char(char *value)` escrevem o resultado em caso de sucesso. Só usar o valor quando a função devolver verdadeiro. Um inteiro válido como 99 ainda pode ser uma opção inválida. Em ciclos, distinguir entrada inválida de `feof(stdin)` para evitar repetir indefinidamente.
- `wait_for_enter()` consome até à próxima mudança de linha ou EOF. As leituras normais já consomem a linha. Evitar um segundo `getchar()` para a mesma pausa.
- `show_bikes_paginated(const Fleet *fleet)` é privada de `menus.c`. Recebe uma vista de leitura com total positivo. Recalcula a capacidade da página pela altura disponível e avisa quando não cabe nenhuma linha. Não liberta os dados.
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
| Validação da frota | Pessoa A | `bike.c`, `bike.h` e `config.h` | Detetar excesso de capacidade, IDs repetidos, tipos e estados inválidos. |
| Tarifário | Pessoa B | Novo par `tarifario.c/.h` após acordo sobre a interface | Ler os quatro tipos, pesquisar um tipo e comunicar erros sem depender dos menus. |
| Integração | Pessoa A ou responsável combinado | `Makefile`, `config.h`, ligação aos menus | Compilação completa com os módulos das duas pessoas. |
| Aluguer e devolução | Dividir após definir o registo comum | Uma pessoa por operação, com um único contrato para o aluguer ativo | Alugar, consultar, devolver e voltar a consultar na mesma sessão. |

### Próximas decisões sobre a frota

1. Confirmar a capacidade do grupo e decidir como comunicar erros de leitura parcial.
2. Calcular os contadores D, A e M a partir dos registos carregados ao apresentar o menu.
3. Definir as operações que podem alterar a frota e manter a paginação apenas para consulta.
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
| Sessão | Numa cópia de teste, depois de aparecer o menu, mudar o nome do ficheiro de bicicletas. Abrir a opção 3 duas vezes. Os dados devem continuar disponíveis até sair. |
| Dados | Em cópias de teste, experimentar ficheiro ausente, vazio, registo inválido a meio e capacidade inferior ao total. |
| Tarifário futuro | Cabeçalho, quatro tipos, chave desconhecida, valores inválidos e preço decimal. |
| Operações futuras | Recusar aluguer duplicado, manutenção e devolução repetida. Confirmar que uma falha deixa os dados coerentes. |

## 8. Instruções para assistentes de IA

Cola o texto abaixo no início da tarefa e preenche os campos. Se a IA não tiver acesso ao repositório, fornece este documento, os cabeçalhos e os ficheiros relevantes da mesma revisão.

> Lê ARCHITECTURE.md e os ficheiros da revisão em estudo. A minha tarefa é [objetivo]. O colega trabalha em [âmbito]. Explica o fluxo atual, identifica conflitos e sugere testes. Revê o código que escrevi e ajuda-me a compreender os erros sem gerar a solução.

**Critério de conclusão** — o colega consegue explicar a alteração, compilar a partir da base combinada e reproduzir o teste sem depender de ficheiros privados ou alterações locais de outra pessoa.
