# Лабораторная работа №1. Основы ООП: разработка класса

Язык: **C++17**. Варианты:

- **1.1 Вектор** — класс `geometry::Vector3D`: вектор в трёхмерном пространстве,
  заданный координатами концов;
- **1.8.1 Машина Поста** — классы `post::Tape`, `post::Carriage`, `post::Command`,
  `post::Program`, `post::PostMachine`, `post::MachineFileParser`.

## Структура

```
lab1/
├── CMakeLists.txt          сборка, тесты, покрытие, clang-tidy, документация
├── Doxyfile                настройки Doxygen
├── .clang-tidy             правила статического анализа
├── vector/
│   ├── include/Vector3D.h  объявление класса (интерфейс)
│   ├── src/Vector3D.cpp    реализация
│   └── app/                консольное меню (VectorMenu) и main.cpp
├── post_machine/
│   ├── include/            объявления классов машины Поста
│   ├── src/                реализации
│   ├── app/                CLI (PostMachineCli) и main.cpp
│   └── examples/           примеры программ для машины Поста
└── tests/                  unit-тесты GoogleTest
```

Классы предметной области ничего не знают о консоли: меню и CLI получают
потоки `std::istream&`/`std::ostream&` через конструктор и лежат в отдельной
папке `app/`. Поэтому меню тоже покрыты тестами.

## Сборка и запуск (из консоли, без IDE)

Нужны CMake ≥ 3.20 и компилятор C++17 (g++, clang++ или MSVC). GoogleTest
скачивается автоматически при первой конфигурации (нужен git).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Запуск:

```bash
./build/vector_app                                              # меню для вектора
./build/post_machine post_machine/examples/addition.txt          # выполнить программу
./build/post_machine post_machine/examples/addition.txt -log     # + состояние после каждого шага
./build/post_machine post_machine/examples/addition.txt -i       # интерактивное меню
```

В PowerShell при сборке через Visual Studio из папки `lab1` программы запускаются так

```powershell
.\build\Release\vector_app.exe
.\build\Release\post_machine.exe post_machine/examples/addition.txt -log
```

## Покрытие тестами (Linux / WSL / MinGW)

```bash
cmake -S . -B build-cov -DLAB1_ENABLE_COVERAGE=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-cov
./build-cov/lab1_tests
gcovr -r . --filter 'vector/' --filter 'post_machine/' --exclude '.*/main\.cpp' build-cov
```

`main.cpp` исключён: там только создание меню и передача ему `std::cin`/`std::cout`.

## Статический анализ и документация

```bash
cmake -S . -B build-tidy -DLAB1_ENABLE_CLANG_TIDY=ON -DLAB1_BUILD_TESTS=OFF
cmake --build build-tidy          # любое замечание clang-tidy = ошибка сборки
doxygen Doxyfile                  # HTML-документация в docs/html/index.html
```

## Вектор: что реализовано

| Требование | Реализация |
|---|---|
| координаты концов | `getBegin()`, `getEnd()`, `getComponents()` |
| длина | `length()` |
| `+`, `+=`, `-`, `-=` | сложение/вычитание компонент, результат откладывается от начала левого вектора |
| `*`, `*=` (вектор) | векторное произведение |
| `*`, `*=` (число), `/`, `/=` | умножение/деление на число; деление на 0 → `std::invalid_argument` |
| косинус угла | `cosineWith()`; для нулевого вектора → `std::domain_error` |
| `<`, `<=`, `>`, `>=` | сравнение **по длине** |
| `==`, `!=` | сравнение координат концов (с допуском `kEpsilon`) |
| потоки | `<<` и `>>` в формате `[(x1, y1, z1) -> (x2, y2, z2)]` |
| копирование | конструктор копирования и `operator=` (`= default`, ресурсов нет — правило нуля) |

## Машина Поста: формат файла

```
# комментарий
TAPE 0 111011   # номер первой ячейки и содержимое ленты (0 — пусто, 1 — метка)
HEAD 0          # начальная позиция каретки
START 1         # номер первой команды (необязательно)
PROGRAM
1 R 2           # сдвиг вправо, перейти к 2   (синоним: -> 2)
2 ? 3 1         # если пусто → 3, если метка → 1
3 V 4           # поставить метку, перейти к 4
4 L 5           # сдвиг влево                 (синоним: <- 5)
5 X 6           # стереть метку
6 !             # стоп
```

Ошибки выполнения (метка в отмеченную ячейку, стирание пустой, переход к
несуществующей команде, превышение лимита шагов) прерывают работу машины
исключением `PostMachineError` (принцип fail-fast). Коды завершения:
`0` — успех, `1` — неверные аргументы/файл, `2` — ошибка выполнения.

Сдвиг каретки сделан операторами `++`/`--` класса `Carriage`.
