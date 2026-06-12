#ifndef ORDER_QUEUE_HPP
#define ORDER_QUEUE_HPP

#include "Pesanan.hpp"

class OrderQueue {
private:
    Pesanan* front;
    Pesanan* rear;


public:
    OrderQueue();

    bool isEmpty() const;
    void enqueue(Pesanan* pesanan);
    Pesanan* dequeue();
    Pesanan* batalkanPesananTerakhir();
    void tampilAntrean() const;
    bool berisiNomor(int nomorPesanan) const;
};

#endif
