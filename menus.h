//
// Created by srpadouwu on 12/3/26.
//

#ifndef BIKERENT_MENUS_H
#define BIKERENT_MENUS_H

#include "bike.h"
#include "rental.h"

void show_header(void);
void run_main_menu(void);
void show_menu1(Bike *bikes, int total_bikes,
                Rental *rentals, int *total_rentals, int max_rentals);
void show_menu2(Bike *bikes, int total_bikes,
                Rental *rentals, int total_rentals,
                const Tariff *tariffs, int total_tariffs);
void show_menu3(const Bike *bikes, int total_bikes);
void show_menu4(const Rental *rentals, int total_rentals);
void show_menu5(const Rental *rentals, int total_rentals);
void show_menu6(Bike *bikes, int total_bikes, Rental *rentals, int total_rentals);

#endif //BIKERENT_MENUS_H
