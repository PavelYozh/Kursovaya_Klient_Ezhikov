#!/usr/bin/env bash
# Функциональные (приёмочные) тесты программы-клиента vclient
# Запуск: ./scripts/functional_tests.sh
set -u
cd "$(dirname "$0")/.."

# Автосборка клиента, если бинарник отсутствует
if [ ! -x ./vclient ]; then
    echo "Сборка vclient..."
    make || { echo "ОШИБКА: сборка не удалась"; exit 1; }
fi

LOG="test_functional.log"
> "$LOG"

SERVER_BIN="${VSERVER_BIN:-$HOME/eios_server/server_static}"
CLIENT="./vclient"
PASS=0
FAIL=0

GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

check() {
    local name="$1"
    local expected="$2"
    shift 2
    local output
    output=$("$@" 2>&1)
    local code=$?
    {
        echo "======================================="
        echo "Тест: $name"
        echo "Команда: $*"
        echo "Код возврата: $code"
        echo "Вывод: $output"
        echo "Ожидалось: $expected"
    } >> "$LOG"
    if echo "$output" | grep -qE "$expected"; then
        echo -e "${GREEN}[PASS]${NC} $name"
        PASS=$((PASS+1))
    else
        echo -e "${RED}[FAIL]${NC} $name (код=$code)"
        FAIL=$((FAIL+1))
    fi
}

echo "=== Функциональное тестирование ===" | tee -a "$LOG"

# Подготовка тестовых данных
python3 - <<'PY'
import struct
with open('valid.bin','wb') as f:
    f.write(struct.pack('<I', 3))
    for v in [[1.0,2.0,3.0],[-1.2,-3.3],[2.234e12]]:
        f.write(struct.pack('<I', len(v)))
        f.write(struct.pack('<%df'%len(v), *v))
PY
printf 'user:P@ssW0rd\n' > auth.conf
printf 'user:wrong_pass\n' > bad.conf

# Сценарий 1: проверка справки
check "Справка без параметров" "Программная реализация|Allowed" $CLIENT
check "Справка -h"              "Программная реализация|Allowed" $CLIENT -h
check "Справка --help"          "Программная реализация|Allowed" $CLIENT --help

# Сценарий 2: ошибки параметров командной строки
check "Нет параметра -a"     "UserInterface::parseArgs|required" $CLIENT -i valid.bin -o out.bin
check "Неизвестный параметр" "UserInterface::parseArgs|unknown"  $CLIENT -a 127.0.0.1 -i valid.bin -o out.bin --unknown

# Сценарий 3: ошибки чтения и записи файлов
check "Несуществующий файл" "DataReader" $CLIENT -a 127.0.0.1 -i nonexistent.bin -o out.bin
check "Пустой файл"         "DataReader" $CLIENT -a 127.0.0.1 -i /dev/null -o out.bin

# Сценарий 4: ошибки сетевого взаимодействия
check "Сервер недоступен" "Communicator|system_error" $CLIENT -a 10.255.255.1 -p 33333 -i valid.bin -o out.bin -c auth.conf

# Сценарий 5: полный цикл работы (энд-ту-энд)
if [ -x "$SERVER_BIN" ]; then
    "$SERVER_BIN" -T float -H SHA256 -S client &
    SRV=$!
    sleep 0.5
    OUTPUT=$($CLIENT -a 127.0.0.1 -i valid.bin -o out.bin -c auth.conf 2>&1)
    RC=$?
    {
        echo "======================================="
        echo "Тест: Полный цикл работы"
        echo "Код возврата: $RC"
        echo "Вывод: $OUTPUT"
        echo "Ожидалось: код 0 и наличие файла out.bin"
    } >> "$LOG"
    if [ $RC -eq 0 ] && [ -f out.bin ]; then
        echo -e "${GREEN}[PASS]${NC} Полный цикл работы"
        PASS=$((PASS+1))
    else
        echo -e "${RED}[FAIL]${NC} Полный цикл работы (код=$RC)"
        FAIL=$((FAIL+1))
    fi
    kill $SRV 2>/dev/null
    wait $SRV 2>/dev/null
else
    echo "[SKIP] Полный цикл работы (нет тестового сервера)"
fi

# Очистка
rm -f valid.bin auth.conf bad.conf out.bin

echo "=======================================" | tee -a "$LOG"
echo "Итого: пройдено $PASS, провалено $FAIL" | tee -a "$LOG"
echo "Полный лог: $LOG" | tee -a "$LOG"

[ $FAIL -eq 0 ]
