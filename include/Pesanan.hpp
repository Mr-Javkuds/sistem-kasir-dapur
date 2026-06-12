#ifndef PESANAN_HPP
#define PESANAN_HPP

#include <string>

#include "ItemPesanan.hpp"

struct Pesanan {
    int nomorPesanan;
    std::string namaPelanggan;
    std::string status;
    ItemPesanan* daftarItem;
    Pesanan* next;
    Pesanan* prev;

    Pesanan(int nomor, const std::string& pelanggan)
        : nomorPesanan(nomor),
          namaPelanggan(pelanggan),
          status("Menunggu"),
          daftarItem(nullptr),
          next(nullptr),
          prev(nullptr) {}
};

#endif
