package main

import (
	"fmt"
	"os"

	"laba3/structures"
)

func showArray() {
	fmt.Println("\n===== Array =====")
	arr := structures.NewArray()
	arr.PushBack("a")
	arr.PushBack("b")
	arr.PushBack("c")
	_ = arr.Insert(1, "x")
	fmt.Println("PushBack a b c, Insert(1, x):", arr)
	value, _ := arr.Get(2)
	fmt.Printf("Get(2) = %s, Find(c) = %d\n", value, arr.Find("c"))
	removed, _ := arr.Remove(1)
	fmt.Println("Remove(1) ->", removed+":", arr)
	if _, err := arr.Get(10); err != nil {
		fmt.Println("Get(10): ошибка —", err)
	}
	_ = arr.SaveBinary("data/array.bin")
	_ = arr.SaveText("data/array.txt")
	loaded := structures.NewArray()
	_ = loaded.LoadBinary("data/array.bin")
	fmt.Println("Сохранили и загрузили из файла:", loaded)
}

func showForwardList() {
	fmt.Println("\n===== ForwardList (односвязный) =====")
	list := structures.NewForwardList()
	list.PushBack("b")
	list.PushBack("c")
	list.PushFront("a")
	list.InsertAfter("c", "d")
	fmt.Println("PushBack b c, PushFront a, InsertAfter(c, d):", list)
	front, _ := list.PopFront()
	fmt.Println("PopFront ->", front+":", list)
	back, _ := list.PopBack()
	fmt.Println("PopBack ->", back+":", list)
	after, _ := list.RemoveAfter("b")
	fmt.Println("RemoveAfter(b) ->", after+":", list)
	_ = list.SaveText("data/forward_list.txt")
	loaded := structures.NewForwardList()
	_ = loaded.LoadText("data/forward_list.txt")
	fmt.Println("Сохранили и загрузили из файла:", loaded)
}

func showDoublyList() {
	fmt.Println("\n===== DoublyList (двусвязный) =====")
	list := structures.NewDoublyList()
	list.PushBack("a")
	list.PushBack("b")
	list.PushBack("c")
	list.InsertBefore("c", "x")
	fmt.Println("PushBack a b c, InsertBefore(c, x):", list)
	fmt.Println("Обратный порядок:", list.StringReverse())
	before, _ := list.RemoveBefore("c")
	fmt.Println("RemoveBefore(c) ->", before+":", list)
	back, _ := list.PopBack()
	fmt.Println("PopBack ->", back+":", list)
	_ = list.SaveBinary("data/doubly_list.bin")
	loaded := structures.NewDoublyList()
	_ = loaded.LoadBinary("data/doubly_list.bin")
	fmt.Println("Сохранили и загрузили из файла:", loaded)
}

func showStackAndQueue() {
	fmt.Println("\n===== Stack и Queue =====")
	stack := structures.NewStack()
	queue := structures.NewQueue()
	for _, value := range []string{"1", "2", "3"} {
		stack.Push(value)
		queue.Push(value)
	}
	fmt.Println("Stack после Push 1 2 3:", stack)
	top, _ := stack.Pop()
	fmt.Println("Stack.Pop ->", top, "(последний пришёл — первый ушёл)")
	fmt.Println("Queue после Push 1 2 3:", queue)
	first, _ := queue.Pop()
	fmt.Println("Queue.Pop ->", first, "(первый пришёл — первый ушёл)")
	_ = stack.SaveText("data/stack.txt")
	_ = queue.SaveText("data/queue.txt")
}

// fillTable принимает интерфейс HashTable,
// поэтому работает с любой хеш-таблицей (полиморфизм)
func fillTable(table structures.HashTable, name string) {
	table.Insert("apple", "1")
	table.Insert("banana", "2")
	table.Insert("cherry", "3")
	table.Insert("apple", "100") // такой ключ уже есть — значение заменится
	value, _ := table.Find("banana")
	fmt.Println(name+":", table)
	removed := table.Remove("cherry")
	fmt.Printf("  Find(banana) = %s, Remove(cherry) = %t, Contains(cherry) = %t\n",
		value, removed, table.Contains("cherry"))
}

func showHashTables() {
	fmt.Println("\n===== Хеш-таблицы =====")
	chain := structures.NewChainHashTable()
	cuckoo := structures.NewCuckooHashTable()
	fillTable(chain, "Метод цепочек")
	fillTable(cuckoo, "Метод кукушки")
	_ = chain.SaveBinary("data/chain.bin")
	_ = cuckoo.SaveText("data/cuckoo.txt")
}

func showTree() {
	fmt.Println("\n===== CompleteBinaryTree =====")
	tree := structures.NewCompleteBinaryTree()
	for value := 1; value <= 7; value++ {
		tree.Insert(value)
	}
	fmt.Println(tree.Draw())
	fmt.Println("В ширину:", tree.LevelOrder())
	fmt.Printf("InOrder: %s, PreOrder: %s, PostOrder: %s\n", tree.InOrder(), tree.PreOrder(), tree.PostOrder())
	tree.Remove(2)
	fmt.Println("Remove(2) — на его место встаёт последний узел 7:", tree.LevelOrder())
	fmt.Printf("Height = %d, Size = %d\n", tree.Height(), tree.Size())
	_ = tree.SaveBinary("data/tree.bin")
	loaded := structures.NewCompleteBinaryTree()
	_ = loaded.LoadBinary("data/tree.bin")
	fmt.Println("Сохранили и загрузили из файла:", loaded.LevelOrder())
}

func main() {
	if err := os.MkdirAll("data", 0o755); err != nil {
		fmt.Println("Ошибка:", err)
		return
	}
	showArray()
	showForwardList()
	showDoublyList()
	showStackAndQueue()
	showHashTables()
	showTree()
}
