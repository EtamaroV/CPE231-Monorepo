# CPE231 Monorepo

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)

คลังรวมงานแล็บสำหรับรายวิชา **CPE231 Algorithms** พัฒนาด้วยภาษา C และ C++ ครอบคลุมเรื่องอัลกอริทึมการเรียงลำดับ (Sorting Algorithms), Brute Force & Exhaustive Search และ Dynamic Programming

## โครงสร้างโปรเจกต์

```text
.
├── .github/
│   └── workflows/
│       └── release-labs.yml
├── lab4/
│   ├── task1/
│   │   ├── PortfolioStruct.h
│   │   ├── heapSort.c
│   │   └── task1.c
│   └── task2/
│       └── task2.c
├── lab5/
│   ├── task1/
│   │   └── task1.cpp
│   ├── task2/
│   │   └── task2.cpp
│   └── task3/
│       └── task3.cpp
└── lab6/
    ├── task1/
    │   └── task1.c
    ├── task2/
    │   └── task2.c
    └── task3/
        └── task3.c
```

## รายการแล็บ

### Lab 4 — Sorting Algorithms
- **Task 1 ([lab4/task1/task1.c](lab4/task1/task1.c), [heapSort.c](lab4/task1/heapSort.c), [PortfolioStruct.h](lab4/task1/PortfolioStruct.h))**: **Heap Sort** เรียงลำดับข้อมูล `Portfolio` (`portfolioid`, `riskscore`) จากน้อยไปมากตาม `riskscore` (รับจำนวน `N` ตามด้วยข้อมูลรูปแบบ `<portfolioid> : <riskscore>`)
- **Task 2 ([lab4/task2/task2.c](lab4/task2/task2.c))**: **Counting Sort (Stable)** เรียงลำดับคำสั่งซื้อ `Order` (`orderId`, `priceInCents`) ตามราคา (รับจำนวนคำสั่งซื้อ ตามด้วยข้อมูลรูปแบบ `<orderId> <priceInCents>`)

### Lab 5 — Brute Force & Exhaustive Search
- **Task 1 ([lab5/task1/task1.cpp](lab5/task1/task1.cpp))**: **Closest Pair of Points (Brute Force)** หาระยะห่างที่สั้นที่สุดระหว่างคู่จุด 2 มิติ
- **Task 2 ([lab5/task2/task2.cpp](lab5/task2/task2.cpp))**: **0/1 Knapsack (Exhaustive Search)** ค้นหาคำตอบจากทุกสับเซตจำนวน 2<sup>N</sup> ด้วย bitmask (กำหนดความจุเป็นครึ่งหนึ่งของน้ำหนักรวม)
- **Task 3 ([lab5/task3/task3.cpp](lab5/task3/task3.cpp))**: **Traveling Salesman Problem — TSP (Exhaustive Search)** สร้าง permutation ทั้ง (N-1)! เส้นทางด้วยอัลกอริทึม **Johnson-Trotter**

### Lab 6 — Dynamic Programming
- **Task 1 ([lab6/task1/task1.c](lab6/task1/task1.c))**: **Longest Alternating / Zig-Zag Subsequence (DP)** คำนวณตาราง `dpTrue` และ `dpFalse` จากลำดับตัวเลขขนาด `n`
- **Task 2 ([lab6/task2/task2.c](lab6/task2/task2.c))**: **0/1 Knapsack (DP)** คำนวณมูลค่ารวมสูงสุดของแบรนด์ภายใต้เวลาจำกัด (รับ `brands_count`, `max_time` และคู่ข้อมูล `time value`)
- **Task 3 ([lab6/task3/task3.c](lab6/task3/task3.c))**: **Bottom-up DP (`EOD`)** รับจำนวนเต็ม `n` และอาร์เรย์ขนาด `n` เพื่อคำนวณค่าสูงสุดด้วยฟังก์ชัน `EOD`

## วิธีการคอมไพล์และรัน

### สิ่งที่ต้องมี (Prerequisites)
- `gcc` สำหรับคอมไพล์ไฟล์ภาษา C (`.c`)
- `g++` ที่รองรับมาตรฐาน **C++11** ขึ้นไป สำหรับคอมไพล์ไฟล์ภาษา C++ (`.cpp`)

### คำสั่งคอมไพล์และรัน

**Lab 4**
```bash
# Task 1 (ไม่ต้องคอมไพล์ heapSort.c แยก เนื่องจาก task1.c ใช้ #include "heapSort.c" แล้ว)
gcc lab4/task1/task1.c -o lab4/task1/task1 && ./lab4/task1/task1

# Task 2
gcc lab4/task2/task2.c -o lab4/task2/task2 && ./lab4/task2/task2
```

**Lab 5** *(แนะนำให้ใช้ `-O2` เพื่อช่วยลดเวลาประมวลผลสำหรับข้อมูลขนาดใหญ่ใน Task 2 และ Task 3)*
```bash
# Task 1
g++ -std=c++11 -O2 lab5/task1/task1.cpp -o lab5/task1/task1 && ./lab5/task1/task1

# Task 2
g++ -std=c++11 -O2 lab5/task2/task2.cpp -o lab5/task2/task2 && ./lab5/task2/task2

# Task 3
g++ -std=c++11 -O2 lab5/task3/task3.cpp -o lab5/task3/task3 && ./lab5/task3/task3
```

**Lab 6**
```bash
# Task 1
gcc lab6/task1/task1.c -o lab6/task1/task1 && ./lab6/task1/task1

# Task 2
gcc lab6/task2/task2.c -o lab6/task2/task2 && ./lab6/task2/task2

# Task 3
gcc lab6/task3/task3.c -o lab6/task3/task3 && ./lab6/task3/task3
```

> **หมายเหตุ:** ไฟล์ `.gitignore` ได้ตั้งค่าให้ละเว้นไฟล์ executable ที่คอมไพล์แล้วในรูปแบบ `task[0-9]*` (ที่ไม่มีนามสกุลไฟล์) รวมถึงไฟล์ชั่วคราวอย่าง `tempCodeRunnerFile.*` ไว้เรียบร้อยแล้ว

## GitHub Actions & Releases

รีโพสิทอรีนี้มี workflow [release-labs.yml](.github/workflows/release-labs.yml) (`Release Labs`) ที่จะทำงานอัตโนมัติเมื่อมีการ push ไปยัง branch `main` ที่มีการเปลี่ยนแปลงในโฟลเดอร์ `lab*/**` หรือสั่งรันแบบ manual ผ่าน `workflow_dispatch` โดยระบบจะบีบอัดแต่ละโฟลเดอร์ `lab*/` เป็นไฟล์ `dist/<lab_name>.zip` แล้วอัปเดตลงใน GitHub Release tag `latest` ภายใต้ชื่อ **CPE231 Archives**

## สมาชิกกลุ่ม

- **กฤษติธี อัศวดิษฐเลิศ** — [![GitHub](https://img.shields.io/badge/GitHub-@krittitee--ausa-181717?style=flat-square&logo=github)](https://github.com/krittitee-ausa)
- **วรเมธ กิตติโชติรัตน์** — [![GitHub](https://img.shields.io/badge/GitHub-@EtamaroV-181717?style=flat-square&logo=github)](https://github.com/EtamaroV)
- **ปริญญา เส็มเส็น** — [![GitHub](https://img.shields.io/badge/GitHub-@aynirap-181717?style=flat-square&logo=github)](https://github.com/aynirap)
