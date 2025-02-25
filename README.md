# Done
### 1.split_input("aaa bbb"->"aaa","bbb)
- 2/9update　＊libftであり、、、ft_splitです

### 2.command:pwd,ls,cat... (fork,execvp使い)

- fork(),execvp()について(2/9update　＊PS使えない)
pipexであり

- fork()、waitpid()(一緒に使う)

- execl() execlp() execle() execv() execvp() execve()
六兄弟！！
42で使えますのは　execve　！

* access(cmd, X_OK) == 0 できるか？確認用
* F_OK → ある？
* R_OK → 読める？
* W_OK → 書ける？
* X_OK → できる？


### 3.command:exit(breakすればいい)
### 4.command:cd(chdir,getenv使い)
### 5.環境変数
1. print command:export
2. set (change or add) command: export aaa=123
3. del command: unset aaa

- export key=valueって, keyの最初の文字は必ず 英字 or _

### 6.command: ls|grep txt
### 7.command: ls|grep txt|sort|wc -l

- fork(),waitpid()
- pipe(),close(),dup2()

<br>

# In Progress
### command: echo hello > file.txt
### command: ls && echo success , false || echo failed

<br>

# To Do

### norminette check
### valgrind check
