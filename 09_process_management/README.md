# Day09 - Process Management

## 1. 学习目标

掌握 Linux 父子进程的等待、回收和退出状态获取，理解僵尸进程、孤儿进程，以及正常退出和信号终止的区别。

## 2. 核心概念

### 2.1 进程生命周期

基本过程：

1. 父进程调用 fork() 创建子进程。
2. 父子进程分别执行。
3. 子进程结束。
4. 父进程调用 wait() 或 waitpid() 获取子进程退出状态并回收子进程。

### 2.2 僵尸进程

子进程已经结束，但父进程尚未调用 wait() 或 waitpid() 回收它。

子进程不再运行，但内核仍保留其退出状态等信息。

### 2.3 孤儿进程

父进程先于子进程结束，子进程仍然运行。

孤儿进程通常会被系统中的收养进程接管。

## 3. wait()

头文件：

    #include <sys/types.h>
    #include <sys/wait.h>
    #include <unistd.h>

函数原型：

    pid_t wait(int *wstatus);

作用：

等待任意一个子进程结束，并回收该子进程。

返回值：

- 大于 0：被回收子进程的 PID。
- -1：调用失败。

如果不需要获取退出状态，可以传入 nullptr。

## 4. waitpid()

函数原型：

    pid_t waitpid(pid_t pid, int *wstatus, int options);

常见参数：

- pid > 0：等待指定 PID 的子进程。
- pid == -1：等待任意一个子进程。
- options == 0：阻塞等待。
- options == WNOHANG：非阻塞等待。

返回值：

- 大于 0：成功回收的子进程 PID。
- 等于 0：使用 WNOHANG 时，指定子进程尚未结束。
- -1：调用失败。

wait() 在等待行为上等价于：

    waitpid(-1, &status, 0);

## 5. WNOHANG

WNOHANG 让 waitpid() 不必一直阻塞等待子进程。

典型判断：

    pid_t result = waitpid(pid, &status, WNOHANG);

    if (result == 0)
    {
        // 子进程尚未结束
    }
    else if (result > 0)
    {
        // 子进程已经结束并被回收
    }
    else
    {
        // waitpid 调用失败
    }

WNOHANG 只改变父进程的等待方式，不会影响子进程的运行速度。

## 6. 进程退出状态

### 6.1 正常退出

常见方式：

- return
- exit()
- _exit()

判断宏：

    WIFEXITED(status)

获取退出码：

    WEXITSTATUS(status)

只有 WIFEXITED(status) 为真时，才应该使用 WEXITSTATUS(status)。

### 6.2 信号终止

子进程可能因为收到终止信号而退出。

判断是否由信号终止：

    WIFSIGNALED(status)

获取终止信号编号：

    WTERMSIG(status)

例如：

    raise(SIGTERM);

默认情况下，SIGTERM 会终止当前进程。

## 7. 实践文件

### 01_waitpid.cpp

实践内容：

- fork() 创建两个子进程。
- 使用 waitpid() 指定回收其中一个子进程。
- 使用 wait() 回收剩余子进程。
- 使用 WIFEXITED() 和 WEXITSTATUS() 获取退出状态。

### 02_wait_nohang.cpp

实践内容：

- fork() 创建子进程。
- 子进程等待一段时间后正常退出。
- 父进程使用 waitpid() 和 WNOHANG 轮询。
- 根据返回值判断子进程是否结束。
- 获取子进程退出码。

### 03_signal_exit.cpp

实践内容：

- fork() 创建子进程。
- 子进程调用 raise(SIGTERM)。
- 父进程使用 waitpid() 回收子进程。
- 使用 WIFSIGNALED() 判断信号终止。
- 使用 WTERMSIG() 获取终止信号编号。

## 8. 本日总结

Day09 重点是理解父子进程之间的回收关系。

需要掌握：

1. wait() 与 waitpid() 的区别。
2. 阻塞等待与 WNOHANG 非阻塞等待。
3. waitpid() 的三种返回结果。
4. 正常退出与信号终止的区别。
5. 如何通过退出状态宏获取子进程退出信息。