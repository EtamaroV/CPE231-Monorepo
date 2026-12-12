# CPE231 Algorithm Efficiency — Experimental Performance Comparison of Five Sorting Algorithms

โปรเจกต์การออกแบบและการทดลองเพื่อวัดและเปรียบเทียบประสิทธิภาพเชิงประจักษ์ (Empirical Performance Evaluation) ของอัลกอริทึมการเรียงลำดับพื้นฐาน 5 ชนิด ได้แก่ **Bubble Sort**, **Insertion Sort**, **Selection Sort**, **Merge Sort** และ **Quick Sort** ภายใต้รายวิชา **CPE231 Algorithm**

---

## อัลกอริทึมที่ทำการทดสอบ

โปรแกรมถูกเขียนด้วยภาษา C โดยแยกแต่ละอัลกอริทึมไว้ใน `src/sorting/`:

| อัลกอริทึม | ไฟล์ |
| :--- | :--- |
| Bubble Sort | `src/sorting/bubbleSort.c` |
| Insertion Sort | `src/sorting/insertionSort.c` |
| Selection Sort | `src/sorting/selectionSort.c` |
| Merge Sort | `src/sorting/mergeSort.c` |
| Quick Sort | `src/sorting/quickSort.c` |

---

## โครงสร้างโปรเจกต์

```text
CPE231-AlgorithmEfficiency/
├── data/
│   ├── input/                  # ชุดข้อมูลทดสอบ (random, sorted, reverse)
│   └── output/                 # ผลลัพธ์การวัดเวลาในรูปแบบไฟล์ CSV
├── docs/
│   ├── chapters/               # เนื้อหารายงานภาษาไทย (LaTeX)
│   ├── fonts/                  # ฟอนต์ THSarabunNew สำหรับ LaTeX
│   ├── images/                 # กราฟผลการทดลองและโลโก้
│   ├── refs/                   # ไฟล์อ้างอิง (references.bib)
│   ├── styles/                 # ไฟล์ตั้งค่าสไตล์โค้ด (code.tex)
│   ├── compile.sh              # สคริปต์สำหรับคอมไพล์รายงานเป็น PDF
│   └── main.tex                # ไฟล์หลักของรายงาน LaTeX
└── src/
    ├── sorting/                # ซอร์สโค้ดอัลกอริทึมการเรียงลำดับทั้ง 5 ชนิด
    ├── generate_datasets.py    # สคริปต์ Python สำหรับสร้างชุดข้อมูลทดสอบ
    └── main.c                  # โปรแกรมหลักสำหรับรัน Benchmark และส่งออก CSV
```

---

## ชุดข้อมูลทดสอบ (Datasets)

ชุดข้อมูลใน `data/input/` แบ่งออกเป็น 3 รูปแบบ สำหรับแต่ละขนาดข้อมูล (`50`, `1000`, `5000`, `10000`, `50000`, `100000`, `200000`, `500000`):

- `random_<n>.txt` — ข้อมูลสุ่มจำนวนเต็มตั้งแต่ `0` ถึง `10,000,000`
- `sorted_<n>.txt` — ข้อมูลเรียงลำดับจากน้อยไปมาก (`0` ถึง `n-1`)
- `reverse_<n>.txt` — ข้อมูลเรียงลำดับจากมากไปน้อย (`n` ถึง `1`)

### การสร้างชุดข้อมูลเพิ่มเติม

สามารถสร้างชุดข้อมูลใหม่ด้วย `src/generate_datasets.py` (ต้องมี Python 3):

```bash
cd src
python3 generate_datasets.py
```

สคริปต์จะรับค่าจำนวนข้อมูล (`Number of values`) และค่า seed (`input seed`) แล้วสร้างไฟล์ทั้ง 3 รูปแบบไว้ในโฟลเดอร์ `datasets/` (หากต้องการนำไปทดสอบกับโปรแกรม C ให้ย้ายไฟล์ไปไว้ใน `data/input/`)

---

## วิธีการคอมไพล์และรัน Benchmark

โปรแกรม `src/main.c` อ้างอิงพาธแบบสัมพัทธ์ (`../data/input/` และ `../data/output/`) จึงควรรันจากภายในโฟลเดอร์ `src/`:

```bash
cd src
gcc main.c -o main
./main
```

เมื่อรันโปรแกรม ระบบจะถามขนาดชุดข้อมูลที่ต้องการทดสอบ:

```text
Enter dataset number: 10000
```

โปรแกรมจะทำการทดสอบทั้ง 5 อัลกอริทึม อัลกอริทึมละ **10 รอบ** บนชุดข้อมูลทั้ง 3 รูปแบบ (`random`, `sorted`, `reverse`) และบันทึกผลลัพธ์ลงใน `data/output/sorting_<n>_results.csv` โดยมีคอลัมน์ดังนี้:

```text
algorithm,round,dataset_size,elapsed_seconds_random,elapsed_seconds_sorted,elapsed_seconds_reverse
```

---

## การสร้างเอกสารรายงาน (LaTeX)

รายงานฉบับสมบูรณ์อยู่ในโฟลเดอร์ `docs/` สามารถคอมไพล์เป็น PDF ได้ด้วย `xelatex` และ `bibtex`:

```bash
cd docs
chmod +x compile.sh
./compile.sh
```

ผลลัพธ์จะได้ไฟล์ `docs/main.pdf`

---

## สมาชิกผู้จัดทำ

รายวิชา **CPE231 Algorithm**

- นายกฤษติธี อัศวดิษฐเลิศ (รหัสนักศึกษา `68070501002`)
- นายวรเมธ กิตติโชติรัตน์ (รหัสนักศึกษา `68070501045`)
- นายปริญญา เส็มเส็น (รหัสนักศึกษา `68070501073`)
