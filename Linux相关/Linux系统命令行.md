---
tags:
  - linux
  - 命令行
  - 嵌入式
  - vim
created: 2026-12-08
---

# Linux 常用命令（终端 + vim + 嵌入式向）

> [!info] 使用场景
> 日常用终端和 vim 写代码，后续做嵌入式 Linux 开发（交叉编译、串口、内核模块、调试）。
> 本文只收工作中真正常用的命令，按使用频率排序，冷门命令不放。

## 一、先搞懂命令行在干什么

```bash
命令 [选项] [参数]
ls -lh /var/log        # 命令 选项 参数
```

- `--help` 看简要帮助，`man 命令` 看完整手册（`q` 退出）
- 命令不存在时看报错：`command not found` = 没装或不在 PATH
- 想查某文件属于哪个包：`dpkg -S /usr/bin/xxx`

### 终端快捷键（值得肌肉记忆）

| 快捷键 | 作用 |
|---|---|
| `Ctrl+C` | 中断当前命令 |
| `Ctrl+D` | 结束输入 / 退出终端 |
| `Ctrl+L` | 清屏（等同 `clear`） |
| `Ctrl+R` | 反向搜索历史命令（最常用） |
| `Ctrl+A` / `Ctrl+E` | 光标跳到行首 / 行尾 |
| `Ctrl+U` / `Ctrl+K` | 删光标前 / 后内容 |
| `Alt+.` | 粘贴上一条命令的最后一个参数 |
| `!!` | 重复上一条命令（常配 `sudo !!`） |

## 二、目录导航与文件操作

```bash
pwd                  # 当前路径
ls -lah              # 详细 + 人类可读大小 + 显示隐藏文件
cd -                 # 回上一个目录（来回跳转神器）
mkdir -p a/b/c       # 递归建目录
cp -r 源 目标        # 递归复制
mv 源 目标           # 移动/重命名
rm -rf 目录          # 递归强制删除（**确认路径再回车**）
ln -s 目标 链接名    # 软链接
touch 文件           # 建空文件 / 更新修改时间
stat 文件            # 看文件大小、权限、三种时间
tree -L 2            # 树状展示两层目录
du -sh *             # 当前目录下各文件/目录占用
df -h                # 磁盘分区使用率
```

> [!warning] `rm -rf` 没有回收站
> 删之前用 `ls` 确认路径。`rm -rf /`、`rm -rf ~` 是经典事故，别在有 `*` 的命令里手滑。

## 三、查看文件

```bash
cat 文件             # 全文输出（小文件）
less 文件            # 分页查看，/ 搜索，q 退出，G 到末尾
head -20 文件        # 前 20 行
tail -f 日志         # 实时跟踪（看板子日志就靠它）
wc -l 文件           # 统计行数
diff a.c b.c         # 比较差异
```

## 四、查找与文本处理（重点）

### find：按条件找文件

```bash
find . -name "*.c"                       # 按名字（区分大小写）
find . -iname "*.h"                      # 忽略大小写
find . -type f -name "*.o" -delete       # 找到并删除
find . -mtime -1                         # 最近 1 天修改过的
find . -name "*.c" -exec grep -l "main" {} \;   # 对每个结果执行命令
find . -size +10M                        # 大于 10MB 的文件
```

### grep：搜索内容

```bash
grep -rn "关键字" .            # 递归 + 显示行号（最常用）
grep -i "error" *.log          # 忽略大小写
grep -v "注释" 文件            # 排除匹配行
grep -rn --include="*.c" "init" .   # 只搜 .c 文件
```

### 管道与常见组合

```bash
命令 | grep 关键字             # 过滤输出
命令 | head / tail             # 只看头/尾
命令 | wc -l                   # 数行数
命令 > 文件                    # 覆盖写入
命令 >> 文件                   # 追加
命令 2>&1 | tee out.log        # 错误也捕获，同时打印到屏幕并存文件
```

### sed / awk：批量改与取列

