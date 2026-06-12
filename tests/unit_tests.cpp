#include <cassert>
#include <iostream>

#include "../include/ActiveOrderList.hpp"
#include "../include/CategoryTree.hpp"
#include "../include/HistoryStack.hpp"
#include "../include/MenuList.hpp"
#include "../include/OrderQueue.hpp"

void hapusPesananTest(Pesanan* pesanan) {
    if (pesanan == nullptr) {
        return;
    }

    ItemPesanan* item = pesanan->daftarItem;
    while (item != nullptr) {
        ItemPesanan* next = item->next;
        delete item;
        item = next;
    }
    delete pesanan;
}

void testMenuList() {
    MenuList menuList;

    assert(menuList.isEmpty());
    menuList.tambahMenu(1, "Mie Ayam", "Makanan");
    menuList.tambahMenu(2, "Es Teh", "Minuman");

    assert(!menuList.isEmpty());
    assert(menuList.cariMenu(1) != nullptr);
    assert(menuList.cariMenu(1)->nama == "Mie Ayam");
    assert(menuList.cariMenu(2)->kategori == "Minuman");
    assert(menuList.cariMenu(99) == nullptr);
}

void testOrderQueueFifoDanBatalTerakhir() {
    OrderQueue queue;
    Pesanan* p1 = new Pesanan(1, "Meja 1");
    Pesanan* p2 = new Pesanan(2, "Meja 2");
    Pesanan* p3 = new Pesanan(3, "Meja 3");

    assert(queue.isEmpty());
    queue.enqueue(p1);
    queue.enqueue(p2);
    queue.enqueue(p3);

    assert(!queue.isEmpty());
    assert(queue.berisiNomor(1));
    assert(queue.berisiNomor(3));

    Pesanan* batal = queue.batalkanPesananTerakhir();
    assert(batal == p3);
    assert(!queue.berisiNomor(3));

    Pesanan* keluar1 = queue.dequeue();
    Pesanan* keluar2 = queue.dequeue();
    Pesanan* keluar3 = queue.dequeue();

    assert(keluar1 == p1);
    assert(keluar2 == p2);
    assert(keluar3 == nullptr);
    assert(queue.isEmpty());

    hapusPesananTest(batal);
    hapusPesananTest(keluar1);
    hapusPesananTest(keluar2);
}

void testActiveOrderList() {
    ActiveOrderList aktif;
    Pesanan* p1 = new Pesanan(1, "Meja 1");
    Pesanan* p2 = new Pesanan(2, "Meja 2");
    Pesanan* p3 = new Pesanan(3, "Meja 3");

    assert(aktif.isEmpty());
    aktif.tambahPesananAktif(p1);
    aktif.tambahPesananAktif(p2);
    aktif.tambahPesananAktif(p3);

    assert(!aktif.isEmpty());
    assert(aktif.cariPesanan(2) == p2);
    assert(aktif.cariPesanan(99) == nullptr);

    assert(aktif.hapusPesanan(2) == p2);
    assert(aktif.cariPesanan(2) == nullptr);
    assert(aktif.hapusPesanan(1) == p1);
    assert(aktif.hapusPesanan(3) == p3);
    assert(aktif.isEmpty());

    hapusPesananTest(p1);
    hapusPesananTest(p2);
    hapusPesananTest(p3);
}

void testHistoryStackLifo() {
    HistoryStack riwayat;
    Pesanan* p1 = new Pesanan(1, "Meja 1");
    Pesanan* p2 = new Pesanan(2, "Meja 2");

    assert(riwayat.isEmpty());
    riwayat.push(p1);
    riwayat.push(p2);

    assert(!riwayat.isEmpty());
    assert(riwayat.peek() == p2);
    assert(riwayat.pop() == p2);
    assert(riwayat.pop() == p1);
    assert(riwayat.pop() == nullptr);
    assert(riwayat.isEmpty());

    hapusPesananTest(p1);
    hapusPesananTest(p2);
}

void testCategoryTreeTidakCrash() {
    CategoryTree tree;
    tree.tambahMenu(Menu(1, "Mie Ayam", "Makanan"));
    tree.tambahMenu(Menu(2, "Es Teh", "Minuman"));
    tree.tambahMenu(Menu(3, "Puding", "Dessert"));
}

int main() {
    testMenuList();
    testOrderQueueFifoDanBatalTerakhir();
    testActiveOrderList();
    testHistoryStackLifo();
    testCategoryTreeTidakCrash();

    std::cout << "Semua unit test struktur data PASS.\n";
    return 0;
}
