
all: s21_cat s21_grep

s21_cat:
	$(MAKE) -C cat

s21_grep:
	$(MAKE) -C grep


clean:
	$(MAKE) -C cat clean
	$(MAKE) -C grep clean

test:
	cd cat && ./tests_cat.sh
	cd grep && ./tests_grep.sh

.PHONY: all s21_cat s21_grep clean test