```bash
sed -i 's/旧/新/g' 文件.c          # 原地替换全文
sed -n '10,20p' 文件               # 只看 10-20 行
grep -rl "旧" . | xargs sed -i 's/旧/新/g'   # 批量替换多个文件
awk '{print $1, $3}' 文件          # 取第 1、3 列
awk -F: '{print $1}' /etc/passwd   # 指定分隔符
```

> [!tip] 嵌入式里最实用的一条
> `grep -rn "函数名" .` —— 在几十万行的内核源码里定位函数调用点，比 IDE 索引还快。

## 五、权限

```bash
chmod +x 脚本.sh              # 加执行权限
chmod 755 文件                # rwxr-xr-x
chmod -R 644 目录             # 递归改权限
chown 用户:组 文件            # 改属主
id                            # 我是谁、在哪些组
sudo -i                       # 切到 root（慎用）
```

权限数字：`r=4 w=2 x=1`，三组分别是属主/属组/其他人。`755` = 属主 rwx、其他人 rx。

> [!warning] 脚本提示 "Permission denied"
> 不是权限问题就是执行位没开：`chmod +x 脚本.sh`；如果还不行，可能是挂载了 `noexec` 的分区。

## 六、进程与系统状态

```bash
ps aux | grep 进程名         # 看进程
top  /  htop                 # 实时资源（htop 更好用，需 apt 装）
kill PID                     # 正常结束
kill -9 PID                  # 强杀（先试普通 kill）
pkill -f 关键字              # 按命令行匹配杀进程
命令 &                       # 后台运行
jobs / fg / bg               # 查看/切回后台任务
nohup 命令 > out.log 2>&1 &  # 关终端也不退出
lsof -i :8080                # 谁占用了端口
systemctl status 服务名      # 服务状态
journalctl -u 服务名 -f      # 实时看服务日志
dmesg | tail -30             # 内核日志（驱动调试第一现场）
free -h                      # 内存
```

## 七、网络与传文件

```bash
ip addr                      # 查 IP（取代已废弃的 ifconfig）
ping -c 4 目标               # 连通性
ss -tulnp                    # 监听端口一览
ssh 用户名@IP                # 登录开发板/服务器
scp 文件 用户@IP:/路径       # 单文件传输
scp -r 目录 用户@IP:/路径    # 目录传输
rsync -avz 目录/ 用户@IP:/路径/   # 增量同步（改过的才传，比 scp 快）
curl -O URL                  # 下载
wget URL                     # 下载（递归镜像用得上）
```

> [!tip] 传代码到开发板优先用 rsync
> `rsync -avz --exclude='*.o' ./ 用户@板子IP:/home/root/app/` —— 只传改动文件，反复调试省大量时间。

## 八、压缩打包

```bash
tar -czvf 包.tar.gz 目录/       # 压缩
tar -xzvf 包.tar.gz             # 解压
tar -xzvf 包.tar.gz -C /目标    # 解压到指定目录
zip -r 包.zip 目录/             # zip
unzip 包.zip -d 目标目录        # 解压 zip
```

记忆法：`c` 创建、`x` 解压、`z` gzip、`v` 显示过程、`f` 文件名（必须紧跟包名）。

## 九、环境变量与 shell 配置

```bash
echo $PATH                   # 看当前 PATH
export PATH=$PATH:/新路径    # 临时生效（关终端失效）
source ~/.bashrc             # 让配置立即生效
alias ll='ls -lah'           # 起别名
which gcc                    # 命令的实际路径
whereis gcc                  # 二进制 + 手册 + 源码位置
```

- `~/.bashrc`：每次开终端都执行，放 alias、PATH、提示符
- `~/.profile` / `~/.bash_profile`：登录时执行，放环境变量

## 十、vim 速查（以写代码为主）

### 模式

| 模式 | 进入方式 | 能干什么 |
|---|---|---|
| 普通模式 | `Esc` | 移动、删除、复制 |
| 插入模式 | `i` 前插 / `a` 后插 / `o` 下行插入 | 打字 |
| 命令行模式 | `:` | 保存、退出、替换、分屏 |

