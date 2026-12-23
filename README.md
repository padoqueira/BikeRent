# BikeRent · referência para estudo

Esta versão foi gerada com apoio de IA para explorar e testar os 17 requisitos. O enunciado reserva a IA ao apoio à aprendizagem. Usa a versão para comparar comportamentos e compreender as decisões antes de escreveres e defenderes a tua implementação.

## Compilar e executar nos três sistemas

Extrai a pasta BikeRent e abre o terminal nessa pasta. Windows, Linux e macOS usam os mesmos ficheiros C e o mesmo projeto CMake. Executa este comando sempre que quiseres abrir a aplicação.

```sh
cmake -P executar.cmake
```

É necessário CMake 3.21 ou superior no PATH e um ambiente de compilação C11 instalado.

| Sistema | Ferramentas de compilação |
| --- | --- |
| Windows | Visual Studio 2022 ou Build Tools com a carga de trabalho Desenvolvimento para desktop com C++ e o Windows SDK |
| Linux | GCC e Make, disponíveis em build-essential no Ubuntu e Debian |
| macOS | Command Line Tools do Xcode, com Clang e Make |

O comando escolhe o sistema, configura a compilação em `build/`, recompila os ficheiros alterados e abre o menu. A opção 12 grava e a opção 0 guarda e sai. A sessão e as exportações ficam na pasta do projeto. Evita transferir a sessão binária entre plataformas. Ao usar um IDE, abre a pasta que contém `CMakeLists.txt`, escolhe o alvo BikeRent e define essa pasta como diretório de trabalho.

## Testes

Para incluir os testes de integração, instala Python 3 antes de configurar. Os testes das funções em C funcionam sem Python. Na raiz do projeto executa os mesmos comandos em qualquer dos três sistemas.

```sh
cmake -S . -B build/testes -DCMAKE_BUILD_TYPE=Release
cmake --build build/testes --config Release
ctest --test-dir build/testes -C Release --output-on-failure
```

## Primeiro arranque

Os números 36713, 35962, 35943 e 36712 dão média 36332,5, arredondada para 36333. O resto da divisão por 100 é 33. A frota tem capacidade para 60 bicicletas. A diária começa nas 6 horas arredondadas. O desconto horário é de 10% a partir das 4 horas e antes da diária. Mantém-se o mínimo de uma hora do programa original.

O ficheiro fornecido excede a capacidade. A instalação avisa e usa as primeiras 60 bicicletas válidas, sem alterar o original. Começa com 30 disponíveis, 19 alugadas e 11 em manutenção. Os alugueres 1 a 19 correspondem às bicicletas já alugadas, por ordem de leitura. O primeiro novo aluguer recebe o número 20. A hora de início em falta aparece como um traço. Na devolução, introduz a hora real de levantamento. As manutenções importadas aparecem sem motivo até serem revertidas.

A sessão fica em `bikerent.bin`, incluindo o tarifário e até 1000 alugueres. O formato depende do compilador e da plataforma. Usa apenas uma instância de cada vez. Um ficheiro danificado impede o arranque para evitar perda de dados. Guarda uma cópia antes de restaurar um ficheiro válido. Para repetir a instalação, muda o nome do binário com a aplicação fechada.

## Percurso de teste

1. Escolhe 1 e BTT. Confere o número no talão e a mudança dos contadores. Guarda com 12, sai com 0 e volta a abrir.
2. Consulta o número com 5. Tenta colocar a bicicleta em manutenção com 7 enquanto está alugada. Devolve com 2 e repete a manutenção com motivo R. Volta a usar 7 para repor a disponibilidade.
3. Na opção 3, usa A e D para navegar. E exporta a frota inteira. Na opção 4, A mostra os ativos, T os terminados, C os cancelados e L todos. E exporta o filtro atual. Q volta ao menu.
4. Usa as opções 8 a 11 para consultar e exportar relatórios. Introduz datas locais em DD/MM/AAAA. A opção 8 inclui cancelados identificados pelo estado. A faturação usa o dia de devolução e os valores arredondados ao cêntimo. A popularidade usa o início, exclui cancelados e apresenta todos os empates. Ambos os limites são inclusivos. As médias usam minutos reais dos alugueres terminados. Um início desconhecido fica fora dos filtros de início.
5. Os ficheiros TXT ficam em `output/`. Escolher o mesmo nome substitui a listagem anterior.

## Organização do código

- `config.h` contém os parâmetros. `bike.c` valida a frota e identifica os tipos.
- `rental.c` trata do tarifário, ciclo de aluguer, preço e listagens.
- `session.c` verifica a integridade e as relações entre registos e grava por substituição de um ficheiro temporário.
- `reports.c` trata da manutenção, datas e estatísticas. `menus.c`, `input.c` e `terminal.c` gerem a interação.
- `tests/` contém testes de funções e percursos completos pelo terminal.
