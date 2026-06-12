#include "../include/CategoryTree.hpp"

#include <iostream>

CategoryTree::CategoryTree() : root(nullptr) {}

CategoryTree::~CategoryTree() {
    hapusTree(root);
}

KategoriNode* CategoryTree::tambahKategori(KategoriNode* node, const std::string& kategori) {
    if (node == nullptr) {
        return new KategoriNode(kategori);
    }

    if (kategori < node->namaKategori) {
        node->left = tambahKategori(node->left, kategori);
    } else if (kategori > node->namaKategori) {
        node->right = tambahKategori(node->right, kategori);
    }

    return node;
}

KategoriNode* CategoryTree::cariKategori(KategoriNode* node, const std::string& kategori) const {
    if (node == nullptr || node->namaKategori == kategori) {
        return node;
    }
    if (kategori < node->namaKategori) {
        return cariKategori(node->left, kategori);
    }
    return cariKategori(node->right, kategori);
}

void CategoryTree::tambahMenu(const Menu& menu) {
    root = tambahKategori(root, menu.kategori);
    KategoriNode* kategori = cariKategori(root, menu.kategori);

    Menu* menuBaru = new Menu(menu.id, menu.nama, menu.kategori);
    if (kategori->daftarMenu == nullptr) {
        kategori->daftarMenu = menuBaru;
        return;
    }

    Menu* temp = kategori->daftarMenu;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = menuBaru;
}

void CategoryTree::tampilKategori() const {
    if (root == nullptr) {
        std::cout << "Tree kategori menu masih kosong.\n";
        return;
    }

    std::cout << "\n========== TREE KATEGORI MENU ==========\n";
    tampilInOrder(root);
}

void CategoryTree::tampilInOrder(KategoriNode* node) const {
    if (node == nullptr) {
        return;
    }

    tampilInOrder(node->left);

    std::cout << node->namaKategori << "\n";
    Menu* menu = node->daftarMenu;
    while (menu != nullptr) {
        std::cout << "  - [" << menu->id << "] " << menu->nama << "\n";
        menu = menu->next;
    }

    tampilInOrder(node->right);
}

void CategoryTree::hapusTree(KategoriNode* node) {
    if (node == nullptr) {
        return;
    }

    hapusTree(node->left);
    hapusTree(node->right);

    Menu* menu = node->daftarMenu;
    while (menu != nullptr) {
        Menu* next = menu->next;
        delete menu;
        menu = next;
    }

    delete node;
}
