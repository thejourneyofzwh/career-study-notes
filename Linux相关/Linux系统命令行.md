---
tags:
  - linux
  - 命令行
  - 嵌入式
  - vim
created: 2026-12-08
---

# Linux 常用命令速查

> 场景：终端 + vim 写代码，后续嵌入式 Linux 开发。只留高频，能查能用。

## 终端快捷键

| `Ctrl+C` 中断 | `Ctrl+D` 退出 | `Ctrl+L` 清屏 | `Ctrl+R` 搜历史 |
|---|---|---|---|
| `Ctrl+A/E` 行首/行尾 | `Ctrl+U` 删到行首 | `Alt+.` 上个命令的参数 | `!!` 重复上条 |

## 文件与目录

```bash
ls -lah            # 长格式 + 隐藏文件 + 可读大小；-lt 按时间排序
cd -               # 回上一个目录
mkdir -p a/b       # 递归建目录
cp -a 源 目标      # 递归 + 保留权限时间（备份用）
mv 源 目标         # 移动 / 重命名
rm -rf 目录        # 递归强删，无回收站，先 ls 确认
ln -s 目标 链接    # 软链接
du -sh *           # 各目录占用；df -h 看磁盘剩余
```

## 查看与搜索

```bash
less 文件                      # 分页；/ 搜索，q 退出
tail -f 日志                   # 实时跟踪
grep -rn "x" .                 # 递归 + 行号；-i 忽略大小写，-v 排除，-A3 后三行
grep -rn --include="*.c" "x" . # 只搜 .c 文件
find . -name "*.c"             # -type f 文件，-mtime -1 一天内，-delete 删除
find . -name "*.c" -exec ls -l {} \;
sed -i 's/旧/新/g' 文件        # 原地替换
grep -rl 旧 . | xargs sed -i 's/旧/新/g'   # 批量替换
awk '{print $1,$3}' 文件       # 取列；-F: 指定分隔符
命令 > 文件                    # 覆盖；>> 追加；2>&1 | tee log 存日志
```

## 打包压缩

```bash
tar -czvf x.tar.gz 目录/    # c 创建 z 压缩 v 过程 f 文件名
tar -xzvf x.tar.gz -C 目标/  # x 解压，-C 指定目录
tar -tf x.tar.gz            # 只看内容不解压
unzip x.zip -d 目标/        # 解压 zip
```

## 权限

```bash
chmod +x 脚本      # 加执行位
chmod 755 文件     # rwxr-xr-x（r=4 w=2 x=1）
chown 用户:组 文件
id                 # 当前用户与所属组
```

## 进程与系统

```bash
ps aux | grep 进程     # 查进程
kill -15 PID           # 礼貌终止；-9 强杀
pkill -f 关键字        # 按命令行匹配
命令 &                 # 后台；jobs 查看，fg 切回
nohup 命令 > log 2>&1 &
lsof -i :8080          # 谁占用了端口
systemctl status 服务  # restart / stop 同理
journalctl -u 服务 -f  # 实时服务日志
dmesg -w               # 内核日志（驱动调试）
free -h                # 内存
```

## 网络与传文件

```bash
ip addr                        # 查 IP（替代 ifconfig）
ping -c4 目标
ss -tulnp                      # 监听端口
ssh -p 2222 用户@IP            # 小写 p 指定端口
scp -P 2222 -r 目录 用户@IP:/路径   # 注意大写 P
rsync -avz --exclude='*.o' ./ 用户@IP:/app/   # 增量同步；-n 空跑
curl -O URL / wget URL
```

## 编译（C/C++ 高频选项）

```bash
gcc -g -Wall -Wextra -std=c17 main.c -o app
# -g 调试信息   -O2 优化   -I 头文件路径   -L 库路径   -l 库名
# -c 只编译不链接   -shared -fPIC 动态库   -D宏=值
make -j$(nproc)     # 并行编译
make -C 目录        # 切到该目录执行
```

## 嵌入式专用

```bash
file app                     # 一眼看架构：x86-64 / ARM
readelf -h app               # ELF 头
objdump -d app               # 反汇编
nm app | grep 函数名         # 符号表
strings app | grep 关键字    # 提取字符串
strace ./app                 # 跟踪系统调用（打不开文件/卡住）
ldd app                      # 依赖哪些库（仅本机）

arm-linux-gnueabihf-gcc -o app app.c    # 32 位 ARM
aarch64-linux-gnu-gcc -o app app.c      # 64 位 ARM
export CROSS_COMPILE=arm-linux-gnueabihf- ARCH=arm

ls /dev/ttyUSB*                         # 找串口
sudo picocom -b 115200 /dev/ttyUSB0     # 串口终端，Ctrl+A Ctrl+X 退出
lsblk; sudo fdisk -l                    # 看磁盘分区
sudo dd if=镜像.img of=/dev/sdX bs=4M status=progress   # 烧写，of= 别写错
sudo mount /dev/sdb1 /mnt; sudo umount /mnt

make menuconfig; make -j$(nproc)        # 内核配置与编译
insmod x.ko; lsmod; rmmod x             # 模块加载/查看/卸载
dmesg | tail                            # 看驱动 printk
```

## vim 极简

```vim
i a o          插入模式（前/后/下一行）
Esc            回普通模式
hjkl w b 0 $   移动；gg/G 首尾；42G 第42行；% 括号跳转
dd yy p u      删行 复制 粘贴 撤销；Ctrl+r 重做
/关键字 n N    搜索，下一个/上一个
:%s/旧/新/g    全文替换
:w :q :wq :q!  保存 退出 保存退出 不存强退
vim +123 文件  直接跳到第 123 行
```

## 常用一行

```bash
ls -lt | head                                    # 最近改动的文件
grep -rn "函数名" .                              # 定位调用点
tail -f app.log | grep --line-buffered error     # 实时过滤日志
find . -name "*.c" -o -name "*.h" | xargs wc -l | tail -1   # 代码总行数
```

## 相关笔记

[[Linux软件管理]] · [[开发环境与工具链笔记]] · [[Git&Github]]
