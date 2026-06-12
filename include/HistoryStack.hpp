#ifndef HISTORY_STACK_HPP
#define HISTORY_STACK_HPP

#include "Pesanan.hpp"

struct StackRiwayat {
    Pesanan* dataPesanan;
    StackRiwayat* next;

    explicit StackRiwayat(Pesanan* pesanan) : dataPesanan(pesanan), next(nullptr) {}
};

class HistoryStack {
private:
    StackRiwayat* top;

public:
    HistoryStack();

    bool isEmpty() const;
    void push(Pesanan* pesanan);
    Pesanan* pop();
    Pesanan* peek() const;
    void tampilRiwayat() const;
};

#endif
