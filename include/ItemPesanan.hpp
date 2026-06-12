#ifndef ITEM_PESANAN_HPP
#define ITEM_PESANAN_HPP

#include <string>

struct ItemPesanan {
    int idMenu;
    std::string namaMenu;
    int jumlah;
    std::string catatan;
    ItemPesanan* next;

    ItemPesanan(int id, const std::string& nama, int jumlahPesanan, const std::string& catatanItem)
        : idMenu(id), namaMenu(nama), jumlah(jumlahPesanan), catatan(catatanItem), next(nullptr) {}
};

#endif
