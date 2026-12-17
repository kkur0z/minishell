# Minishell

Repository Link: [here](https://github.com/kkur0z/minishell)
English: [README.md](README.md)

Minishell は、42 カリキュラムの課題として C で実装した小さな対話型 shell です。Bash に近いプロンプトを持ち、コマンド実行、環境変数、リダイレクト、パイプ、クォート、展開、課題で求められる built-in commands を扱います。

## 機能

- GNU Readline を使った対話型プロンプトとコマンド履歴。
- `PATH`、相対パス、絶対パスによる外部コマンド実行。
- built-ins: `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`。
- 環境変数の管理と展開。`$?` にも対応。
- single quote と double quote の処理。
- リダイレクト: `<`, `>`, `>>`, `<<`、実装上は stderr 用の `2>` にも対応。
- `|` によるパイプ。
- `;` によるコマンド列。
- 対話モードでの `Ctrl-C`, `Ctrl-D`, `Ctrl-\` の signal 処理。

## 前提条件

- `cc`
- `make`
- GNU Readline development library
- Git submodule support

macOS では、Makefile はデフォルトでシステムの Readline 互換レイヤーを使います。Homebrew の Readline を使いたい場合は、先にインストールして `READLINE=brew` を指定してください。

Linux では Readline の開発パッケージをインストールしてください。例:

```sh
sudo apt-get install libreadline-dev
```

## インストール

リポジトリを clone し、submodule を初期化します。

```sh
git clone <repository-url>
cd minishell
git submodule update --init --recursive
```

ビルドします。

```sh
make
```

macOS で Homebrew Readline を使う場合:

```sh
make READLINE=brew
```

Homebrew の Readline が標準的な場所にない場合は、prefix を明示します。

```sh
make READLINE=brew BREW_READLINE_PREFIX=/path/to/readline
```

## 使い方

shell を起動します。

```sh
./minishell
```

試せるコマンド例:

```sh
pwd
echo hello world
echo "$HOME"
echo $?
ls -la | grep minishell
cat < infile > outfile
cat << EOF
hello from heredoc
EOF
export NAME=minishell
env
cd ..
exit
```

## 開発フロー

よく使う Makefile target:

```sh
make
make clean
make fclean
make re
```

Readline の選択は `READLINE` Makefile 変数で切り替えます。

- `READLINE=apple`: macOS のデフォルト。
- `READLINE=brew`: macOS で Homebrew Readline を使う場合。
- `READLINE=linux`: Linux のデフォルト。

## テストとチェック

このリポジトリには、committed な自動テストコマンドはありません。ローカルでは次の確認が役立ちます。

```sh
make
norminette
```

メモリチェックは Linux で Valgrind を使ってください。Readline 由来の reachable allocations が表示されることがありますが、このプロジェクトのコードから発生した leak を重点的に確認します。

## プロジェクト構成

```text
.
|-- Makefile
|-- main.c
|-- minishell.h
|-- defined.h
|-- command/    # built-ins とコマンド実行
|-- env/        # 環境変数リストと export/env/unset の補助処理
|-- expand/     # 変数展開と quote removal
|-- parse/      # AST parser
|-- redirects/  # redirection と heredoc の処理
|-- signal/     # 対話モードと子プロセスの signal 処理
|-- tokenize/   # lexer/tokenizer
`-- libft/      # 必須の libft submodule
```

## トラブルシューティング

`make` が `libft.h` not found で失敗する場合は、submodule を初期化してください。

```sh
git submodule update --init --recursive
```

macOS で Readline が見つからない場合は、Homebrew の設定を試してください。

```sh
brew install readline
make READLINE=brew
```

それでも Homebrew Readline を見つけられない場合は、インストールセクションの例のように `BREW_READLINE_PREFIX` を指定してください。
