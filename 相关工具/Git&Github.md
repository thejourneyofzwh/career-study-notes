## 一、四个区域与命令流程

四个区域（从左到右）：

**工作区 Working Directory → 暂存区 Index → 本地仓库 Local Repository → 远程仓库 Remote Repository**

- `git init`：此文件夹将被 git 管理，变成一个 LR（本地仓库，Local Repository）
- `git add`：暂存（工作区 → 暂存区）
- `git commit`：提交（暂存区 → 本地仓库）
- `git push`：同步（本地仓库 → 远程仓库）

```text
工作区                暂存区            本地仓库              远程仓库
Working Directory →  Index       →   Local Repository  →  Remote Repository
             git add       git commit            git push
              暂存            提交                  同步
         ───────────────────────────────────────────────────────→

         ←───────────────────────────────────────────────────────
         git pull：拉取更新到本地，同时合并

                        git merge ←──────────── git fetch
                      合并分支(branch)

         ←───────────────────────────────────────────────────────
         git clone：保存到本地，同时创建本地目录和仓库
```

## 二、.gitignore

- `.gitignore` 文件：仓库里不被管理的文件（如 `.o` `.s`）和文件夹（如 `xxx/`）目录

## 三、git add

- `git add <文件名>`：将修改后的文件加入暂存区
- `git add .`：当前所有修改过的

## 四、git commit

- `git commit`：每一次提交，都会产生一个历史版本，产生一个可回溯的链接
- `git commit -m "feat: xxx ..."`：提交摘要 message
- 同时每一次都会带有一个当前版本的 ID：commit ID（commit Hash）

## 五、创建仓库的两种方式

1. 先在 GitHub 上建好，再 `git clone` 回本地
2. 先建好文件夹，再 `git init`，再推送到远端，GitHub 上生成对应的 RR（远程仓库，Remote Repository）

## 六、其他术语

- `origin`：远程仓库
- `fork`：复刻，创建同名远程仓库
- `pull requests`：合并请求，多人分支合并