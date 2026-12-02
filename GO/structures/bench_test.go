package structures


import (
	"strconv"
	"testing"
)

func BenchmarkArrayPushBack(b *testing.B) {
	for _, n := range []int{1000, 10000, 100000} {
		b.Run("n="+strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				arr := NewArray()
				for j := 0; j < n; j++ {
					arr.PushBack("x")
				}
			}
		})
	}
}

// Удаление всех элементов с конца
func BenchmarkListPopBack(b *testing.B) {
	for _, n := range []int{1000, 2000, 4000} {
		b.Run("ForwardList/n="+strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				list := NewForwardList()
				for j := 0; j < n; j++ {
					list.PushBack("x")
				}
				for list.Size() > 0 {
					_, _ = list.PopBack()
				}
			}
		})
		b.Run("DoublyList/n="+strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				list := NewDoublyList()
				for j := 0; j < n; j++ {
					list.PushBack("x")
				}
				for list.Size() > 0 {
					_, _ = list.PopBack()
				}
			}
		})
	}
}

func BenchmarkStackQueue(b *testing.B) {
	for _, n := range []int{1000, 10000, 100000} {
		b.Run("Stack/n="+strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				stack := NewStack()
				for j := 0; j < n; j++ {
					stack.Push("x")
				}
				for stack.Size() > 0 {
					_, _ = stack.Pop()
				}
			}
		})
		b.Run("Queue/n="+strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				queue := NewQueue()
				for j := 0; j < n; j++ {
					queue.Push("x")
				}
				for queue.Size() > 0 {
					_, _ = queue.Pop()
				}
			}
		})
	}
}

func BenchmarkHashInsert(b *testing.B) {
	for _, tt := range tables {
		for _, n := range []int{1000, 10000, 100000} {
			b.Run(tt.name+"/n="+strconv.Itoa(n), func(b *testing.B) {
				for i := 0; i < b.N; i++ {
					table := tt.create()
					for j := 0; j < n; j++ {
						table.Insert("key"+strconv.Itoa(j), "v")
					}
				}
			})
		}
	}
}

func BenchmarkHashFind(b *testing.B) {
	for _, tt := range tables {
		for _, n := range []int{1000, 10000, 100000} {
			table := tt.create()
			for j := 0; j < n; j++ {
				table.Insert("key"+strconv.Itoa(j), "v")
			}
			b.Run(tt.name+"/n="+strconv.Itoa(n), func(b *testing.B) {
				for i := 0; i < b.N; i++ {
					table.Find("key500")
				}
			})
		}
	}
}

// Вставка в дерево ищет свободное место обходом в ширину
func BenchmarkTreeInsert(b *testing.B) {
	for _, n := range []int{1000, 2000, 4000} {
		b.Run("n="+strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				makeTree(n)
			}
		})
	}
}

func BenchmarkSave(b *testing.B) {
	arr := NewArray()
	for i := 0; i < 10000; i++ {
		arr.PushBack("key" + strconv.Itoa(i))
	}
	dir := b.TempDir()
	b.Run("Binary", func(b *testing.B) {
		for i := 0; i < b.N; i++ {
			_ = arr.SaveBinary(dir + "/bench.bin")
		}
	})
	b.Run("Text", func(b *testing.B) {
		for i := 0; i < b.N; i++ {
			_ = arr.SaveText(dir + "/bench.txt")
		}
	})
}
