#ifndef CATEGORY_TREE_HPP
#define CATEGORY_TREE_HPP

#include <string>

#include "Menu.hpp"

struct KategoriNode {
    std::string namaKategori;
    Menu* daftarMenu;
    KategoriNode* left;
    KategoriNode* right;

    explicit KategoriNode(const std::string& kategori)
        : namaKategori(kategori), daftarMenu(nullptr), left(nullptr), right(nullptr) {}
};

class CategoryTree {
private:
    KategoriNode* root;

    KategoriNode* tambahKategori(KategoriNode* node, const std::string& kategori);
    KategoriNode* cariKategori(KategoriNode* node, const std::string& kategori) const;
    void tampilInOrder(KategoriNode* node) const;
    void hapusTree(KategoriNode* node);

public:
    CategoryTree();
    ~CategoryTree();

    void tambahMenu(const Menu& menu);
    void tampilKategori() const;
};

#endif
