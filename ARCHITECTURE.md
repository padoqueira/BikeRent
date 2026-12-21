# BikeRent | Arquitetura e trabalho em equipa

Branch **Alvim** · [ab1dd31](https://github.com/padoqueira/BikeRent/commit/ab1dd31172a19c6d0746f9f599ae46603910ea97) · 21/12/2026 · C11

## Estado dos 17 requisitos

🟢 **5 implementados** · 🟡 **4 parciais** · 🔴 **8 por implementar**

Revisão por leitura do código. Verde indica que o fluxo principal está implementado. A compilação e os testes de execução continuam por confirmar. A contagem refere-se apenas a esta branch e segue a numeração do enunciado de 2026/27.

| Nº | Estado | Requisito | Evidência e trabalho pendente |
|---|---|---|---|
| 1 | 🟡 | Instalar a frota | O arranque lê o texto uma vez por execução. Resolver o limite de capacidade e detetar excesso de linhas. |
| 2 | 🟡 | Instalar o tarifário | load_tariffs salta o cabeçalho e aceita preços não negativos. Exigir os quatro tipos distintos e rejeitar dados incompletos. |
| 3 | 🔴 | Retomar sessão | Reabrir os dados gravados e recuperar estados e identificadores. |
| 4 | 🔴 | Contadores no menu | Mostrar D, A e M depois de cada operação. A soma deve coincidir com a frota. |
| 5 | 🟢 | Levantamento | A opção 1 escolhe uma bicicleta disponível do tipo pedido, marca-a como alugada e emite o talão inicial. |
| 6 | 🟡 | Devolução | A opção 2 fecha o aluguer ativo, calcula o preço, liberta a bicicleta e imprime o talão. Resolver a tarifa em falta e os alugueres iniciais sem histórico. |
| 7 | 🟢 | Consulta por número | A opção 5 procura o registo pelo número e avisa quando não existe. |
| 8 | 🟢 | Cancelamento | A opção 6 cancela apenas alugueres ativos e liberta a bicicleta. Excluir cancelamentos da faturação. |
| 9 | 🔴 | Manutenção | Registar avaria, revisão ou outro motivo. Permitir D → M → D e proteger bicicletas alugadas. |
| 10 | 🟢 | Frota paginada | A opção 3 apresenta a frota em memória. Verificar a navegação após alterar estados. |
| 11 | 🔴 | Alugueres por dia | Falta filtrar por data de início. O filtro atual distingue estados. |
| 12 | 🟢 | Alugueres em curso | A opção 4 filtra por A. As opções 2 e 6 também mostram os ativos. |
| 13 | 🔴 | Faturação entre datas | Somar apenas valores faturados no intervalo e validar datas. |
| 14 | 🔴 | Tipo mais alugado | Contar por tipo no intervalo e definir o tratamento de empates. |
| 15 | 🔴 | Duração média | Calcular minutos reais no total e por tipo para alugueres terminados. Tratar grupos vazios. |
| 16 | 🟡 | Exportar listagens | A opção 4 exporta o filtro atual para TXT com nome escolhido. Falta a frota e as restantes listagens. |
| 17 | 🔴 | Gravar em binário | Guardar a pedido e ao sair. Validar erros e testar a reabertura. |

### Decisões antes de integrar

**Capacidade.** O ficheiro contém 100 bicicletas e `config.h` fixa 100. O enunciado só permite 30 a 70. Confirmar com a docente qual a amostra a usar e como tratar o excesso. Preservar o original. Para testar, usar uma cópia dentro do limite e outra com uma bicicleta a mais.

**Histórico inicial.** Há 26 bicicletas A sem número de aluguer nem hora de levantamento no texto. Confirmar como tratar estas devoluções. Inventar horas alteraria a faturação e as médias. Os 16 registos M também não indicam o motivo.

**Personalização 🟡** — calcular NN pela média dos números de aluno arredondada à unidade, seguida de resto por 100. Registar NN e resultados no TXT do grupo e no relatório. O cálculo já usa constantes. Conferir os valores em `config.h`.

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
| 3 h e 3 h 01 | 3,00 € e 3,60 € (desconto atual de 10%), respetivamente |
| Exatamente o limiar (6 h) e 24 h | 6,00 € em ambos os casos |
| 24 h 01 | 12,00 € |


### Normas e entrega

- 🟢 Divisão em módulos C11, compilação com avisos ativos e memória dinâmica na consulta da frota.
- 🟡 Rever inicialização na declaração, validação de parâmetros e entradas, constantes, repetição, estado global e comentários antes de seleções, ciclos e operações não óbvias. Documentar os valores válidos dos campos.
- **A confirmar com o grupo** — relatório PDF até 10 páginas da introdução à conclusão, com funcionalidades realizadas e em falta. Vídeo até 3 minutos. Juntar identificação TXT, fontes, listagens TXT e binários de utilização num único `GRNN.zip` conforme o nome do grupo. Um elemento submete no Moodle. Todos participam na defesa individual.
- O enunciado admite IA para apoio à aprendizagem e exclui a geração direta da solução. Usar o guia para rever decisões e preparar a explicação de cada função.


## 1. Ciclo da sessão

`main.c` chama `run_main_menu()`. Em `menus.c`, esta função reserva memória para a frota, o histórico de alugueres e o tarifário. Lê os dois ficheiros de instalação antes do ciclo do menu. Os submenus recebem os mesmos vetores e as respetivas contagens. Ao sair, a função liberta a memória. Um novo arranque volta a ler os textos e começa com zero alugueres.

| Operação | Bicicleta | Aluguer |
|---|---|---|
| Levantamento | D → A | Novo registo A com hora inicial e número sequencial |
| Devolução | A → D | A → T com hora final e preço |
| Cancelamento | A → D | A → C sem receita |

A letra A descreve uma bicicleta alugada em `Bike` e um aluguer ativo em `Rental`. Só um registo ativo pode ser encerrado. Uma segunda tentativa deve preservar os dados.

## 2. Responsabilidades

| Ficheiros | Responsabilidade |
|---|---|
| `main.c`, `menus.c/h` | Entrada, sessão, menus 1 a 6, paginação, talões e mensagens. |
| `bike.c/h` | Estrutura Bike e leitura da frota com load_bikes. |
| `rental.h` | Rental guarda número, bicicleta, tipo, tempos, estado e preço. Tariff associa um tipo às tarifas horária e diária. |
| `rental.c` | load_tariffs, create_rental, return_rental, cancel_rental, pesquisa, cálculo, formatação e exportação. |
| `input.c/h`, `terminal.c/h` | Leitura de entradas e interação com o terminal. |
| `config.h` | Limites, caminhos e parâmetros de preço. |

## 3. Ficheiros e integridade

- `Bicicletas_instalacao` fornece a frota inicial. Preservar o identificador ao ligar cada aluguer à bicicleta.
- `Tarifario_instalacao` fornece tipo, preço horário e preço diário. Se o tipo não tiver tarifa, o cálculo pode devolver zero. Impedir o fecho nesse caso para evitar uma devolução gratuita por erro.
- `write_rentals_list` escreve no terminal ou num ficheiro. `export_rentals_txt` valida o nome e usa `OUTPUT_DIR`. O TXT serve para consulta. A recuperação da sessão depende dos futuros binários.

## 4. Próximo trabalho

1. **Arranque e gravação.** Distinguir primeira instalação de retoma. Carregar os vetores antes do menu e gravá-los antes de libertar memória. Preservar números antigos, incluindo os cancelados.
2. **Frota.** Derivar contadores dos estados atuais. Criar operações de manutenção e exportar a frota completa, independentemente da página visível.
3. **Relatórios.** Partilhar a validação de datas. Separar a duração real da duração arredondada para cobrança. Reutilizar o mesmo filtro no ecrã e no TXT.
4. **Integração.** Conservar um único carregamento da frota. Se outra branch carregar bicicletas em main.c, combinar primeiro quem reserva e liberta os vetores. Uma segunda leitura pode apagar alterações da sessão.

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

- Pesquisar primeiro definições e chamadas com `git grep -n -E 'Bike|Rental|Tariff|load_bikes|show_menu[1-6]'`. Consultar também as tarefas abertas e as branches dos colegas. Uma pesquisa local só mostra o código disponível nessa cópia.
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
git log -1 --oneline origin/Alvim
```

Exemplo para uma cópia limpa em que `origin` aponta para o repositório de integração escolhido e a base acordada é `Alvim`.

```sh
git switch -c feature/persistencia origin/Alvim
# Após implementar e testar
git diff --check
git add persistencia.c persistencia.h
git diff --cached
git commit -m "Implementa gravação e retoma da sessão"
git push -u origin feature/persistencia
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
| Tarifário | Cabeçalho, quatro tipos, chave desconhecida, valores inválidos e preço decimal. |
| Operações | Recusar aluguer duplicado, manutenção e devolução repetida. Confirmar que uma falha deixa os dados coerentes. |

### Teste integrado a executar

Criar dois alugueres e anotar os números. Devolver o primeiro e cancelar o segundo. Consultar ambos na opção 5. Na opção 4, verificar que os dois saíram dos ativos, que cada um surge no filtro correto e que o TXT respeita o filtro. Confirmar na opção 3 que ambas as bicicletas estão disponíveis. Repetir a devolução e o cancelamento e confirmar que os registos permanecem iguais.

## 8. Instruções para assistentes de IA

Cola o texto abaixo no início da tarefa e preenche os campos. Se a IA não tiver acesso ao repositório, fornece este documento, os cabeçalhos e os ficheiros relevantes da mesma revisão.

> Lê ARCHITECTURE.md e os ficheiros da revisão em estudo. A minha tarefa é [objetivo]. O colega trabalha em [âmbito]. Explica o fluxo atual, identifica conflitos e sugere testes. Revê o código que escrevi e ajuda-me a compreender os erros sem gerar a solução.

**Critério de conclusão** — o colega consegue explicar a alteração, compilar a partir da base combinada e reproduzir o teste sem depender de ficheiros privados ou alterações locais de outra pessoa.