### 表达式：`操作符 + 动作`

```vim
dw    删除一个单词        dd    删除整行
d$    删到行尾            yy    复制整行
p     粘贴                u     撤销
Ctrl+r 重做               .     重复上次修改
```

### 移动

```vim
h j k l      左 下 上 右
w / b        下一个/上一个单词
0 / $        行首 / 行尾
gg / G       文件开头 / 结尾
42G          跳到第 42 行
%            括号间跳转（读代码必用）
Ctrl+f / b   翻页
```

### 搜索与替换

```vim
/关键字       搜索，n 下一个，N 上一个
:%s/旧/新/g   全文替换
:noh          取消高亮
```

### 保存退出

```vim
:w            保存
:q            退出
:wq 或 ZZ     保存并退出
:q!           不保存强退
```

> [!tip] 嵌入式看代码常用
> `vim +行号 文件` 直接跳到出错行（编译报错 `file.c:123` 时直接 `vim +123 file.c`）；
> `Ctrl+]` 跳转到函数定义（需要 `ctags` 生成 tags）。

## 十一、嵌入式开发高频命令

### 识别文件与架构

```bash
file a.out                     # 看架构：x86-64 还是 ARM
readelf -h a.out               # ELF 头（入口地址、架构、类型）
readelf -d a.out               # 动态库依赖
objdump -d a.out               # 反汇编
nm a.out | grep 函数名         # 符号表
strings 文件 | grep 关键字     # 提取可打印字符串
ldd a.out                      # 依赖哪些动态库（本机）
strace ./a.out                 # 跟踪系统调用（程序卡住/打不开文件时用）
```

### 交叉编译

```bash
arm-linux-gnueabihf-gcc -o app app.c       # 编 ARM 32 位
aarch64-linux-gnu-gcc -o app app.c         # 编 ARM 64 位
export CROSS_COMPILE=arm-linux-gnueabihf-  # 内核/Makefile 工程用
export ARCH=arm                            # 内核编译指定架构
```

### 板子上的操作

```bash
ls /dev/ttyUSB*                 # 找串口设备
sudo picocom -b 115200 /dev/ttyUSB0    # 串口终端（Ctrl+A Ctrl+X 退出）
sudo minicom -D /dev/ttyUSB0 -b 115200 # 另一种串口工具
lsusb                           # 看 USB 设备
lsblk / sudo fdisk -l           # 看磁盘与分区（做 SD 卡镜像前必看）
sudo dd if=镜像.img of=/dev/sdX bs=4M status=progress   # 烧写（of= 别写错盘！）
sudo mount /dev/sdb1 /mnt       # 挂载
sudo umount /mnt                # 卸载前先退出该目录
```

### 内核与驱动

```bash
make menuconfig                 # 配置内核
make -j$(nproc)                 # 多核编译
make modules_install
insmod 模块.ko                  # 加载模块
rmmod 模块名                    # 卸载
lsmod                           # 已加载模块
modinfo 模块.ko                 # 模块信息
dmesg | tail -20                # 看驱动打印（printk）
```

## 十二、把命令拼起来的常用一行

```bash
# 找最近修改的文件
ls -lt | head

# 找哪个文件定义了某函数
grep -rn "函数名(" --include="*.c" .

# 批量替换所有 .c 里的字符串
grep -rl "旧" --include="*.c" . | xargs sed -i 's/旧/新/g'

# 实时看日志里含 error 的行
tail -f app.log | grep --line-buffered "error"

# 统计代码总行数
find . -name "*.c" -o -name "*.h" | xargs wc -l | tail -1

# 查端口被谁占用
ss -tulnp | grep 8080
```

## 十三、选项（`-` 短参数）怎么读

### 四条基本规则

