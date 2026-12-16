# Embedded C Tasks 
(ENG)

A small collection of standalone C projects that practice common embedded-oriented programming patterns: bit manipulation, UART packet parsing, ring buffers, basic libc-like functions, binary packet packing, and finite state machines.

(RU)

Небольшая коллекция самостоятельных проектов на C, демонстрирующих типовые приёмы embedded-разработки: работа с битами, разбор UART-пакетов, кольцевой буфер, базовые функции в стиле libc, упаковка бинарных пакетов и конечный автомат.

---

## English

### Projects Overview

| # | Project | What it demonstrates | Executable |
|---|---------|----------------------|------------|
| 1 | `bit_simulator` | Bit set/clear/toggle/read operations on an 8-bit register | `bit_sim` |
| 2 | `parser_UART` | Byte-by-byte UART command parser with a state machine and XOR checksum | `parser_UART` |
| 3 | `ring_buffer` | Fixed-size FIFO ring buffer (circular buffer) for byte streams | `buffer` |
| 4 | `my_functions` | Custom implementations of `memset`, `memcpy`, `strlen`, `strcmp`, `atoi` | `custom_funcs` |
| 5 | `data_packer` | Binary sensor packet serialization/deserialization with checksum validation | `packer` |
| 6 | `finite_state_machine` | Door lock controller modeled as a finite state machine | `FSM` |

### Project Structure

```text
.
├── bit_simulator/
│   ├── CMakeLists.txt
│   └── src/main.c
├── parser_UART/
│   ├── CMakeLists.txt
│   └── src/main.c
├── ring_buffer/
│   ├── CMakeLists.txt
│   └── src/main.c
├── my_functions/
│   ├── CMakeLists.txt
│   └── src/main.c
├── data_packer/
│   ├── CMakeLists.txt
│   └── src/main.c
└── finite_state_machine/
    ├── CMakeLists.txt
    └── src/main.c
```

Each project is independent and has its own `CMakeLists.txt`.

### Build & Run

**Requirements:** CMake (>= 3.23) and a C compiler with C11 support (GCC/Clang).

Build and run any project (example: `ring_buffer`):

```bash
cd ring_buffer
cmake -G Ninja -B build
cmake --build build
./build/buffer
```

> Executable names differ per project: `bit_sim`, `parser_UART`, `buffer`, `custom_funcs`, `packer`, `FSM`.

### Project Details

#### 1. `bit_simulator` — 8-bit register bit operations

**Purpose:** Demonstrates how to manipulate individual bits in a hardware-like 8-bit register (`DDRB`-style), a fundamental skill for MCU peripheral configuration.

**What it does:** Initializes a register, then performs set/clear/toggle/read operations and prints the register value in binary and hex after each step.

**Mock/test data (built into `main`):**
- Initial register value: `DDRB = 0x41` (`0b0100_0001`)
- Operations: set bit `3`, clear bit `6`, toggle bit `0`, read bit `3`

**Algorithm:**

```mermaid
flowchart TD
    A[Start] --> B[DDRB = 0x41\n0b0100_0001]
    B --> C[Print register]
    C --> D[set_bit DDRB, 3]
    D --> E[clear_bit DDRB, 6]
    E --> F[toggle_bit DDRB, 0]
    F --> G[read_bit DDRB, 3]
    G --> H[Print result]
    H --> I[End]
```

---

#### 2. `parser_UART` — UART packet parser (state machine + checksum)

**Purpose:** Simulates receiving commands over UART byte-by-byte and extracting valid commands. Useful for MCU-to-PC or MCU-to-MCU text protocols.

**Packet format:** `$<CMD>,<PARAM>*<CS>\n`
- `$` — start marker
- `CMD` — command name (e.g. `LED`, `PWM`)
- `PARAM` — signed integer parameter
- `CS` — 2-char HEX XOR checksum of bytes between `$` and `*` (excluding both)
- `\n` — end marker

