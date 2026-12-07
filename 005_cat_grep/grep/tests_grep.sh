FAIL=0
TOTAL=0

check() {
    description="$1"
    shift
    TOTAL=$((TOTAL + 1))

    actual=$(./s21_grep "$@" 2>&1); actual_rc=$?
    expected=$(busybox grep "$@" 2>&1); expected_rc=$?

    if [ "$actual" = "$expected" ] && [ "$actual_rc" = "$expected_rc" ]; then
        echo "OK   [$TOTAL] $description"
    else
        echo "FAIL [$TOTAL] $description"
        echo "     s21: rc=$actual_rc output=«$actual»"
        echo "     bb : rc=$expected_rc output=«$expected»"
        FAIL=1
    fi
}

printf "apple banana\n" > t_basic.txt
printf "Apple APPLE\n" > t_case.txt
printf "aaa bbb\naaa\nbbb\n" > t_multi.txt
printf "line1\nline2\nline3\n" > t_lines.txt
printf "" > t_empty.txt
printf "o o o\n" > t_oo.txt
printf "a\nb\n" > t_pats.txt

# Базовые флаги
check "базовый поиск"               "a" t_basic.txt
check "-i регистр"                  "-i" "APPLE" t_case.txt
check "-v инверсия"                 "-v" "a" t_basic.txt
check "-c счётчик"                  "-c" "a" t_basic.txt
check "-n номер строки"             "-n" "a" t_basic.txt
check "-l имя файла"                "-l" "a" t_basic.txt
check "-e несколько шаблонов"       "-e" "a" "-e" "b" t_basic.txt

# Бонусные флаги
check "-o только совпадения"        "-o" "a" t_basic.txt
check "-o несколько совпадений"     "-o" "o" t_oo.txt
check "-h подавление имени"         "-h" "a" t_basic.txt t_multi.txt
check "-s подавление ошибок"        "-s" "a" no_such_file.txt
check "-f шаблоны из файла"         "-f" t_pats.txt t_basic.txt

# Комбинации
check "-iv"                         "-iv" "APPLE" t_case.txt
check "-in"                         "-in" "a" t_basic.txt
check "-ic"                         "-ic" "a" t_basic.txt
check "-il"                         "-il" "a" t_basic.txt
check "-vc"                         "-vc" "a" t_basic.txt
check "-on"                         "-on" "a" t_basic.txt
check "-oi"                         "-oi" "APPLE" t_case.txt
check "-oh"                         "-oh" "a" t_basic.txt t_multi.txt

# --- Крайние случаи ---
check "пустой файл"                 "a" t_empty.txt
# check "несуществующий файл"         "a" no_such_file.txt
check "несколько файлов (префикс)"  "a" t_basic.txt t_multi.txt
check "exit code: нет совпадений"   "zzz" t_basic.txt
check "exit code: есть совпадения"  "a" t_basic.txt

echo ""
if [ "$FAIL" -eq 0 ]; then
    echo "Все $TOTAL тестов прошли."
    exit 0
else
    echo "Есть проваленные тесты (из $TOTAL)."
    exit 1
fi