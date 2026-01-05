# MiniC Derleyicisi (Compiler Design Project)

**Geliştirici:** Halit ERSOY  
**Ders:** Compiler Design  
**Proje:** Semantic Analysis & Code Generation

---

## 1. Proje Özeti ve Mimarisi
Bu proje, C dilinin basitleştirilmiş bir alt kümesi olan **MiniC** dili için geliştirilmiş uçtan uca bir derleyicidir. Proje, kaynak kodu okur, sözcük ve sözdizimi analizlerini yapar ve kendi tasarladığım **Yığın Tabanlı Sanal Makine (Stack-Based VM)** üzerinde çalışacak bytecode üretir.

**Derleme Hattı (Pipeline):**
`Source Code` -> `Lexer` -> `Parser` -> `AST` -> `Code Generator` -> `Virtual Machine` -> `Output`

---

## 2. Sistem Analizi ve Dosya İşlevleri

Aşağıda derleyiciyi oluşturan modüller, kabul ettikleri kurallar (Valid Input) ve hata durumları (Invalid Input) ile birlikte detaylandırılmıştır.

### A. `minic.l` (Lexical Analyzer / Lexer)
**Görevi:** Kaynak kodu karakter dizisi olarak okur ve Regex kurallarına göre anlamlı parçalara (**Token**) ayırır. Flex kullanılarak `lex.yy.c` dosyasına derlenir.

* **Sözdizimi Kuralları (Syntax Definitions):**
    * **Değişkenler (`IDENTIFIER`):** Harf ile başlar, harf veya rakam ile devam eder (`[a-zA-Z_][a-zA-Z0-9]*`).
    * **Sayılar (`NUMBER`):** Sadece tam sayılar kabul edilir (`[0-9]+`).
    * **Operatörler:** `+`, `-`, `*`, `/`, `=`, `==`, `<`, `>`.
    * **Yorumlar:** Boşluklar (`\t`, `\n`) yutulur, yorum satırı desteği yoktur.

#### Kabul Edilen Girdi (Valid Input)
* `int counter = 100;` -> Lexer bunu `TOKEN_INT`, `TOKEN_ID`, `TOKEN_ASSIGN`, `TOKEN_NUMBER`, `TOKEN_SEMICOLON` olarak parçalar.

#### Kabul Edilmeyen Girdi (Invalid Input)
* **Bilinmeyen Karakterler:** Dilin alfabesinde olmayan karakterler hata verir.
    * *Girdi:* `int $var;`
    * *Sonuç:* `Unknown character: $` hatası.
* **Ondalıklı Sayılar:** Dil sadece integer destekler.
    * *Girdi:* `3.14`
    * *Sonuç:* Lexer bunu `3` (NUMBER) ve `.` (Unknown) olarak ayırır, hata oluşur.

---

### B. `parser.y` (Syntax Analyzer / Parser)
**Görevi:** Token dizisinin dilin gramer yapısına uygunluğunu denetler. **LALR(1)** algoritması (Bison) kullanılarak analiz yapılır ve **AST** (Soyut Sözdizimi Ağacı) oluşturulur.

* **Çalışma Mantığı:**
    * Lexer'dan `yylex()` aracılığıyla token ister.
    * Token'lar gramer kurallarına (`program`, `statements`, `expression`) uyuyorsa `ast.c` fonksiyonlarını çağırarak ağaç düğümlerini oluşturur.

* **İşlem Önceliği (Precedence):**
    * `%left` tanımları ile çarpma/bölme işlemlerine, toplama/çıkarma işlemlerinden daha yüksek öncelik verilmiştir.

#### Kabul Edilen Girdi (Valid Input)
* **Öncelik Testi:** `a + b * c`
    * *Sonuç:* AST'de çarpma işlemi daha derine yerleştirilir: `a + (b * c)`.
* **Blok Yapısı:** `if (x > 0) { print(x); }`
    * *Sonuç:* `if` ve `while` blokları süslü parantez `{ }` gerektirir.

#### Kabul Edilmeyen Girdi (Invalid Input)
* **Sözdizimi Hatası:** Eksik noktalı virgül veya hatalı parantezleme.
    * *Girdi:* `if a == 10 { }` (Parantez eksik)
    * *Sonuç:* `syntax error`.
    * *Girdi:* `x = 5` (Noktalı virgül eksik)
    * *Sonuç:* `syntax error`.

---

### C. `codegen.c` (Code Generation & Target Code)
**Görevi:** Oluşturulan AST'yi (Soyut Sözdizimi Ağacı) dolaşarak hedef makine kodunu üretir.

* **Hedef Kod (Target Code):** **Yığın Tabanlı Sanal Makine (Stack-Based VM) Bytecode**.
    * *Neden Stack-Based?* Register allocation (yazmaç atama) karmaşıklığını ortadan kaldırmak ve kod üretimini basitleştirmek için tercih edilmiştir. Tüm işlemler yığın (stack) üzerinde gerçekleşir.

* **Kod Üretim Tekniği:**
    * **Post-Order Traversal:** Ağaç gezilerek önce operandlar (sayılar/değişkenler) yığına atılır (`PUSH/LOAD`), sonra operatör (`ADD/SUB`) uygulanır.
    * **Backpatching:** `if` ve `while` yapılarında, atlama (`JMP`, `JZ`) adresleri kod üretimi sırasında henüz bilinmediği için, önce yer tutucu atanır, blok tamamlanınca adres geri dönülüp güncellenir.

#### Üretilen Kod Örneği
* *Kaynak:* `a = 10 + 20;`
* *Bytecode:*
    1. `OP_PUSH 10`
    2. `OP_PUSH 20`
    3. `OP_ADD`
    4. `OP_STORE 0` (a değişkeninin adresi)

---

### D. `ast.c` / `ast.h` (Veri Modeli)
**Görevi:** Parser'ın oluşturduğu ağaç yapısını bellekte tutan yardımcı modüldür.
* `create_binary_op`: Matematiksel işlemler için.
* `create_if` / `create_while`: Kontrol akışı düğümleri için.
