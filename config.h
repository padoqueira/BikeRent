#ifndef CONFIG_H
#define CONFIG_H

#define NN ((((36713 + 35962 + 35943 + 36712) + 2) / 4) % 100)
#define CAPACIDADE_MAX (30 + (NN % 5) * 10)
#define MAX_RENTALS 1000
#define MAX_TARIFFS 4
#define LIMIAR_DIARIO (6 + NN % 3)
#define DESCONTO_LONGA_DURACAO (5 + (NN % 4) * 5)
#define MIN_HORAS_DESCONTO 4
#define BIKES_FILE "Bicicletas_instalacao"
#define TARIFF_FILE "Tarifario_instalacao"
#define OUTPUT_DIR "output"
#define MAX_FILENAME_LEN 128
#define MAX_PATH_LEN 256
#define RESERVED_LINES 12

#endif