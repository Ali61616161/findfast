# Arkadaş 1 — Open Addressing

## Yapı
Linear Probing kullanan açık adreslemeli hash tablosu.

- `0`: boş hücre
- `1`: dolu hücre
- `2`: silinmiş hücre (tombstone)
- Çakışmada sonraki hücre kontrol edilir.
- Doluluk %70'e yaklaşınca tablo iki katına çıkarılır.
- Anahtarlar `Record` içinde `Key` ile saklanır.
- Bellek işlemleri yalnızca `memory::allocate/deallocate/make/destroy` ile yapılır.

## Test
Derleme: `g++ -O2 -std=c++17 findfast.cpp -o findfast`

Test: `./findfast --test all`

Sonuç: `SUMMARY 20/20`

## Benchmark
Komut: `./findfast --bench --workload data/small.csv`

- build_seconds: 0.000164888
- lookup_seconds: 0.000056645
- update_seconds: 0.000049855
- total_seconds: 0.000271388
- peak_bytes: 56884

## Katkı beyanı
StudentIndex sınıfının açık adresleme (linear probing) sürümü; ekleme, arama, silme, büyütme ve bellek temizleme işlemleri tarafımdan gerçekleştirildi.