**Mock/test data (built into `main`):** a simulated UART byte stream containing noise and mixed packets:
- `noise_123_garbage` — ignored noise
- `$LED,1*99\n` — corrupted packet (wrong checksum, expected `0x50`)
- `$LED,1*50\n` — valid packet #1
- `more_noise$PWM,75*64\n` — noise followed by valid packet #2

**Algorithm (parser state machine):**

```mermaid
stateDiagram-v2
    [*] --> WAIT_START
    WAIT_START --> READ_CMD: '$'
    READ_CMD --> READ_PARAM: ',' (save cmd)
    READ_CMD --> WAIT_START: overflow
    READ_PARAM --> READ_CS_HIGH: '*' 
    READ_PARAM --> WAIT_START: invalid char
    READ_CS_HIGH --> READ_CS_LOW: valid HEX
    READ_CS_HIGH --> WAIT_START: invalid HEX
    READ_CS_LOW --> WAIT_END: valid HEX
    READ_CS_LOW --> WAIT_START: invalid HEX
    WAIT_END --> WAIT_START: '\n' and checksum OK -> accept command
    WAIT_END --> WAIT_START: checksum/error
```

---

#### 3. `ring_buffer` — FIFO ring buffer

**Purpose:** Implements a classic circular buffer used for UART RX/TX buffering, producer-consumer queues, and stream buffering on microcontrollers.

**What it does:** Supports `push`, `pop`, and `available` operations on a fixed-size (`8` bytes) buffer with wrap-around.

**Mock/test data (built into `main`):**
- Push 10 values: `10, 20, 30, 40, 50, 60, 70, 80, 90, 100` (last 2 are rejected because buffer is full)
- Pop 3 values (frees space at the front)
- Push `99`, `100` (demonstrates wrap-around to the beginning of the array)
- Pop remaining values until empty (expected FIFO order: `40, 50, 60, 70, 80, 99, 100`)

**Algorithm:**

```mermaid
flowchart TD
    A[Start] --> B[rb_init: head=tail=count=0]
    B --> C[Push 10 values\n10..100]
    C --> D{count == BUFFER_SIZE?}
    D -- yes --> E[Reject byte]
    D -- no --> F[Write to data head\nhead = head+1 mod N\ncount++]
    E --> G[Pop 3 values]
    F --> G
    G --> H[Push 99, 100\nwrap-around]
    H --> I[Pop until empty\nFIFO order]
    I --> J[End]
```

---

#### 4. `my_functions` — custom libc-like functions

**Purpose:** Reimplements common C library functions to practice pointer arithmetic, memory manipulation, and string/number parsing without relying on the standard library.

**Implemented functions:**
- `my_memset` — fills memory with a byte value
- `my_memcpy` — copies memory block
- `my_strlen` — counts string length
- `my_strcmp` — compares two strings
- `my_atoi` — parses a signed integer (supports spaces and `+/-` sign)

**Mock/test data (built into `main`):**
- `memset`/`memcpy`: fill 5-byte buffer with `0xAA` and copy to another buffer
- `strlen`: string `"STM32"` (expected length `5`)
- `strcmp`: `"LED_ON"` vs `"LED_ON"` and `"LED_ON"` vs `"LED_OFF"`
- `atoi`: `"  -425"` and `"+1024"`

**Algorithm:**

```mermaid
flowchart TD
    A[Start] --> B[my_memset buf1 with 0xAA]
    B --> C[my_memcpy buf1 -> buf2]
    C --> D[Print and verify bytes]
    D --> E[my_strlen STM32]
    E --> F[my_strcmp LED_ON vs LED_ON / LED_OFF]
    F --> G[my_atoi '  -425' and '+1024']
    G --> H[Print results]
    H --> I[End]
```

---

#### 5. `data_packer` — binary sensor packet pack/unpack

**Purpose:** Demonstrates how to serialize structured sensor data into a fixed binary packet for transmission (e.g. over UART/SPI/radio) and safely deserialize it with integrity checks.

**Packet format (7 bytes):**

| Byte | Field | Description |
|------|-------|-------------|
| 0 | `START` | Start marker `0xAA` |
| 1 | `device_id` | Device identifier |
| 2 | `temp_hi` | Temperature high byte |
| 3 | `temp_lo` | Temperature low byte |
| 4 | `humidity` | Humidity value |
| 5 | `flags` | Status flags |
| 6 | `checksum` | XOR checksum of bytes `0..5` |

