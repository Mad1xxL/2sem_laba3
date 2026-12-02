# Лабораторная работа №3, Go
#   make            — демонстрация (go run .)
#   make test       — тесты (testing + testify)
#   make cover      — тесты с покрытием, HTML-отчёт coverage.html
#   make bench      — бенчмарки
#   make lint       — линтеры gofmt, go vet, golangci-lint

run:
	go run .

test:
	go test ./... -v

cover:
	go test ./structures -coverprofile=coverage.out
	go tool cover -func=coverage.out
	go tool cover -html=coverage.out -o coverage.html
	@echo "HTML-отчёт: coverage.html"

bench:
	go test ./structures -run=NONE -bench=. -benchmem

lint:
	gofmt -l .
	go vet ./...
	golangci-lint run ./...
	@echo "Линтеры: замечаний нет"

clean:
	rm -rf data coverage.out coverage.html

.PHONY: run test cover bench lint clean
