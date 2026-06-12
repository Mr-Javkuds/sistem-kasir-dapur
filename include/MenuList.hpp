#ifndef MENU_LIST_HPP
#define MENU_LIST_HPP

#include <string>

#include "Menu.hpp"

class MenuList {
private:
    Menu* head;

public:
    MenuList();
    ~MenuList();

    void tambahMenu(int id, const std::string& nama, const std::string& kategori);
    void tampilMenu() const;
    void tampilMenuByKategori(const std::string& kategori) const;
    Menu* cariMenu(int id) const;
    bool isEmpty() const;
};

#endif
