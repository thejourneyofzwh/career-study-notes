---
tags:
  - linux
  - 软件管理
  - apt
  - dpkg
created: 2026-12-08
---

## Linux 系统下的安装包格式

| 格式 | 归属 | 特点 |
|---|---|---|
| `.deb` | Debian / Ubuntu / 麒麟 / UOS | 原生包，用 `dpkg`/`apt` 管理，最常见的二进制包 |
| `.rpm` | CentOS / Fedora / RHEL / openSUSE | 原生包，用 `rpm`/`dnf`/`yum` 管理 |
| `snap` | Ubuntu 推出 | 独立打包，**自带依赖**、沙箱隔离；启动慢、占用大 |
| `flatpak` | 社区方案 | 跨发行版的沙箱打包，任何发行版都能跑，需先装 flatpak 运行时 |
| `AppImage` | 社区方案 | 单个可执行文件，`chmod +x` 后直接运行，不安装、不写系统目录 |
| 源码包 | 通用 | `.tar.gz` 等，需自己 `./configure && make && make install` |
| `.rpm`/`.deb` 转换 | alien 工具 | 应急用，转换后常出依赖问题，不推荐常规使用 |

> [!note] 关于"星火"
> 星火商店（Spark Store）主要分发 `.deb` 包，不是一种独立包格式。deepin 的跨发行版沙箱格式叫**玲珑（linglong）**，命令是 `ll-cli`，属于较新的方案，目前生态有限。

## Linux 下的安装操作

### apt：上层软件管理工具

apt 负责**下载 + 依赖解析 + 调用 dpkg 安装**，是日常最主要的管理工具。

```bash
sudo apt update                  # 刷新软件源索引（不升级软件）
sudo apt upgrade                 # 升级已安装软件（不删包、不装新包）
sudo apt full-upgrade            # 允许为解决依赖而卸载/新增包（大版本更新用）
sudo apt install 包名            # 安装，自动解决依赖
sudo apt install ./包名.deb      # 安装本地 deb，并自动补齐依赖
sudo apt remove 包名             # 卸载，保留 /etc 下的配置文件
sudo apt purge 包名              # 卸载，连配置文件一起清掉
sudo apt autoremove              # 删除不再被依赖的"孤儿"包
sudo apt -f install              # 修复依赖关系断裂（最常用的一招）
sudo apt clean                   # 清理 /var/cache/apt/archives 里的 deb 缓存
sudo apt search 关键词           # 搜索软件
sudo apt show 包名               # 查看版本、大小、依赖、描述
apt list --installed             # 列出已安装的包
apt policy 包名                  # 看已装版本、候选版本、来源仓库
sudo apt-mark hold 包名          # 锁定版本，禁止被升级
sudo apt-mark unhold 包名        # 解除锁定
```

常用附加参数：

- `-y`：自动确认，脚本里必用
- `--no-install-recommends`：不装"推荐"包，服务器/精简系统常用
- `--reinstall`：重装当前版本（文件被误删时救急）

> [!tip] update 和 upgrade 别搞混
> `update` 只更新"软件清单"，`upgrade` 才真正升级软件。刚换源后报"找不到包"，99% 是忘了 `apt update`。

### 软件源：包的来源

apt 从哪里下载包，由这些文件决定：

```bash
/etc/apt/sources.list                      # 传统源列表
/etc/apt/sources.list.d/*.list             # 第三方源（推荐放这里，别污染主文件）
/etc/apt/sources.list.d/*.sources          # 新版 DEB822 格式（Ubuntu 24.04+ 常用）
```

国内换镜像（清华 / 阿里 / 中科大）只改域名部分，换完必须 `sudo apt update`。

### dpkg：apt 的底层

dpkg 直接操作 `.deb` 文件，**不联网、不解决依赖**，是 apt 的下层工具。

```bash
sudo dpkg -i 包名.deb        # 安装（不处理依赖）
sudo dpkg -r 包名            # 卸载，保留配置文件
sudo dpkg -P 包名            # 彻底卸载，含配置文件
dpkg -l                      # 列出所有已安装包（配合 grep 查）
dpkg -l | grep nginx         # 查某软件装了没、什么版本
dpkg -L 包名                 # 列出这个包安装了哪些文件（排查文件去哪了）
dpkg -S /usr/bin/ls          # 反查：这个文件属于哪个包
dpkg -I 包名.deb             # 查看 deb 包的元信息（版本、依赖）
dpkg -c 包名.deb             # 查看 deb 包里有哪些文件（解包前预览）
```