1. **短选项单字母，可以合并**：`ls -lah` 等于 `ls -l -a -h`
2. **大小写含义完全不同**：`scp -P 2222`（大写指定端口）vs `ssh -p 2222`（小写指定端口）
3. **有的选项要带值**：`-o 文件名` 或紧贴 `-o文件名`；长选项写法是 `--output=文件名`
4. **`--` 表示选项结束**：文件名本身带 `-` 时用它隔开，`rm -- -奇怪文件`
5. **单独的 `-` 常代表标准输入/输出**：`cat -`、`tar -xzf -`

### 常见字母的"惯例含义"（只是惯例，不同命令会变）

| 字母 | 常见含义 | 典型命令 |
|---|---|---|
| `-a` | all 全部 / append 追加 | `ls -a`、`tar -a` |
| `-b` | bytes 字节 / backup | `du -b` |
| `-c` | create 创建 / count 计数 / command | `tar -c`、`grep -c`、`bash -c` |
| `-d` | directory 目录 / debug | `ls -d`、`ssh -v` 之外少见 |
| `-e` | execute / 正则(extended) / 环境 | `grep -e`、`sed -e` |
| `-f` | force 强制 / file 文件 | `rm -f`、`tar -f` |
| `-h` | human-readable 人类可读 / help | `ls -h`、`df -h` |
| `-i` | interactive 交互确认 / in-place 原地改 / ignore-case | `rm -i`、`sed -i`、`grep -i` |
| `-k` | keep / key | `curl -k` |
| `-l` | long 长格式 / list 列出 / link | `ls -l`、`grep -l` |
| `-m` | message / mode | `git commit -m` |
| `-n` | number 行号 / no-act 空跑 | `grep -n`、`rsync -n`、`make -n` |
| `-o` | output 输出文件 | `gcc -o`、`curl -o` |
| `-p` | parents 父目录 / port 端口 / preserve 保留 | `mkdir -p`、`ssh -p`、`cp -p` |
| `-q` | quiet 安静模式 | `apt -q`、`grep -q` |
| `-r` | recursive 递归 / reverse 反向 | `cp -r`、`grep -r`、`ls -r` |
| `-s` | silent 静默 / size 大小 / symbolic 软链接 | `curl -s`、`du -s`、`ln -s` |
| `-t` | type 类型 / target / test | `find -type`、`sort -t` |
| `-u` | update 更新 / user 用户 | `cp -u`、`ps -u` |
| `-v` | verbose 详细过程 / version 版本 | 几乎通用 |
| `-w` | write / width | `grep -w` 整词匹配 |
| `-x` | exclude 排除 / extract 解压 / execute | `tar -x`、`zip -x` |
| `-y` | yes 自动确认 | `apt -y` |
| `-z` | gzip 压缩 | `tar -z` |

> [!warning] 别背字母，要背"命令 + 常用组合"
> 同一个 `-r`：`cp -r` 是递归复制，`ls -r` 是反向排序，`tail -r` 是倒序输出。所以下面按命令记。

### 按命令记的高频选项

**文件类**

| 组合 | 含义 |
|---|---|
| `ls -lah` | 长格式 + 全部（含隐藏）+ 人类可读大小 |
| `ls -lt` | 按修改时间排序（找最新文件） |
| `cp -r` / `cp -a` | 递归复制 / 归档模式（保留权限时间，备份首选） |
| `cp -i` | 覆盖前询问 |
| `mv -i` | 移动前询问 |
| `rm -rf` | 递归 + 强制 |
| `rm -i` | 每个文件都问一次（新手建议加） |
| `mkdir -p` | 父目录不存在就一起建 |
| `ln -s` | 建软链接 |
| `du -sh` | 该目录总大小（s=汇总只显示一行） |
| `df -h` | 各分区剩余空间 |

**打包压缩**

| 组合 | 含义 |
|---|---|
| `tar -czvf x.tar.gz dir/` | c 创建 + z gzip + v 显示过程 + f 指定文件名 |
| `tar -xzvf x.tar.gz` | x 解压 + z + v + f |
| `tar -xzvf x.tar.gz -C /opt` | 解到指定目录 |
| `tar -tf x.tar.gz` | 只列出包内文件，不解压 |
| `unzip -l x.zip` | 查看 zip 内容 |

