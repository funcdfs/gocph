package main

import (
	"testing"

	. "github.com/funcdfs/gocph/tool/testutil"
)

// Contest: Codeforces - Codeforces Round 891 (Div. 3) - C. Assembly via Minimums
// URL: https://codeforces.com/contest/1857/problem/C
// Time: 2026-12-05 00:22:07

func TestSolution(t *testing.T) {
	Run(t, []Case{
		// case 1
		C(`
5
3
1 3 1
2
10
4
7 5 3 5 3 3
5
2 2 2 2 2 2 2 2 2 2
5
3 0 0 -2 0 -2 0 0 -2 -2
`, `
1 3 3
10 10
7 5 3 12
2 2 2 2 2
0 -2 0 3 5
`),
	}, main)
}

/*

*/
