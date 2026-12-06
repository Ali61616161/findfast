// Görev 2: Kendi testlerimiz (put / find / grow odaklı)
// Derleme:  g++ -O2 -std=c++17 my_tests.cpp -o my_tests && ./my_tests
// findfast.cpp'yi olduğu gibi içeri alıyoruz; onun main'ini yeniden adlandırıp kendi main'imizi yazıyoruz.
#define main findfast_main
#include "findfast.cpp"
#undef main

using namespace findfast;

static int passed = 0, failed = 0;

static void expect(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << '\n';
    ok ? ++passed : ++failed;
}

// Testin içindeki istisnayı yakalayıp FAIL sayar, böylece diğer testler çalışmaya devam eder.
template<class F>
static void run(const string& name, F body) {
    try { expect(body(), name); }
    catch (const exception& e) { expect(false, name + " (exception: " + e.what() + ")"); }
}

static bool has(Index& idx, string_view w, ListId want) {
    ListId got = 0;
    return idx.find(w, got) && got == want;
}

int main() {
    // 1) Sınır: 16 kelime grow yok, 17. kelime grow tetikler. Hepsi hâlâ bulunmalı.
    run("grow sinirinda (16 -> 17) tum kelimeler bulunur", [] {
        auto h = make_index("student"); auto& idx = *h;
        for (ListId i = 0; i < 17; ++i) idx.put("w" + to_string(i), i);
        for (ListId i = 0; i < 17; ++i) if (!has(idx, "w" + to_string(i), i)) return false;
        return idx.size() == 17;
    });

    // 2) Çok sayıda grow (16 -> 32 -> ... -> 16384) sonrası her şey yerinde.
    run("10000 kelime, art arda grow", [] {
        auto h = make_index("student"); auto& idx = *h;
        for (ListId i = 0; i < 10000; ++i) idx.put("kelime" + to_string(i), i * 3);
        for (ListId i = 0; i < 10000; ++i) if (!has(idx, "kelime" + to_string(i), i * 3)) return false;
        return idx.size() == 10000;
    });

    // 3) Aynı kelimeyi tekrar put etmek size'ı artırmaz, değeri günceller (grow'dan sonra da).
    run("grow sonrasi guncelleme size'i artirmaz", [] {
        auto h = make_index("student"); auto& idx = *h;
        for (ListId i = 0; i < 100; ++i) idx.put("k" + to_string(i), i);
        for (ListId i = 0; i < 100; ++i) idx.put("k" + to_string(i), i + 1000);
        for (ListId i = 0; i < 100; ++i) if (!has(idx, "k" + to_string(i), i + 1000)) return false;
        return idx.size() == 100;
    });

    // 4) Bulunamayınca find, result değişkenine dokunmamalı.
    run("miss durumunda result degismez", [] {
        auto h = make_index("student"); auto& idx = *h;
        idx.put("var", 5);
        ListId sentinel = 12345;
        return !idx.find("yok", sentinel) && sentinel == 12345;
    });

    // 5) Önek kelimeler birbirine karışmamalı (tam eşleşme).
    run("onek kelimeler ayri tutulur (a, ab, abc)", [] {
        auto h = make_index("student"); auto& idx = *h;
        idx.put("a", 1); idx.put("ab", 2); idx.put("abc", 3);
        return has(idx, "a", 1) && has(idx, "ab", 2) && has(idx, "abc", 3)
            && !has(idx, "abcd", 0) && idx.size() == 3;
    });

    // 6) Boş string de geçerli bir anahtar.
    run("bos string anahtar", [] {
        auto h = make_index("student"); auto& idx = *h;
        idx.put("", 7); idx.put("x", 8);
        return has(idx, "", 7) && has(idx, "x", 8) && idx.size() == 2;
    });

    // 7) Büyük/küçük harf farklı kelimedir (indeks harf dönüştürmez, onu motor yapar).
    run("buyuk/kucuk harf farkli anahtar", [] {
        auto h = make_index("student"); auto& idx = *h;
        idx.put("Ag", 1); idx.put("ag", 2);
        return has(idx, "Ag", 1) && has(idx, "ag", 2) && idx.size() == 2;
    });

    // 8) Sızıntı yok: grow'lu bir tablo yok edilince bellek tamamen geri verilir.
    //    (Görev 3'ün destructor'ı birleşince geçer.)
    run("grow sonrasi destructor tum bellegi birakir", [] {
        const auto before = memory::live;
        {
            auto h = make_index("student");
            for (ListId i = 0; i < 5000; ++i) h->put("leak" + to_string(i), i);
        }
        return memory::live == before;
    });

    cout << "MY TESTS " << passed << '/' << (passed + failed) << '\n';
    return failed ? 1 : 0;
}
