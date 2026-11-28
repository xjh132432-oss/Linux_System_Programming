# Day09 Workflow

## 1. 进程等待与回收

创建两个子进程：

- Child A 等待后返回退出码 10。
- Child B 等待后返回退出码 20。

父进程先通过 waitpid(pid2, &status, 0) 指定等待 Child B。

随后通过 wait(&status) 回收剩余的 Child A。

通过 WIFEXITED() 和 WEXITSTATUS() 获取退出状态。

## 2. 非阻塞等待

编写 02_wait_nohang.cpp：

- fork() 创建子进程。
- 子进程 sleep(5) 后返回 30。
- 父进程使用 waitpid(pid1, &status, WNOHANG)。
- 根据返回值判断子进程是否仍在运行。
- 每次非阻塞检查后间隔一秒。
- 子进程结束后获取退出码。

## 3. 信号终止

编写 03_signal_exit.cpp：

- fork() 创建子进程。
- 子进程调用 raise(SIGTERM)。
- 父进程使用 waitpid() 回收子进程。
- 使用 WIFSIGNALED() 判断信号终止。
- 使用 WTERMSIG() 获取信号编号。

## 4. 推荐提交信息

feat(linux): practice process management and exit status