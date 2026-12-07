FAIL=0
TOTAL=0

check() {
    description="$1"
    shift
    TOTAL=$((TOTAL + 1))

    actual=$(./s21_cat "$@" 2>&1); actual_rc=$?
    expected=$(busybox cat "$@" 2>&1); expected_rc=$?

    if [ "$actual" = "$expected" ] && [ "$actual_rc" = "$expected_rc" ]; then
        echo "OK   [$TOTAL] $description (busybox)"
    else
        echo "FAIL [$TOTAL] $description (busybox)"
        echo "     s21: rc=$actual_rc output=«$actual»"
        echo "     bb : rc=$expected_rc output=«$expected»"
        FAIL=1
    fi
}

check_gnu() {
    description="$1"
    shift
    TOTAL=$((TOTAL + 1))

    actual=$(./s21_cat "$@" 2>&1); actual_rc=$?
    expected=$(cat "$@" 2>&1); expected_rc=$?

    if [ "$actual" = "$expected" ] && [ "$actual_rc" = "$expected_rc" ]; then
        echo "OK   [$TOTAL] $description (GNU)"
    else
        echo "FAIL [$TOTAL] $description (GNU)"
        echo "     s21: rc=$actual_rc output=«$actual»"
        echo "     gnu: rc=$expected_rc output=«$expected»"
        FAIL=1
    fi
}


printf "hello\nworld\n" > t_basic.txt
printf "line1\n\nline3\n" > t_blank.txt
printf "a\tb\nc\td\n" > t_tabs.txt
printf "no newline at end" > t_nonl.txt
printf "" > t_empty.txt
printf "one\ntwo\nthree\n" > t_num.txt
printf "a\n\n\n\nb\n" > t_multi_blank.txt

check "базовый вывод"              t_basic.txt
check "-n нумерация"               -n t_num.txt
check "-b нумерация непустых"      -b t_blank.txt
check "-v показ непечатаемых"      -v t_tabs.txt
check "-e (v+E)"                   -e t_basic.txt
check "-t (v+T)"                   -t t_tabs.txt
check "пустой файл"                t_empty.txt
check "файл без перевода строки"   t_nonl.txt
check "-nb приоритет у -b"              -nb t_num.txt t_blank.txt
check "-bn приоритет у -b"              -bn t_num.txt t_blank.txt

check_gnu "-s сжатие пустых строк" -s t_multi_blank.txt
check_gnu "-E показ концов строк"  -E t_basic.txt
check_gnu "-T показ табов"         -T t_tabs.txt
check_gnu "-nE"                    -nE t_basic.txt
check_gnu "-bE"                    -bE t_blank.txt
check_gnu "-sE"                    -sE t_multi_blank.txt
check_gnu "-vE"                    -vE t_tabs.txt
check_gnu "-vT"                    -vT t_tabs.txt
check_gnu "-sT"                    -sT t_multi_blank.txt

# --- Несколько файлов и stdin ---
check "несколько файлов"            t_basic.txt t_num.txt
check "-n с несколькими файлами"    -n t_basic.txt t_num.txt

# stdin: подаём данные через pipe, сравниваем с busybox
TOTAL=$((TOTAL + 1))
actual=$(echo "from stdin" | ./s21_cat - 2>&1); actual_rc=$?
expected=$(echo "from stdin" | busybox cat - 2>&1); expected_rc=$?
if [ "$actual" = "$expected" ] && [ "$actual_rc" = "$expected_rc" ]; then
    echo "OK   [$TOTAL] stdin через - (busybox)"
else
    echo "FAIL [$TOTAL] stdin через - (busybox)"
    echo "     s21: rc=$actual_rc output=«$actual»"
    echo "     bb : rc=$expected_rc output=«$expected»"
    FAIL=1
fi

# --- Несуществующий файл: сравниваем только код (текст не важен по ТЗ) ---
TOTAL=$((TOTAL + 1))
./s21_cat no_such_file.txt >/dev/null 2>&1; s21_rc=$?
busybox cat no_such_file.txt >/dev/null 2>&1; bb_rc=$?
if [ "$s21_rc" = "$bb_rc" ]; then
    echo "OK   [$TOTAL] несуществующий файл (только код)"
else
    echo "FAIL [$TOTAL] несуществующий файл (код: s21=$s21_rc, bb=$bb_rc)"
    FAIL=1
fi

# --- Итог ---
echo ""
if [ "$FAIL" -eq 0 ]; then
    echo "Все $TOTAL тестов прошли."
    exit 0
else
    echo "Есть проваленные тесты (из $TOTAL)."
    exit 1
fi