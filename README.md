#  Credit Card Fraud Detection System (C++)

Bu proje, **PostgreSQL** veritabanı ile entegre çalışan ve kredi kartı işlemlerindeki şüpheli aktiviteleri (dolandırıcılık) tespit eden bir analiz motorudur.

---

###  Proje Hakkında
Bu çalışma, 284807 işlem verisi arasından **V14** parametresini analiz ederek dolandırıcılık vakalarını ayıklar. Yazılım, veritabanından aldığı gerçek verilerle bir "suçlu profili" oluşturur ve yeni gelen işlemleri bu profile göre test eder.

### Teknik Özellikler
* **Dil:** `C++`
* **Veritabanı:** `PostgreSQL`
* **Kütüphane:** `libpq-fe.h` (C API)
* **Algoritma:** İstatistiksel Eşik Değer Analizi (Thresholding)

---

###  Neden C++? 

Bu proje normal şartlarda yüksek seviyeli dillerle (Python, R vb.) daha hızlı prototiplenebilir olsa da, bu çalışma için bilinçli **C++** tercih edilmiştir. Bunun temel nedenleri şunlardır:

* **Algoritma Disiplini:** C++ kullanımı, veri yapılarını ve kontrol akışlarını en temel seviyede kurmayı zorunlu kılarak algoritma kurma yeteneğimi geliştirmiştir.
* **Düşük Seviyeli Kontrol:** Bellek yönetimi (`Memory Management`) ve `Pointer` kullanımı gibi kritik bilgisayar bilimi kavramlarını gerçek bir senaryo üzerinde uygulamak hedeflenmiştir.
* **Performans ve Otonom Sistem Hazırlığı:** Gelecekteki otonom sürüş yazılım mühendisliği hedeflerim doğrultusunda, veritabanı işlemlerini sistem kaynaklarını en verimli kullanan dille (C++) tecrübe etmek amaçlanmıştır.

> "Bu proje bir 'hız' projesi değil, bir 'derinlemesine öğrenme' ve mühendislik disiplini çalışmasıdır."

---

### 💻 Kod Yapısı ve Mantığı

Proje temel olarak üç ana sütun üzerine inşa edilmiştir:

1.  **Bağlantı Tüneli (`PGconn`):** Veritabanı ile yazılım arasında canlı bir iletişim hattı kurar.
2.  **Veri Analizi (`PQexec`):** Gerçek hırsızlık vakalarının (`class = 1`) ortalama değerlerini hesaplayarak sisteme "neyin şüpheli olduğunu" öğretir.
3.  **Tespit Motoru:** Test edilen 1000 işlem üzerinde, eğer bir işlemin değeri belirlenen sınırın altındaysa onu otomatik olarak **"SUPHELI"** olarak işaretler.

---

###  Kurulum ve Çalıştırma

***NOT:*** Bilgisayarınızda PostgreSQL ve `libpq` kütüphanesinin kurulu olması gerekmektedir.

1.  Veritabanı bağlantı bilgilerini `conninfo` değişkenine girin:
    ```cpp
    const char* conninfo = "host=localhost dbname=fraud_db user=postgres password=YOUR_PASSWORD_HERE";
    ```
2.  Projeyi derleyin ve çalıştırın.
3.  Terminal çıktısında analiz sonuçlarını ve "SUPHELI" damgalı işlemleri izleyin.

---

### Algoritma Çıktısı
Program çalıştırıldığında şu şekilde bir tablo oluşturur:

| NO | V14 DEĞERİ | GERÇEK DURUM | ALGORİTMA TAHMİNİ |
|:---|:---|:---|:---|
| 1 | -9.214 | FRAUD |  SUPHELI |
| 2 | 1.042 | NORMAL |  TEMIZ |

---

###  Bellek Yönetimi (Memory Management)
Bu projede C++'ın en kritik konularından biri olan **Memory Leak** (Bellek Sızıntısı) önlenmiştir. İşlem bittiğinde:
* `PQclear(res)` ile veri paketleri temizlenir.
* `PQfinish(conn)` ile veritabanı hattı güvenli bir şekilde kapatılır.

---