**Mock/test data (built into `main`):**
- `device_id = 0x05`
- `temperature = 258` (represents 25.8 °C, encoded as `0x0102`)
- `humidity = 60` (60%)
- `flags = 0x03` (example: battery powered + sensor active)
- Noise simulation: one byte is flipped (`tx_buffer[3] ^= 0xFF`) to verify that a corrupted packet is rejected

**Algorithm:**

```mermaid
flowchart TD
    A[Start] --> B[Create SensorData tx_data]
    B --> C[pack_data: fill fields + calc XOR checksum]
    C --> D[Print raw packet bytes]
    D --> E[unpack_data: check start byte]
    E --> F{Start byte OK?}
    F -- no --> G[Return error]
    F -- yes --> H{Checksum OK?}
    H -- no --> G
    H -- yes --> I[Restore SensorData fields]
    I --> J[Corrupt 1 byte in buffer]
    J --> K[unpack_data again]
    K --> L{Rejected?}
    L -- yes --> M[Interference test passed]
    L -- no --> N[Error]
    M --> O[End]
```

---

#### 6. `finite_state_machine` — door lock FSM

**Purpose:** Models a digital door lock as a finite state machine, a common pattern for embedded control logic (buttons, protocols, device modes).

**States:** `LOCKED`, `ENTERING`, `UNLOCKED`, `ALARM`  
**Events:** `EVENT_DIGIT`, `EVENT_ENTER`, `EVENT_CLEAR`, `EVENT_ADMIN_RESET`

**Mock/test data (built into `main`):**
- Secret code: `1234`, max wrong attempts: `3`
- Scenario 1: enter wrong code `9999` -> returns to `LOCKED`, wrong attempt counter increments
- Scenario 2: enter correct code `1234` -> `UNLOCKED`
- Scenario 3: `CLEAR` -> back to `LOCKED`
- Scenario 4: 3 wrong attempts in a row -> `ALARM`
- Scenario 5: `ADMIN_RESET` -> back to `LOCKED`

**Algorithm (state diagram):**

```mermaid
stateDiagram-v2
    [*] --> LOCKED
    LOCKED --> ENTERING: DIGIT
    ENTERING --> ENTERING: DIGIT
    ENTERING --> LOCKED: CLEAR
    ENTERING --> UNLOCKED: ENTER + code correct
    ENTERING --> LOCKED: ENTER + code wrong\n(attempts < MAX)
    ENTERING --> ALARM: ENTER + code wrong\n(attempts >= MAX)
    UNLOCKED --> LOCKED: CLEAR
    ALARM --> LOCKED: ADMIN_RESET
```

---

## Русский

### Обзор проектов

| № | Проект | Что демонстрирует | Исполняемый файл |
|---|--------|-------------------|------------------|
| 1 | `bit_simulator` | Операции установки/сброса/инверсии/чтения битов в 8-битном регистре | `bit_sim` |
| 2 | `parser_UART` | Побайтовый разбор UART-команд с конечным автоматом и XOR-контрольной суммой | `parser_UART` |
| 3 | `ring_buffer` | Кольцевой FIFO-буфер фиксированного размера для байтового потока | `buffer` |
| 4 | `my_functions` | Собственные реализации `memset`, `memcpy`, `strlen`, `strcmp`, `atoi` | `custom_funcs` |
| 5 | `data_packer` | Сериализация/десериализация бинарного пакета датчика с проверкой контрольной суммы | `packer` |
| 6 | `finite_state_machine` | Контроллер кодового замка на основе конечного автомата | `FSM` |

### Структура репозитория

```text
.
├── bit_simulator/          # Работа с битами регистра
├── parser_UART/            # Разбор UART-пакетов
├── ring_buffer/            # Кольцевой буфер
├── my_functions/           # Собственные аналоги функций libc
├── data_packer/            # Упаковка/распаковка бинарного пакета
└── finite_state_machine/   # Конечный автомат (кодовый замок)
```

