#ifndef MENU_HPP
#define MENU_HPP

#include <string>

struct Menu {
    int id;
    std::string nama;
    std::string kategori;
    Menu* next;

    Menu(int idMenu, const std::string& namaMenu, const std::string& kategoriMenu)
        : id(idMenu), nama(namaMenu), kategori(kategoriMenu), next(nullptr) {}
};

#endif