**搜索类**

| 组合 | 含义 |
|---|---|
| `grep -rn "x" .` | r 递归 + n 显示行号 |
| `grep -i` / `-v` / `-w` | 忽略大小写 / 反向（排除）/ 整词匹配 |
| `grep -A3` / `-B3` / `-C3` | 显示匹配行后 / 前 / 前后各 3 行 |
| `grep -E` | 使用扩展正则（等价 egrep） |
| `grep -l` | 只输出文件名，不输出内容 |
| `grep --include="*.c"` | 只搜指定后缀 |
| `find . -name "*.c"` | 按名字查找 |
| `find . -type f` / `-type d` | 只找普通文件 / 只找目录 |
| `find . -mtime -1` | 1 天内修改过的 |
| `find . -size +10M` | 大于 10MB |
| `find . -delete` | 找到后删除（先去掉它跑一遍确认列表！） |
| `find . -exec 命令 {} \;` | 对每个结果执行命令 |

**编译类（写 C/C++ 必背）**

| 选项 | 含义 |
|---|---|
| `-o 名字` | 指定输出文件名 |
| `-g` | 生成调试信息（gdb 必需） |
| `-Wall -Wextra` | 打开常用警告 / 更多警告 |
| `-Werror` | 把警告当错误（强迫自己写干净代码） |
| `-std=c17` / `-std=c++17` | 指定语言标准 |
| `-O0` / `-O2` / `-Os` | 不优化（调试用）/ 常规优化 / 优化体积 |
| `-I 目录` | 额外头文件搜索路径（大写 i） |
| `-L 目录` | 额外库文件搜索路径 |
| `-l 库名` | 链接某个库（小写 L），如 `-lpthread` |
| `-c` | 只编译成 `.o`，不链接 |
| `-E` / `-S` | 只做预处理 / 只生成汇编 |
| `-shared -fPIC` | 生成动态库 |
| `-D宏名=值` | 编译期定义宏 |
| `make -j8` | 8 个任务并行编译 |
| `make -C 目录` | 切到该目录执行 make |
| `make -n` | 只打印要执行的命令，不真跑 |

**网络与传输**

| 组合 | 含义 |
|---|---|
| `ssh -p 2222 用户@IP` | 小写 p 指定端口 |
| `ssh -i 私钥` | 指定私钥文件 |
| `ssh -v` | 调试连接问题（-vvv 更详细） |
| `scp -r` / `scp -P 2222` | 递归传目录 / **大写 P** 指定端口 |
| `rsync -avz src/ dst/` | a 归档 + v 详细 + z 压缩 |
| `rsync -avz --delete` | 目标端删除源端没有的文件（镜像同步，危险） |
| `rsync -n` | 空跑，只显示会做什么 |
| `rsync --exclude="*.o"` | 排除匹配文件 |
| `curl -O` / `-L` / `-s` / `-i` | 按原名保存 / 跟随跳转 / 静默 / 显示响应头 |

**进程与系统**

| 组合 | 含义 |
|---|---|
| `ps aux` | 所有用户的全部进程（BSD 风格，不带 `-`） |
| `ps -ef` | 同上，Unix 风格 |
| `kill -9 PID` | 强制杀死（SIGKILL） |
| `kill -15 PID` | 礼貌终止（SIGTERM，默认） |
| `dmesg -w` | 持续输出内核日志 |
| `journalctl -u 服务 -f` | 跟踪某服务日志 |
| `du -h --max-depth=1` | 只看一层目录大小 |

> [!tip] 遇到不认识的选项
> `命令 --help` 先看摘要；`man 命令` 后按 `/` 搜选项（如 `/-o`），`q` 退出。别猜，尤其涉及 `rm`、`dd`、`rsync --delete` 这类删除性操作。

## 相关笔记

- [[Linux软件管理]]
- [[开发环境与工具链笔记]]
- [[Git&Github]]
