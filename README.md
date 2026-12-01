# FindFast (CMP2003 Veri Yapıları Projesi)

Hedef: `findfast.cpp` içindeki `StudentIndex` sınıfını (kelime -> ListId eşleyen kendi veri yapımız) yazmak.
Sadece `BEGIN/END STUDENT IMPLEMENTATION` arasını düzenleyin, `make_index` değişmeyecek.

## Kurallar
- `std::map`, `vector`, `set`, `sort` vb. YOK. Sadece `Key`, `Record` ve `memory::allocate/deallocate/make/destroy`.
- Anahtar kopyalanıp saklanır (`Key`). Sızıntı olmamalı.
- Dosya/IO, thread, önbellek, sabit cevap yok.

## Derleme ve test
```
g++ -O2 -std=c++17 findfast.cpp -o findfast
./findfast --test all        # Windows: .\findfast.exe --test all
```
Hedef: `SUMMARY 20/20`. Sonra siteden `findfast.cpp` yüklenir.

## İş bölümü (herkes kendi sürümünü yazar, en hızlısı teslim edilir)
| Kişi | Branch | Yapı |
|---|---|---|
| Ali | `ali-chaining` | Zincirleme hash tablosu |
| Arkadaş 1 | `arkadas1-open` | Açık adresli hash tablosu |
| Arkadaş 2 | `arkadas2-tree` | AVL / red-black ağaç veya trie |

Herkes kendi branch'inde çalışır, `main`'e sadece teslim edilecek sürüm girer.
Her sürüm 20/20 almalı; sonra benchmark süresi ve tepe bellek karşılaştırılır (rapora yazılır).

## Teslim
- Son tarih: 7 Aralık. Sunum: 7-11 Aralık (yüz yüze). Herkes kodun her satırını anlatabilmeli.
- Siteye: `findfast.cpp` (+ rapor, kendi testlerimiz, katkı beyanı).