Каждый проект независим и содержит собственный `CMakeLists.txt` и `src/main.c`.

### Сборка и запуск

**Требования:** CMake (>= 3.23) и C-компилятор с поддержкой C11 (GCC/Clang).

Сборка и запуск любого проекта (пример: `ring_buffer`):

```bash
cd ring_buffer
cmake -G Ninja -B build
cmake --build build
./build/buffer
```

> Имена исполняемых файлов по проектам: `bit_sim`, `parser_UART`, `buffer`, `custom_funcs`, `packer`, `FSM`.

### Описание проектов

#### 1. `bit_simulator` — операции с битами 8-битного регистра

**Назначение:** Показывает, как управлять отдельными битами в 8-битном регистре (аналогично регистрам периферии МК, например `DDRB`). Это базовый навык при настройке микроконтроллеров.

**Что делает:** Инициализирует регистр, выполняет операции set/clear/toggle/read и печатает состояние регистра в двоичном и шестнадцатеричном виде после каждого шага.

**Тестовые (mock) данные в `main`:**
- Начальное значение регистра: `DDRB = 0x41` (`0b0100_0001`)
- Операции: установить бит `3`, сбросить бит `6`, инвертировать бит `0`, прочитать бит `3`

**Алгоритм:**

```mermaid
flowchart TD
    A[Старт] --> B[DDRB = 0x41\n0b0100_0001]
    B --> C[Печать регистра]
    C --> D[set_bit DDRB, 3]
    D --> E[clear_bit DDRB, 6]
    E --> F[toggle_bit DDRB, 0]
    F --> G[read_bit DDRB, 3]
    G --> H[Вывод результата]
    H --> I[Конец]
```

---

#### 2. `parser_UART` — парсер UART-пакетов (конечный автомат + контрольная сумма)

**Назначение:** Имитирует приём команд по UART побайтово и извлечение валидных команд. Полезно для текстовых протоколов обмена между МК и ПК или между микроконтроллерами.

**Формат пакета:** `$<CMD>,<PARAM>*<CS>\n`
- `$` — маркер начала
- `CMD` — имя команды (например, `LED`, `PWM`)
- `PARAM` — целочисленный параметр со знаком
- `CS` — 2 HEX-символа XOR-контрольной суммы байтов между `$` и `*` (не включая их)
- `\n` — маркер конца

**Тестовые (mock) данные в `main`:** имитация байтового потока UART с шумом и смешанными пакетами:
- `noise_123_garbage` — шум, игнорируется
- `$LED,1*99\n` — повреждённый пакет (неверная контрольная сумма, ожидается `0x50`)
- `$LED,1*50\n` — валидный пакет №1
- `more_noise$PWM,75*64\n` — шум + валидный пакет №2

**Алгоритм (состояния парсера):**

```mermaid
stateDiagram-v2
    [*] --> WAIT_START
    WAIT_START --> READ_CMD: '$'
    READ_CMD --> READ_PARAM: ',' (сохранить cmd)
    READ_CMD --> WAIT_START: переполнение
    READ_PARAM --> READ_CS_HIGH: '*'
    READ_PARAM --> WAIT_START: неверный символ
    READ_CS_HIGH --> READ_CS_LOW: валидный HEX
    READ_CS_HIGH --> WAIT_START: неверный HEX
    READ_CS_LOW --> WAIT_END: валидный HEX
    READ_CS_LOW --> WAIT_START: неверный HEX
    WAIT_END --> WAIT_START: '\n' и CS совпала -> команда принята
    WAIT_END --> WAIT_START: ошибка/CS не совпала
```

---

#### 3. `ring_buffer` — кольцевой FIFO-буфер

**Назначение:** Реализует классический кольцевой буфер, который применяется для буферизации UART RX/TX, очередей producer-consumer и потоковой передачи данных в микроконтроллерах.

**Что делает:** Поддерживает операции `push`, `pop` и `available` для буфера фиксированного размера (`8` байт) с циклическим переходом указателей.

