package snippets

import (
	"encoding/json"
	"go/parser"
	"go/token"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"strings"
	"testing"
)

const snippetsDir = "../../snippets"

type snippet struct {
	Body []string `json:"body"`
}

// 读取 snippets/ 目录（含子目录）下的全部片段文件。键是相对路径，例如 "graph/tree"
func loadAll(t *testing.T) map[string]map[string]snippet {
	t.Helper()
	all := map[string]map[string]snippet{}
	err := filepath.WalkDir(snippetsDir, func(p string, d os.DirEntry, err error) error {
		// C++ 片段在 snippets/cpp/ 下，由 src/host/judge/cppTemplates.test.ts 用 g++ 检查
		if err == nil && d.IsDir() && d.Name() == "cpp" {
			return filepath.SkipDir
		}
		if err != nil || d.IsDir() || filepath.Ext(d.Name()) != ".json" {
			return err
		}
		raw, err := os.ReadFile(p)
		if err != nil {
			return err
		}
		file := map[string]snippet{}
		if err := json.Unmarshal(raw, &file); err != nil {
			t.Errorf("%s 不是合法的 JSON: %v", p, err)
			return nil
		}
		rel, _ := filepath.Rel(snippetsDir, p)
		all[strings.TrimSuffix(filepath.ToSlash(rel), ".json")] = file
		return nil
	})
	if err != nil {
		t.Fatalf("读取 snippets 目录失败: %v", err)
	}
	if _, ok := all["templates"]; !ok {
		t.Fatalf("缺少 templates.json")
	}
	return all
}

var (
	placeholder = regexp.MustCompile(`\$\{(\d+)(?::([^}]*))?\}`)
	tabstop     = regexp.MustCompile(`\$(\d+)`)
)

// 纯类型片段要填进别的声明里才成立，单独一行不是合法代码
var typeFragments = map[string]bool{"mapii": true, "mapiiii": true, "seti": true, "setii": true}

// VS Code 片段里 \\、\$、\} 是转义，插入后分别变成 \、$、}；先换成占位符，展开完再还原
var (
	escape   = strings.NewReplacer(`\\`, "\x00b", `\$`, "\x00d", `\}`, "\x00r")
	unescape = strings.NewReplacer("\x00b", `\`, "\x00d", "$", "\x00r", "}")
)

// 把 $1、${1:默认值}、$0 换成能通过语法检查的文本：有默认值用默认值，没有就用 x，光标位置 $0 换成空。
// 结果与 VS Code 实际插入的文本一致，包括转义的处理
func expand(body []string, cursor string) string {
	text := escape.Replace(strings.Join(body, "\n"))
	text = placeholder.ReplaceAllStringFunc(text, func(m string) string {
		if v := placeholder.FindStringSubmatch(m)[2]; v != "" {
			return v
		}
		return "x"
	})
	return unescape.Replace(tabstop.ReplaceAllStringFunc(text, func(m string) string {
		if m == "$0" {
			return cursor
		}
		return "x"
	}))
}

func TestEverySnippetParses(t *testing.T) {
	all := loadAll(t)
	total := 0
	for file, snippets := range all {
		for name, s := range snippets {
			if typeFragments[name] {
				continue
			}
			total++
			body := expand(s.Body, "")
			// 包级声明（类型、顶层函数）直接解析；写在函数里的闭包和语句则包进一个函数体再解析
			_, errTop := parser.ParseFile(token.NewFileSet(), "snippet.go", "package main\n"+body+"\n", parser.SkipObjectResolution)
			_, errInFunc := parser.ParseFile(token.NewFileSet(), "snippet.go", "package main\nfunc _snippetCheck() {\n"+body+"\n}\n", parser.SkipObjectResolution)
			_, errRaw := parser.ParseFile(token.NewFileSet(), "snippet.go", body, parser.SkipObjectResolution)
			if errTop == nil || errInFunc == nil || errRaw == nil {
				continue
			}
			t.Errorf("%s.json 的 %s 展开后不是合法的 Go 代码: %v / %v\n%s", file, name, errTop, errInFunc, body)
		}
	}
	if total < 100 {
		t.Errorf("片段数量异常: %d", total)
	}
}

// 模板是整个文件的骨架，光语法合法不够，还要能通过编译
func TestTemplatesCompile(t *testing.T) {
	goBin, err := exec.LookPath("go")
	if err != nil {
		t.Skip("环境里没有 go，跳过编译检查")
	}
	dir := t.TempDir()
	for name, s := range loadAll(t)["templates"] {
		// 光标位置换成一条占位语句；ttna 在 solve 里预读了 n 和 a，也要引用一下，否则编译报「声明未使用」
		cursor := "_ = 0"
		if name == "ttna" {
			cursor = "_ = n\n_ = a"
		}
		src := expand(s.Body, cursor)
		cmd := exec.Command(goBin, "build", "-o", os.DevNull, name+".go")
		cmd.Dir = dir
		cmd.Env = append(os.Environ(), "GOFLAGS=-mod=mod")
		if err := os.WriteFile(filepath.Join(dir, name+".go"), []byte(src), 0o644); err != nil {
			t.Fatal(err)
		}
		if out, err := cmd.CombinedOutput(); err != nil {
			t.Errorf("模板 %s 编译失败:\n%s", name, out)
		}
	}
}
