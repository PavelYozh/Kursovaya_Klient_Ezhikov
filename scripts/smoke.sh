#!/usr/bin/env bash
# Смоук-тест: позитивный сценарий полного цикла
# Использует тестовый сервер из ЭИОС (server_static)
set -u
cd "$(dirname "$0")/.."

# Путь к серверу из ЭИОС — можно переопределить через переменную окружения
SERVER_BIN="${VSERVER_BIN:-$HOME/eios_server/server_static}"

if [ ! -x "$SERVER_BIN" ]; then
    echo "ОШИБКА: тестовый сервер не найден: $SERVER_BIN"
    echo "Установите VSERVER_BIN=/путь/к/server_static или положите файл в ~/eios_server/"
    exit 1
fi

# Учётные данные по инструкции к server_static
printf 'user:P@ssW0rd\n' > scripts/my.conf

# Входные данные: 3 вектора
python3 - <<'PY'
import struct
vecs = [[1.0, 2.0, 3.0], [-1.2, -3.3], [2.234e12]]
with open('scripts/data.bin', 'wb') as f:
    f.write(struct.pack('<I', len(vecs)))
    for v in vecs:
        f.write(struct.pack('<I', len(v)))
        f.write(struct.pack('<%df' % len(v), *v))
PY

# Запуск сервера НАШЕЙ вариантности
"$SERVER_BIN" -T float -H SHA256 -S client &
SRV_PID=$!
sleep 0.5

# Запуск клиента
./vclient -a 127.0.0.1 -i scripts/data.bin -o scripts/res.bin -c scripts/my.conf
RC=$?

# Остановка сервера
kill $SRV_PID 2>/dev/null
wait $SRV_PID 2>/dev/null

echo "client exit code: $RC"

# Проверка результатов
python3 - <<'PY'
import struct
d = open('scripts/res.bin','rb').read()
n = struct.unpack('<I', d[:4])[0]
res = struct.unpack('<%df' % n, d[4:4+4*n])
print('results:', n, res)
assert n == 3
# Сервер из ЭИОС считает СУММУ элементов вектора
assert abs(res[0] - 6.0) < 1e-6, f"vector 0: expected 6.0, got {res[0]}"
assert abs(res[1] + 4.5) < 1e-6, f"vector 1: expected -4.5, got {res[1]}"
assert abs(res[2] - 2.234e12) < 1e6, f"vector 2: expected ~2.234e12, got {res[2]}"
print('SMOKE OK')
PY