**Тестовые (mock) данные в `main`:**
- Запись 10 значений: `10, 20, 30, 40, 50, 60, 70, 80, 90, 100` (последние 2 отклоняются — буфер полон)
- Чтение 3 значений (освобождает место в начале массива)
- Запись `99`, `100` (демонстрирует переход «по кругу» в начало массива)
- Чтение оставшихся значений до опустошения (ожидаемый порядок FIFO: `40, 50, 60, 70, 80, 99, 100`)

**Алгоритм:**

```mermaid
flowchart TD
    A[Старт] --> B[rb_init: head=tail=count=0]
    B --> C[Push 10 значений\n10..100]
    C --> D{count == BUFFER_SIZE?}
    D -- да --> E[Отклонить байт]
    D -- нет --> F[Записать в data head\nhead = head+1 mod N\ncount++]
    E --> G[Pop 3 значения]
    F --> G
    G --> H[Push 99, 100\nс переходом по кругу]
    H --> I[Pop до опустошения\nпорядок FIFO]
    I --> J[Конец]
```

---

#### 4. `my_functions` — собственные аналоги функций libc

**Назначение:** Переопределяет распространённые функции стандартной библиотеки для тренировки работы с указателями, памятью и разбором строк/чисел без зависимости от стандартной реализации.

**Реализованные функции:**
- `my_memset` — заполнение памяти байтом
- `my_memcpy` — копирование блока памяти
- `my_strlen` — подсчёт длины строки
- `my_strcmp` — сравнение строк
- `my_atoi` — преобразование строки в целое число со знаком (учитывает пробелы и `+/-`)

**Тестовые (mock) данные в `main`:**
- `memset`/`memcpy`: заполнение буфера из 5 байт значением `0xAA` и копирование во второй буфер
- `strlen`: строка `"STM32"` (ожидаемая длина `5`)
- `strcmp`: `"LED_ON"` vs `"LED_ON"` и `"LED_ON"` vs `"LED_OFF"`
- `atoi`: `"  -425"` и `"+1024"`

**Алгоритм:**

```mermaid
flowchart TD
    A[Старт] --> B[my_memset buf1 = 0xAA]
    B --> C[my_memcpy buf1 -> buf2]
    C --> D[Проверка байтов]
    D --> E[my_strlen STM32]
    E --> F[my_strcmp LED_ON vs LED_ON / LED_OFF]
    F --> G[my_atoi '  -425' и '+1024']
    G --> H[Вывод результатов]
    H --> I[Конец]
```

---

#### 5. `data_packer` — упаковка/распаковка бинарного пакета датчика

**Назначение:** Показывает, как сериализовать структуру с данными датчика в фиксированный бинарный пакет для передачи (например, по UART/SPI/радио) и безопасно десериализовать его с проверкой целостности.

**Формат пакета (7 байт):**

| Байт | Поле | Описание |
|------|------|----------|
| 0 | `START` | Маркер начала `0xAA` |
| 1 | `device_id` | Идентификатор устройства |
| 2 | `temp_hi` | Старший байт температуры |
| 3 | `temp_lo` | Младший байт температуры |
| 4 | `humidity` | Влажность |
| 5 | `flags` | Флаги состояния |
| 6 | `checksum` | XOR-контрольная сумма байтов `0..5` |

**Тестовые (mock) данные в `main`:**
- `device_id = 0x05`
- `temperature = 258` (соответствует 25.8 °C, кодируется как `0x0102`)
- `humidity = 60` (60%)
- `flags = 0x03` (пример: питание от батареи + датчик активен)
- Имитация помех: один байт инвертируется (`tx_buffer[3] ^= 0xFF`), чтобы проверить отклонение повреждённого пакета

**Алгоритм:**

```mermaid
flowchart TD
    A[Старт] --> B[Создать SensorData tx_data]
    B --> C[pack_data: заполнить поля + XOR checksum]
    C --> D[Вывести байты пакета]
    D --> E[unpack_data: проверить стартовый байт]
    E --> F{Стартовый байт OK?}
    F -- нет --> G[Ошибка]
    F -- да --> H{Checksum OK?}
    H -- нет --> G
    H -- да --> I[Восстановить поля SensorData]
    I --> J[Испортить 1 байт в буфере]
    J --> K[Повторный unpack_data]
    K --> L{Пакет отклонён?}
    L -- да --> M[Тест помех пройден]
    L -- нет --> N[Ошибка]
    M --> O[Конец]
```

