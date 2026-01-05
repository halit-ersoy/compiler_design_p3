# MiniC Derleyicisi (Compiler Design Project)

**Geliştirici:** Halit ERSOY  
**Ders:** Compiler Design  
**Proje:** Semantic Analysis & Code Generation

---

## 1. Proje Özeti
Bu proje, **MiniC** adında basitleştirilmiş bir C dili için yazılmış uçtan uca bir derleyicidir. Kaynak kodu okur, analiz eder ve kendi geliştirdiğim **Yığın Tabanlı Sanal Makine (Stack-Based VM)** üzerinde çalışan bytecode üretip çalıştırır.

**Akış Şeması:**
`Source Code` -> `Lexer` -> `Parser` -> `AST` -> `Code Generator` -> `Virtual Machine` -> `Output`

---

## 2. Dosya Yapısı ve İşlevler

Aşağıda projeyi oluşturan temel dosyalar, görevleri ve içerdikleri kritik fonksiyonlar açıklanmıştır.

### A. `minic.l` (Lexical Analyzer / Lexer)
**Görevi:** Kaynak kodunu (text) okur ve anlamlı parçalara (**Token**) ayırır. Flex aracı tarafından C koduna (`lex.yy.c`) çevrilir.

* **Tanımlamalar (Definitions):**
    * `DIGIT`, `LETTER`: Sayı ve harf kalıpları.
    * `{NUMBER}`: Sayıları yakalar, `atoi()` ile integer'a çevirir.
    * `{IDENTIFIER}`: Değişken isimlerini yakalar, `strdup()` ile kopyalar.
* **Kurallar (Rules):**
    * `if`, `while`, `int`, `print` gibi anahtar kelimeleri tanır.
    * `+`, `-`, `*`, `/`, `=`, `==` gibi operatörleri tanır.

### B. `parser.y` (Syntax Analyzer / Parser)
**Görevi:** Dilin gramer kurallarını belirler. Token'ların doğru sırada gelip gelmediğini denetler ve AST (Soyut Sözdizimi Ağacı) oluşturur. Bison aracı tarafından C koduna (`parser.tab.c`) çevrilir.

* **Öncelik Tanımları (`%left`):**
    * İşlem önceliğini belirler. Çarpma (`*`, `/`), toplama (`+`, `-`) işleminden daha yüksek önceliğe sahiptir.
* **Gramer Kuralları:**
    * `program`: Kodun başlangıç noktasıdır.
    * `statements`: Kod satırlarını birbirine bağlar (Recursion).
    * `statement`: Atama, `if`, `while` ve `print` yapılarını tanımlar.
    * `expression`: Matematiksel işlemleri tanımlar.

### C. `ast.c` / `ast.h` (Abstract Syntax Tree)
**Görevi:** Kodun hafızadaki ağaç yapısını oluşturan veri modelidir. Parser, kuralları işlerken buradaki fonksiyonları çağırır.

* **`create_node(NodeType type)`:** Bellekte yeni bir düğüm için yer ayırır (`malloc`).
* **`create_const(int value)`:** Sabit sayı düğümü oluşturur (`NODE_CONSTANT`).
* **`create_var(char* name)`:** Değişken düğümü oluşturur (`NODE_VAR`).
* **`create_binary_op(...)`:** İki dallı işlem düğümü oluşturur (`+`, `-`, `*` vb.).
* **`create_assign(...)`:** Atama düğümü oluşturur (`NODE_ASSIGN`).
* **`create_if` / `create_while`:** Kontrol yapılarını oluşturur (Koşul + Gövde).

### D. `codegen.c` / `codegen.h` (Code Generator & VM)
**Görevi:** Projenin motorudur. AST'yi bytecode'a çevirir ve çalıştırır.

**1. Sembol Tablosu (Symbol Table):**
* **`get_symbol_address(char* name)`:** Değişken ismini alır, ona hafızada bir adres (index) atar. Eğer değişken daha önce varsa kayıtlı adresini döndürür.

**2. Kod Üretimi (Code Generation):**
* **`emit(OpCode op, int arg)`:** Üretilen komutu kod dizisine (`code[]`) yazar.
* **`gen(ASTNode* node)`:** Ağacı (AST) recursive olarak gezer ve VM komutları üretir.
    * **Backpatching:** `if` ve `while` yapılarında, atlama (jump) adresleri sonradan belli olacağı için, `gen` fonksiyonu önce boşluk bırakır, blok bitince geri dönüp adresi doldurur.

**3. Sanal Makine (Virtual Machine):**
* **`run_vm()`:** Üretilen kodları çalıştırır.
    * **Stack:** Tüm işlemler (toplama, atama vb.) bir yığın üzerinde yapılır.
    * **Fetch-Decode-Execute:** `pc` (program counter) ile sıradaki komutu alır ve `switch-case` ile işler.
    * **Komutlar:** `OP_PUSH`, `OP_LOAD`, `OP_STORE`, `OP_ADD`, `OP_PRINT`, `OP_JMP` vb.

---

## 3. Derleme ve Çalıştırma

Projeyi derlemek ve test etmek için `Makefile` kullanılır.

1.  **Derleme:**
    ```bash
    make
    ```
    *(Bu komut flex, bison ve gcc'yi çalıştırarak `minic_compiler` dosyasını üretir.)*

2.  **Çalıştırma:**
    ```bash
    ./minic_compiler < final_test.mc
    ```
    *(Test dosyasını okur ve sonuçları terminale basar.)*

3.  **Temizleme:**
    ```bash
    make clean
    ```
