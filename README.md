# K-Means Benchmark 

Высокопроизводительная реализация алгоритма кластеризации **K-Means** (алгоритм Ллойда с инициализацией **k-means++**) на C++ с поддержкой многопоточности (OpenMP) и автовекторизации (SIMD), а также скриптами генерации синтетических бинарных датасетов и визуализации результатов.

---

## Структура проекта

```text
Kmeans_benchmark/
├── include/
│   ├── kmeans.hpp          # Объявления алгоритмов кластеризации и структур результатов
│   └── matrix.hpp          # Класс плотной матрицы (Row-Major) и бинарного I/O
├── src/
│   ├── main.cpp            # Точка входа, запуск бенчмарков и замер времени
│   ├── matrix.cpp          # Реализация операций над матрицами и load_binary
│   ├── kmeansScalar.cpp    # Последовательная (скалярная) эталонная реализация
│   └── kmeansOmp.cpp       # Параллельная и векторизованная реализация (OpenMP)
├── scripts/
│   ├── generate_data.py    # Чанковый генератор синтетических датасетов (.bin)
│   └── plot_results.py     # Скрипт визуализации кластеризации на плоскости (2D)
├── data/                   # Директория для сгенерированных бинарных датасетов
├── results/                # Директория для сохранения меток и графиков (опционально)
└── CMakeLists.txt          # Конфигурация сборки CMake
```

---

## Формат бинарных данных (`.bin`)

Для исключения накладных расходов на парсинг текста при работе с большими объёмами данных используется собственный бинарный формат (Little-Endian):

* **Байты `0..7` (`uint64_t`):** количество объектов $N$ (`rows`).
* **Байты `8..15` (`uint64_t`):** размерность пространства признаков $D$ (`cols`).
* **Байты `16..end` (`float32`):** непрерывный массив из $N \times D$ чисел с плавающей точкой одинарной точности в построчном порядке (Row-Major).

---

## Требования

1. **Компилятор C++ с поддержкой C++17 и OpenMP:**
   * **Linux:** GCC (`g++`), Clang (`clang++`) или Intel oneAPI (`icpx`).
   * **Windows:** MSVC (Visual Studio 2022 / Build Tools for Visual Studio с компонентом «Разработка классических приложений на C++»), MinGW-w64 (`g++`), LLVM Clang или Intel oneAPI (`icx`).
2. **CMake** версии `3.16` или выше.
3. **Python 3.9+** с библиотекой `numpy` (и `scikit-learn` / `matplotlib` при необходимости).

---

## Инструкция по сборке и запуску на Linux

### 1. Подготовка Python-окружения и генерация данных

Откройте терминал в корневой папке проекта `Kmeans_benchmark`:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install numpy scikit-learn matplotlib
```

Сгенерируйте бинарные датасеты в папку `data/`:

```bash
python scripts/generate_data.py
```

*(По умолчанию скрипт создаёт бинарный файл `data/dataset4.bin`. Параметры $N$, $D$, $K$ и стандартное отклонение кластеров настраиваются в функции `main()` файла `scripts/generate_data.py`).*

### 2. Сборка проекта через CMake

#### Вариант А: GCC / Clang (Release)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

#### Вариант Б: Intel oneAPI (`icpx`)

```bash
source /opt/intel/oneapi/setvars.sh
cmake -S . -B build_icpx -DCMAKE_CXX_COMPILER=icpx -DCMAKE_BUILD_TYPE=Release
cmake --build build_icpx -j
```

### 3. Запуск бенчмарка

```bash
./build/kmeans_bench
```

*(Или `./build_icpx/kmeans_bench` при сборке компилятором Intel).*

---

## Инструкция по сборке и запуску на Windows (PowerShell)

### 1. Подготовка Python-окружения и генерация данных

Откройте терминал (PowerShell или CMD) в корневой папке проекта `Kmeans_benchmark`:

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1
pip install numpy scikit-learn matplotlib
```

Сгенерируйте бинарные датасеты в папку `data/`:

```powershell
python scripts\generate_data.py
```

### 2. Сборка проекта через CMake

#### Вариант А: Visual Studio (MSVC)

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Исполняемый файл появится по пути: `build\Release\kmeans_bench.exe`.

#### Вариант Б: MinGW-w64 (GCC)

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Исполняемый файл появится по пути: `build\kmeans_bench.exe`.

### 3. Запуск бенчмарка

```powershell
.\build\Release\kmeans_bench.exe
```

---