---

#### 6. `finite_state_machine` — конечный автомат кодового замка

**Назначение:** Моделирует цифровой кодовый замок как конечный автомат — типовой шаблон для встроенной логики управления (кнопки, протоколы, режимы устройств).

**Состояния:** `LOCKED`, `ENTERING`, `UNLOCKED`, `ALARM`  
**События:** `EVENT_DIGIT`, `EVENT_ENTER`, `EVENT_CLEAR`, `EVENT_ADMIN_RESET`

**Тестовые (mock) данные в `main`:**
- Секретный код: `1234`, максимум неверных попыток: `3`
- Сценарий 1: ввод неверного кода `9999` -> возврат в `LOCKED`, счётчик ошибок увеличивается
- Сценарий 2: ввод правильного кода `1234` -> `UNLOCKED`
- Сценарий 3: `CLEAR` -> возврат в `LOCKED`
- Сценарий 4: 3 неверные попытки подряд -> `ALARM`
- Сценарий 5: `ADMIN_RESET` -> возврат в `LOCKED`

**Алгоритм (диаграмма состояний):**

```mermaid
stateDiagram-v2
    [*] --> LOCKED
    LOCKED --> ENTERING: DIGIT
    ENTERING --> ENTERING: DIGIT
    ENTERING --> LOCKED: CLEAR
    ENTERING --> UNLOCKED: ENTER + код верный
    ENTERING --> LOCKED: ENTER + код неверный\n(попытки < MAX)
    ENTERING --> ALARM: ENTER + код неверный\n(попытки >= MAX)
    UNLOCKED --> LOCKED: CLEAR
    ALARM --> LOCKED: ADMIN_RESET
```

---

## Skills Practiced / Отрабатываемые навыки
(ENG)
- Bitwise operations (`|`, `&`, `^`, `~`, shifts) for register-level control.
- Byte-by-byte protocol parsing with a state machine.
- XOR checksum calculation and data integrity validation.
- Circular buffer (FIFO) implementation with wrap-around indexing.
- Pointer arithmetic and manual memory/string handling.
- Binary serialization/deserialization of C structures.
- Finite state machine design for control logic.
- CMake-based build setup for small C projects.

(RU)
- Побитовые операции (`|`, `&`, `^`, `~`, сдвиги) для управления регистрами.
- Побайтовый разбор протокола на конечном автомате.
- Расчёт XOR-контрольной суммы и проверка целостности данных.
- Реализация кольцевого FIFO-буфера с циклическими индексами.
- Арифметика указателей и ручная работа с памятью/строками.
- Бинарная сериализация/десериализация C-структур.
- Проектирование конечного автомата для управляющей логики.
- Сборка небольших C-проектов через CMake.

## Possible Improvements / Возможные улучшения
(ENG)
- Add unit tests (e.g. Unity/CMocka) and run them via CTest.
- Split logic into `.h`/`.c` modules and keep `main.c` as a demo.
- Add CI (GitHub Actions) to build all projects on push.
- For `ring_buffer`: support overwrite-on-full mode and power-of-two optimization.
- For `parser_UART`: add timeout/reset handling and more command types.
- For `data_packer`: replace XOR with CRC-8/CRC-16 for stronger integrity checks.

(RU)
- Добавить модульные тесты (например, Unity/CMocka) и запуск через CTest.
- Разделить логику на `.h`/`.c` модули, оставив `main.c` как демонстрацию.
- Добавить CI (GitHub Actions) для сборки всех проектов при push.
- Для `ring_buffer`: добавить режим перезаписи при переполнении и оптимизацию для размера степени двойки.
- Для `parser_UART`: добавить обработку таймаута/сброса и больше типов команд.
- Для `data_packer`: заменить XOR на CRC-8/CRC-16 для более надёжной проверки целостности.
