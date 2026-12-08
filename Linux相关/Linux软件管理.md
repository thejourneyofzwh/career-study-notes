## Linux系统下的安装包

.deb ：debian、ubantu等系统的原生安装包

.rpm：CentOS、Fedora等系统的原生安装包

snap：ubt推出的独立打包，自带依赖、沙箱隔离、启动慢、占用大

flatpak：社区流行的跨版本的沙箱打包方案，可在多种linux发行版跑

apm：星火的跨发行版包

  
## Linux下的安装操作

### apt：Linux系统下的软件管理工具

sudo apt install ./包名 安装这个安装包,且自动解决依赖

sudo apt -f install 修复缺失依赖依赖

sudo apt remove 包名 卸载这个软件（保留/etc下的配置文件

sudo apt purge 包名 卸载这个软件（配置一起清理

sudo apt autoreove 自动删除不再需要的依赖包

### dpkg：apt的底层，操作.deb,只有安装操作

sudo dpkg -i xxx.deb 安装这个包

> linux下的软件不同于windows，一个软件的文件会按类型分散在各处：
> 
> 可执行文件（程序本体）：/usr/bin 终端中输入命令就能直接运行
> 
> 配置文件： /etc
> 
> 库文件：/usr/lib
> 
> 文档和共享数据： /usr/share

