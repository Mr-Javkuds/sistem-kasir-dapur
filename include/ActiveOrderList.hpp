#ifndef ACTIVE_ORDER_LIST_HPP
#define ACTIVE_ORDER_LIST_HPP

#include "Pesanan.hpp"

class ActiveOrderList {
private:
    Pesanan* head;
    Pesanan* tail;

public:
    ActiveOrderList();

    bool isEmpty() const;
    void tambahPesananAktif(Pesanan* pesanan);
    Pesanan* cariPesanan(int nomorPesanan) const;
    Pesanan* hapusPesanan(int nomorPesanan);
    void tampilMaju() const;
    void tampilMundur() const;
};

#endif
