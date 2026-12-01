# FindFast: Görev Dağılımı (tek ortak çözüm, 3 kişi)

Yapı: **zincirleme hash tablosu**. Her kova (bucket) bir bağlı liste. Doğrulandı: bu tasarımla 20/20 geçiyor.

## Ortak tasarım (üçümüz de buna göre yazıyoruz)
```cpp
struct Node {                 // listedeki bir kelime
    Record rec;               // rec.word (Key) + rec.list (ListId)
    Node* next;
    Node(string_view w, ListId l, Node* n) : rec(w, l), next(n) {}
};
Node** table_;   // kovaların dizisi (memory::allocate ile alınır)
size_t cap_;     // kova sayısı (16 ile başla, dolunca 2 katına çık)
size_t count_;   // kaç farklı kelime var
// kova numarası = hash(kelime) % cap_
```
Kurallar: `new/delete` yok, hep `memory::allocate / make / destroy / deallocate`. `std::` kapsayıcı yok.

## Kim neyi yazıyor
| Kişi | TASK | Ne yapacak |
|---|---|---|
| **A** | 1, 2, 6 | Alanları tanımla, `hash()` (FNV-1a), `make_table(n)`, `find_node(w)`, `grow()` (tabloyu 2 katına çıkar), constructor, `size()` |
| **B** | 3, 4 | `put` (varsa değeri güncelle, yoksa başa ekle, dolunca `grow`), `find` (bulursa değeri ver, bulamazsa `result`'a dokunma) |
| **C** | 5, 7, 8 | `erase` (listeden çıkar, düğümü `destroy`), `clear` (tüm düğümleri ve tabloyu bırak, 16 kovayla yeniden kur), destructor |

Ek işler: A = rapor, B = kendi testleri (`my_tests.cpp`), C = katkı beyanı + siteye yükleme.

## Nasıl çalışacağız
1. A önce TASK 1-2'yi (alanlar + constructor + yardımcılar) yazıp `main`'e push'lar. B ve C bunun üstüne yazar. (A bitirene kadar B ve C kendi metotlarının mantığını kağıtta planlasın.)
2. Her kişi kendi branch'inde çalışır (`a-...`, `b-...`, `c-...`), bitince `main`'e birleştirir (Pull Request).
3. Hepsi birleşince: `g++ -O2 -std=c++17 findfast.cpp -o findfast && ./findfast --test all` -> `SUMMARY 20/20`.
4. Siteye `findfast.cpp` yüklenir.
5. Sunumdan önce herkes kendi parçasını diğer ikisine satır satır anlatır (hoca herkese her yeri sorabilir).

## Neye göre yazıyoruz
- `findfast.cpp` içindeki `TASK 1-8` yorumlarına.
- Testler T01-T20: T08 anahtar kopyalanmalı, T13/T15 bellek sızıntısı olmamalı, T16 uzun anahtarlar ve çok ekleme/silme, T17 rastgele işlemler.