> [!important] apt 与 dpkg 的关系
> `apt` 只管"下一个装什么"，真正动手装文件的是 `dpkg`。
> 所以：`dpkg -i` 失败提示依赖缺失时，接着执行 `sudo apt -f install`，让 apt 去补依赖。

## 软件的文件分布（FHS 约定）

Linux 不像 Windows 把软件塞进一个目录，而是**按文件类型分散存放**：

| 路径 | 放什么 | 说明 |
|---|---|---|
| `/usr/bin` | 可执行文件 | 终端里输入命令就能直接运行 |
| `/usr/sbin` | 系统管理类命令 | 一般需要 root 权限运行 |
| `/usr/local/bin` | 自己编译安装的程序 | 源码 `--prefix=/usr/local` 时的默认落点 |
| `/opt` | 第三方大型软件 | 如浏览器、IDE，整个目录独立成套 |
| `/etc` | 配置文件 | **卸载时 `remove` 会保留，`purge` 才清理** |
| `/usr/lib` | 库文件（`.so`） | 程序运行依赖 |
| `/usr/include` | 头文件（`.h`） | 编译时需要 |
| `/usr/share` | 文档、图标、共享数据 | 与架构无关的资源 |
| `/var/log` | 日志 | 排错第一现场 |
| `/var/cache/apt` | 下载的 deb 缓存 | `apt clean` 清理 |
| `~/.config`、`~/.local` | 用户级配置与程序 | 只对当前用户生效 |

> 记住这个约定，排错会快很多：命令找不到就查 `/usr/bin`，配置不对就查 `/etc`，日志就看 `/var/log`。

## 常见问题排查

| 现象 | 原因 | 处理 |
|---|---|---|
| `Unable to locate package` | 没 `apt update`，或源里确实没有 | 先 `sudo apt update`，再确认源 |
| `未满足的依赖关系` | 手动装 deb 没补依赖 | `sudo apt -f install` |
| 命令找不到但软件显示已装 | 不在 PATH 里，或装在 `/opt` | `which`、`dpkg -L 包名` 找实际路径 |
| 不知道某文件属于哪个包 | — | `dpkg -S /绝对路径` |
| 升级后某软件坏了 | 新版本不兼容 | `sudo apt install 包名=旧版本号` 或 `apt-mark hold` |
| 磁盘被日志/缓存吃满 | 缓存没清 | `sudo apt clean`、`journalctl --vacuum-size=200M` |

## 源码编译安装（三条命令）

```bash
./configure --prefix=/usr/local     # 检查环境、生成 Makefile，--prefix 决定装到哪
make -j$(nproc)                     # 编译，-j 并行加速
sudo make install                   # 安装到 prefix 指定的目录
```

- 卸载靠 `sudo make uninstall`（**前提是 Makefile 里有这条规则，很多项目没有**）
- 所以源码安装尽量用 `--prefix=/usr/local` 或 `/opt/软件名`，与系统包隔离，删目录即可卸载
- 编译前通常要装依赖：`sudo apt install build-essential libxxx-dev`

## 与嵌入式 Linux 的关系

- 电脑上用 `apt` 装的是 **x86_64 本机** 的程序；开发板是 ARM，**不能直接装到板子上**
- 开发板的软件靠**交叉编译**（`arm-linux-gnueabihf-gcc` / `aarch64-linux-gnu-gcc`）编出 ARM 二进制，再拷到板子里
- 完整的板级系统（rootfs）用 **Buildroot / Yocto** 这类构建框架生成，而不是 apt
- 板子上如果跑的是 Debian/Ubuntu 根文件系统，那才可以用 apt，但源必须是 **arm64/aarch64 架构**的仓库

## 命令速查

```bash
sudo apt update && sudo apt upgrade -y      # 更新 + 升级
sudo apt install 包名                        # 装
sudo apt remove 包名                         # 卸（留配置）
sudo apt purge 包名 && sudo apt autoremove   # 卸干净 + 清孤儿依赖
dpkg -l | grep 包名                          # 查装没装
dpkg -L 包名                                 # 查装了哪些文件
dpkg -S /usr/bin/xxx                         # 反查文件归属
sudo apt -f install                          # 依赖修复
```

## 相关笔记

- [[Linux系统命令行]]
- [[开发环境与工具链笔记]]
- [[Git&Github]]
