# Лабораторная работа №3, C++
#   make            — собрать и запустить демонстрацию
#   make test       — тесты GoogleTest, Boost.Test и Catch2
#   make coverage   — покрытие кода тестами каждого фреймворка (HTML в папке coverage/)
#   make bench      — бенчмарки Google Benchmark
#   make lint       — линтеры clang-tidy и cppcheck
#   make clean      — удалить всё собранное

CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS =

# На Mac библиотеки ставятся через Homebrew, а llvm-cov вызывается через xcrun
ifeq ($(shell uname),Darwin)
    BREW := $(shell brew --prefix)
    CXXFLAGS += -I$(BREW)/include
    LDFLAGS += -L$(BREW)/lib
    XCRUN = xcrun
    TIDY = $(BREW)/opt/llvm/bin/clang-tidy
    TIDY_FLAGS = -isysroot $(shell xcrun --show-sdk-path)
else
    XCRUN =
    TIDY = clang-tidy
    TIDY_FLAGS =
endif

SRC = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h)

.PHONY: run test coverage bench lint clean

run: build/demo
	cd build && ./demo

build/demo: app/main.cpp $(SRC) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) app/main.cpp $(SRC) -o $@

build/test_gtest: tests/gtest/*.cpp $(SRC) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/gtest/*.cpp $(SRC) -o $@ $(LDFLAGS) -lgtest -lgtest_main -pthread

build/test_boost: tests/boost/*.cpp $(SRC) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/boost/*.cpp $(SRC) -o $@ $(LDFLAGS)

build/test_catch2: tests/catch2/*.cpp $(SRC) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/catch2/*.cpp $(SRC) -o $@ $(LDFLAGS) -lCatch2Main -lCatch2

test: build/test_gtest build/test_boost build/test_catch2
	cd build && ./test_gtest
	cd build && ./test_boost
	cd build && ./test_catch2

# Покрытие: компилятор вставляет в программу счётчики, тесты их заполняют,
# llvm-cov по счётчикам строит отчёт. Отдельный HTML-отчёт для каждого фреймворка
COVFLAGS = $(CXXFLAGS) -fprofile-instr-generate -fcoverage-mapping

coverage:
	mkdir -p build
	$(CXX) $(COVFLAGS) tests/gtest/*.cpp $(SRC) -o build/cov_gtest $(LDFLAGS) -lgtest -lgtest_main -pthread
	$(CXX) $(COVFLAGS) tests/boost/*.cpp $(SRC) -o build/cov_boost $(LDFLAGS)
	$(CXX) $(COVFLAGS) tests/catch2/*.cpp $(SRC) -o build/cov_catch2 $(LDFLAGS) -lCatch2Main -lCatch2
	for fw in gtest boost catch2; do \
	    (cd build && LLVM_PROFILE_FILE=$$fw.profraw ./cov_$$fw > /dev/null) && \
	    $(XCRUN) llvm-profdata merge build/$$fw.profraw -o build/$$fw.profdata && \
	    echo "===== Покрытие тестами $$fw =====" && \
	    $(XCRUN) llvm-cov report build/cov_$$fw -instr-profile=build/$$fw.profdata $(SRC) && \
	    $(XCRUN) llvm-cov show build/cov_$$fw -instr-profile=build/$$fw.profdata $(SRC) \
	        -format=html -output-dir=coverage/$$fw; \
	done
	@echo "HTML-отчёты: coverage/gtest/index.html, coverage/boost/index.html, coverage/catch2/index.html"

build/bench: bench/bench.cpp $(SRC) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -O2 bench/bench.cpp $(SRC) -o $@ $(LDFLAGS) -lbenchmark -pthread

bench: build/bench
	./build/bench

# useStlAlgorithm отключено: циклы в структурах написаны вручную специально
lint:
	$(TIDY) --quiet $(SRC) app/main.cpp -- $(CXXFLAGS) $(TIDY_FLAGS) 2> /dev/null
	cppcheck --quiet --enable=warning,style,performance --std=c++17 --error-exitcode=1 \
	    --suppress=missingIncludeSystem --suppress=useStlAlgorithm -Iinclude src app
	@echo "Линтеры: замечаний нет"

clean:
	rm -rf build coverage
