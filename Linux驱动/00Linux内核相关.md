## SDK software development kit 软件开发套件

芯片厂家基于Linux内核源码，将Linux内核源码、uboot、文件系统、工具链（交叉编译器）、相关依赖和文档、脚本等全部一起打包到一个目录下面，以适配自己的芯片。

SDK目录如下图：
![[Pasted image 20261225192545.png|700]]
其中：
`kernel`下放的是Linux内核源码；
`u-boot`下放的是uboot源码（启动相关）；
`buildroot`、`debian`、`yocto`、`ubuntu`、`openwrt` 是不同的Linux的根文件系统源码，瑞芯微官方的是前三个；
`prebuild` 下放的是交叉编译器，安卓源码下的是工具链（toolchain）；
`build.sh`编译源码用的脚本（整体编译、单独编译内核uboot或文件系统）；
`rockdev`存放编译输出的固件，即镜像 `.img`文件；

此外还有很多依赖、工具、固件和文档。

## 编译流程
Linux系统的编译由几部分构成：
编译uboot，生成`uboot.img`在uboot目录下、
编译内核和设备树（kernel），生成`boot.img`在kernel目录下、
编译恢复系统（recovery），生成`recovery.img`、
编译根文件系统（rootfs）默认是buildroot，生成`rootfs.img`在相应根文件系统的目录下、
用`./build.sh firmwre`将所需要的镜像打包到rockdev目录下、
用`./build.sh updateimg`将rockdev目录下全部固件打包成整体的`update.img`镜像，
就可以烧录到开发板上了。
![[Pasted image 20261225195602.png]]

也可以使用`./build.sh all`编译全部，且打包生成镜像。

## Linux内核源码
也就是SDK包的kernel目录下
![[Pasted image 20261226173308.png]]