#include "../include/MenuList.hpp"

#include <iomanip>
#include <iostream>

MenuList::MenuList() : head(nullptr) {}

MenuList::~MenuList() {
    Menu* current = head;
    while (current != nullptr) {
        Menu* next = current->next;
        delete current;
        current = next;
    }
}

void MenuList::tambahMenu(int id, const std::string& nama, const std::string& kategori) {
    Menu* menuBaru = new Menu(id, nama, kategori);

    if (head == nullptr) {
        head = menuBaru;
        return;
    }

    Menu* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = menuBaru;
}

void MenuList::tampilMenu() const {
    if (head == nullptr) {
        std::cout << "Daftar menu masih kosong.\n";
        return;
    }

    std::cout << "\n========== DAFTAR MENU ==========\n";
    Menu* temp = head;
    while (temp != nullptr) {
        std::cout << "[" << temp->id << "] " << std::left << std::setw(16) << temp->nama
                  << " - " << temp->kategori << "\n";
        temp = temp->next;
    }
    std::cout << std::right;
}

void MenuList::tampilMenuByKategori(const std::string& kategori) const {
    bool ditemukan = false;
    Menu* temp = head;

    std::cout << "\n========== MENU KATEGORI: " << kategori << " ==========\n";
    while (temp != nullptr) {
        if (temp->kategori == kategori) {
            ditemukan = true;
            std::cout << "[" << temp->id << "] " << temp->nama << "\n";
        }
        temp = temp->next;
    }

    if (!ditemukan) {
        std::cout << "Tidak ada menu pada kategori ini.\n";
    }
}

Menu* MenuList::cariMenu(int id) const {
    Menu* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

bool MenuList::isEmpty() const {
    return head == nullptr;
}
