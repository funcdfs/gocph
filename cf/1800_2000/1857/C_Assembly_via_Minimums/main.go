// link: htts://codeforces.com/conntest/1857/problem/C
// time: 2026p-12-05 00:22:07 https://github.com/funcdfs

// #region main
package main

import (
	"bufio"
	"fmt"
	"os"
	"runtime"
	"sort"
	"strings"
)

var _in, _out = new(bufio.Reader), new(bufio.Writer)
var _readCnt int

func _github_funcdfs[T any](sep, end string, arr ...T) {
	for idx := range arr {
		if idx > 0 {
			fmt.Fprint(_out, sep)
		}
		fmt.Fprint(_out, arr[idx])
	}
	fmt.Fprint(_out, end)
}
func main() {
	_in = bufio.NewReaderSize(os.Stdin, 1<<16)
	_out = bufio.NewWriterSize(os.Stdout, 1<<16)
	defer _out.Flush()
	defer func() { fmt.Fprintf(os.Stderr, "gocph read=%d\n", _readCnt) }()
	testCaseCnt := input[int]()
	for i := 0; i < testCaseCnt; i++ {
		solve(i + 1)
	}
}
func input[T any]() T {
	var value T
	n, err := fmt.Fscan(_in, &value)
	_readCnt += n
	if err != nil {
		fmt.Fprintf(os.Stderr, "[gocph] input 读取失败: %v\n", err)
	}
	return value
}
func inputSlice[T any](size int) []T {
	data := make([]T, size)
	for idx := 0; idx < size; idx++ {
		data[idx] = input[T]()
	}
	return data
}
func print[T any](arr ...T)             { _github_funcdfs("", "", arr...) }
func pln[T any](arr ...T)               { _github_funcdfs(" ", "\n", arr...) }
func printf(format string, args ...any) { fmt.Fprintf(_out, format, args...) }
func dbg(args ...any) {
	_, f, l, _ := runtime.Caller(1)
	fmt.Fprintf(os.Stderr, "L%d: ", l)
	msg := ""
	if f, err := os.Open(f); err == nil {
		defer f.Close()
		s := bufio.NewScanner(f)
		for i := 1; i <= l; i++ {
			s.Scan()
		}
		msg = s.Text()
		if i := strings.Index(msg, "dbg("); i >= 0 {
			msg = msg[i+4:]
			if i := strings.LastIndex(msg, ")"); i >= 0 {
				msg = msg[:i]
			}
		}
	}
	names := strings.Split(msg, ",")
	for i, v := range args {
		n := ""
		if i < len(names) {
			n = strings.TrimSpace(names[i])
		}
		if n != "" {
			fmt.Fprintf(os.Stderr, "[%s]={%v} ", n, v)
		} else {
			fmt.Fprintf(os.Stderr, "{%v} ", v)
		}
	}
	fmt.Fprintln(os.Stderr)
}

// #endregion main

// ----------------------------- /* Start of useful functions */ -----------------------------
func solve(_case int) {

	n := input[int]()
	b := inputSlice[int](n * (n - 1) / 2)

	sort.Ints(b)

	x := 0
	ans := make([]int, 0, n)
	for s := n - 1; s >= 1; s-- {
		ans = append(ans, b[x])
		x += s
	}
	// b[0]
	// b[0+n-1]
	// b[0+n-1+n-2]
	ans = append(ans, 1e9)
	pln(ans...)

	// ans := make([]int, 0, n)

	// // 5 4 3 2 1
	// //

	// hs := make(map[int]int)
	// for i := 0; i < len(b); i++ {
	// 	hs[b[i]]++
	// }
	// // x + x+1 ... == len(b) == n*(n-1)/2
	// // n == 4
	// // 3 3 3
	// // 5 5
	// // 7
	// val := n - 1
	// notZeroCnt := len(hs)
	// for notZeroCnt > 0 {
	// 	for k, v := range hs {
	// 		if v >= val {
	// 			hs[k] -= val
	// 			ans = append(ans, k)
	// 			if hs[k] == 0 {
	// 				delete(hs, k)
	// 				notZeroCnt--
	// 			}
	// 			val -= 1
	// 		} else {
	// 			break
	// 		}
	// 	}
	// }
	// ans = append(ans, 1e9)

}

// ----------------------------- /* End of useful functions */ -------------------------------
