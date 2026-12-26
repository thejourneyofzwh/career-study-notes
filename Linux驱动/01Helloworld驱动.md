第一个驱动helloworld
1 首先是对SDK包的内核（kernel）源码进行编译,需要`.config`、`Module.symvers`、`include/generated`这些生成头文件。

2 然后这个SDK包内核源码的版本要和板子上运行的Linux系统的内核版本一样，因为编译出来的.ko文件，是和内核源码的版本是一样的，4.19.232

3 设置环境变量交叉编译器的路径：
sudo vim /etc/profile
在后面写上：
`export PATH=$PATH:/usr/local/gcc-linaro-6.3.1-2017.05-x86_64_aarch64-linux-gnu/bin`
这个交叉编译器的作用是在64位x86架构的电脑上，编译出运行在ARM64架构的程序。
这样就指定了编译器的路径，后续使用makefile编译的时候就能找到编译器。

4 编写Makefile文件
```
export ARCH=arm64               //设置架构为arm64
export CROSS_COMPILE=aarch64-linux-gnu-       //设置交叉编译器为
obj-m+=helloworld.o
KDIR:=/home/zwh/source/02_Linux_SDK源码/linux_sdk/kernel        //内核源码路径
PWD?=$(shell pwd)                         //当前文件的路径
all:
make -C $(KDIR) M=$(PWD) modules
clean:
make -C $(KDIR) M=$(PWD) clean
```

5 编写helloworld.c程序
```
#include <linux/module.h>
#include <linux/init.h>
  
static int __init helloworld_init(void)
{
printk("helloworld\n");
return 0;
}
  
static void __exit helloworld_exit(void)
{
printk("helloworld bye\n");
}
  
module_init(helloworld_init);
module_exit(helloworld_exit);
  
MODULE_LICENSE("GPL");
MODULE_AUTHOR("ZWH");
MODULE_VERSION("V1.0");
```

6 在当前目录下 使用make就会编译出.ko程序，使用make clean，就会清除所有编译产物

7.将.ko程序拷贝到开发板上，
使用`insmod helloworld.ko`命令，即可加载内核模块，
使用`rmmod helloworld.ko`即可卸载内核模块，
使用`lsmod`可以列出当前所有内核模块，
使用`modinfo helloworld.ko`可以获得模块的详细信息，

也可以使用`modprobe`来加载模块，同时也会将所需要的依赖模块一同加载，
卸载时得用`modprobe -r`命令来卸载。

如果终端没有打印：
`echo 8 > /proc/sys/kernel/printk`
